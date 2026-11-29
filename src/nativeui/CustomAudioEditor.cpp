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
    , _volumeAttachment (findParameter (p, "volume"), _volumeKnob)
{
    const float pi = MathConstants<float>::pi;

    // ----- KNOB OSCILLATOR (2 scatti) -----
    // 0 = ore 12. -45 gradi = 7*pi/4 (stessa posizione), +45 gradi = 9*pi/4.
    _oscillatorKnob.setLookAndFeel (&_knobLookAndFeel);
    _oscillatorKnob.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    _oscillatorKnob.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
    _oscillatorKnob.setRotaryParameters (7.0f * pi / 4.0f,   // -45 gradi = Cycle
                                         9.0f * pi / 4.0f,   // +45 gradi = Saw
                                         true);
    addAndMakeVisible (_oscillatorKnob);

    // ----- KNOB VOLUME (continuo) -----
    // -150 gradi = 7*pi/6 (stessa posizione), +150 gradi = 17*pi/6.
    // A metà corsa il tappo è a 0 gradi, cioè con la tacca in alto.
    _volumeKnob.setLookAndFeel (&_volumeLookAndFeel);
    _volumeKnob.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    _volumeKnob.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
    _volumeKnob.setRotaryParameters (7.0f * pi / 6.0f,       // -150 gradi = volume 0
                                     17.0f * pi / 6.0f,      // +150 gradi = volume 1
                                     true);
    _volumeKnob.setDoubleClickReturnValue (true, 0.6);       // doppio clic = torna a 0.6
    addAndMakeVisible (_volumeKnob);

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
    setupLabel (_volumeLabel, "Volume",     Justification::centred);

    _titleLabel.setFont (FontOptions (20.0f, Font::bold));

    setSize (420, 300);
}

CustomAudioEditor::~CustomAudioEditor()
{
    // Stacca i look dei knob prima che vengano distrutti.
    _oscillatorKnob.setLookAndFeel (nullptr);
    _volumeKnob.setLookAndFeel (nullptr);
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
    area.removeFromTop (8);

    // Scritte in basso: Cycle e Saw sotto il knob di sinistra, Volume sotto quello di destra
    auto labelRow = area.removeFromBottom (24);
    auto leftLabels = labelRow.removeFromLeft (labelRow.getWidth() / 2);
    _cycleLabel.setBounds (leftLabels.removeFromLeft (leftLabels.getWidth() / 2));
    _sawLabel.setBounds (leftLabels);
    _volumeLabel.setBounds (labelRow);

    // Due knob quadrati, uno per colonna
    auto leftArea  = area.removeFromLeft (area.getWidth() / 2);
    auto rightArea = area;

    const int side = jmin (leftArea.getWidth(), leftArea.getHeight());
    _oscillatorKnob.setBounds (leftArea.withSizeKeepingCentre (side, side));
    _volumeKnob.setBounds (rightArea.withSizeKeepingCentre (side, side));
}
