#include "CustomAudioEditor.h"

static juce::RangedAudioParameter&
findParameter(RNBO::JuceAudioProcessor* p, const juce::String& name)
{
    for (auto* param : p->getParameters())
    {
        if (param->getName(128) == name)
            return static_cast<juce::RangedAudioParameter&>(*param);
    }

    throw std::runtime_error("Parameter not found: " + name.toStdString());
}

CustomAudioEditor::CustomAudioEditor (RNBO::JuceAudioProcessor* const p,
                                      RNBO::CoreObject& rnboObject)
    : AudioProcessorEditor (p)
    , _audioProcessor (p)
    , _rnboObject (rnboObject)
    , _oscillatorAttachment (findParameter (p, "oscillator"), _oscillatorKnob)
    , _volumeAttachment (findParameter (p, "volume"), _volumeSlider)
{
    // ----- KNOB OSCILLATOR (con il tuo PNG) -----
    // 0 = ore 12. -45 gradi = 7*pi/4 (stessa posizione), +45 gradi = 9*pi/4.
    const float pi = MathConstants<float>::pi;

    _oscillatorKnob.setLookAndFeel (&_knobLookAndFeel);
    _oscillatorKnob.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    _oscillatorKnob.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
    _oscillatorKnob.setRotaryParameters (7.0f * pi / 4.0f,   // -45 gradi = Cycle
                                         9.0f * pi / 4.0f,   // +45 gradi = Saw
                                         true);
    addAndMakeVisible (_oscillatorKnob);

    // ----- SLIDER VOLUME -----
    _volumeSlider.setSliderStyle (Slider::LinearHorizontal);
    _volumeSlider.setTextBoxStyle (Slider::TextBoxRight, false, 60, 20);
    addAndMakeVisible (_volumeSlider);

    // ----- SCRITTE -----
    auto setupLabel = [this] (Label& label, const char* text, Justification j)
    {
        label.setText (text, dontSendNotification);
        label.setJustificationType (j);
        addAndMakeVisible (label);
    };

    setupLabel (_titleLabel,  "Oscillator", Justification::centred);
    setupLabel (_cycleLabel,  "Cycle",      Justification::centred);
    setupLabel (_sawLabel,    "Saw",        Justification::centred);
    setupLabel (_volumeLabel, "Volume",     Justification::centredLeft);

    _titleLabel.setFont (FontOptions (20.0f, Font::bold));

    setSize (360, 320);
}

CustomAudioEditor::~CustomAudioEditor()
{
    // Stacca il look del knob prima che venga distrutto.
    _oscillatorKnob.setLookAndFeel (nullptr);
}

void CustomAudioEditor::paint (Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (ResizableWindow::backgroundColourId));
}

void CustomAudioEditor::resized()
{
    auto area = getLocalBounds().reduced (16);

    // Titolo in alto
    _titleLabel.setBounds (area.removeFromTop (30));

    // Volume in basso
    auto volumeRow = area.removeFromBottom (30);
    _volumeLabel.setBounds (volumeRow.removeFromLeft (60));
    _volumeSlider.setBounds (volumeRow);

    area.removeFromBottom (10);

    // Cycle / Saw sotto il knob
    auto labelRow = area.removeFromBottom (24);
    _cycleLabel.setBounds (labelRow.removeFromLeft (labelRow.getWidth() / 2));
    _sawLabel.setBounds (labelRow);

    // Knob quadrato al centro
    const int side = jmin (area.getWidth(), area.getHeight());
    _oscillatorKnob.setBounds (area.withSizeKeepingCentre (side, side));
}
