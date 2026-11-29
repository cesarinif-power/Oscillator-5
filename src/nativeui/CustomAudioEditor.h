#pragma once

#include "JuceHeader.h"
#include "RNBO.h"
#include "RNBO_JuceAudioProcessor.h"
#include "KnobBinaryData.h"

// Usa il tuo PNG con 2 fotogrammi (-45 gradi = Cycle, +45 gradi = Saw).
// Non gira l'immagine: mostra il fotogramma giusto in base al valore.
class KnobLookAndFeel : public LookAndFeel_V4
{
public:
    KnobLookAndFeel()
    {
        knobImage = ImageCache::getFromMemory (KnobBinaryData::knob_png,
                                               KnobBinaryData::knob_pngSize);
    }

    void drawRotarySlider (Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional,
                           float /*rotaryStartAngle*/, float /*rotaryEndAngle*/,
                           Slider&) override
    {
        if (knobImage.isNull())
            return;

        const int numFrames = 2;

        // Se l'immagine è più larga che alta, i fotogrammi sono affiancati,
        // altrimenti sono uno sopra l'altro.
        const bool horizontal = knobImage.getWidth() >= knobImage.getHeight();

        const int frameW = horizontal ? knobImage.getWidth() / numFrames : knobImage.getWidth();
        const int frameH = horizontal ? knobImage.getHeight() : knobImage.getHeight() / numFrames;

        // Valore basso = fotogramma 0 (Cycle), valore alto = fotogramma 1 (Saw)
        const int frame = sliderPosProportional >= 0.5f ? 1 : 0;

        const int srcX = horizontal ? frame * frameW : 0;
        const int srcY = horizontal ? 0 : frame * frameH;

        auto frameImage = knobImage.getClippedImage (Rectangle<int> (srcX, srcY, frameW, frameH));

        g.setImageResamplingQuality (Graphics::highResamplingQuality);
        g.drawImage (frameImage,
                     Rectangle<float> ((float) x, (float) y, (float) width, (float) height),
                     RectanglePlacement::centred);
    }

private:
    Image knobImage;
};

class CustomAudioEditor : public AudioProcessorEditor
{
public:
    CustomAudioEditor (RNBO::JuceAudioProcessor* const p, RNBO::CoreObject& rnboObject);
    ~CustomAudioEditor() override;
    void paint (Graphics& g) override;
    void resized() override;

private:
    RNBO::JuceAudioProcessor* _audioProcessor;
    RNBO::CoreObject&         _rnboObject;

    // Deve stare PRIMA degli slider, così viene distrutto per ultimo.
    KnobLookAndFeel _knobLookAndFeel;

    // Gli slider devono stare PRIMA degli attachment.
    Slider _oscillatorKnob;   // knob: -45 gradi = Cycle, +45 gradi = Saw
    Slider _volumeSlider;

    Label  _titleLabel;
    Label  _cycleLabel, _sawLabel;
    Label  _volumeLabel;

    SliderParameterAttachment _oscillatorAttachment;
    SliderParameterAttachment _volumeAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CustomAudioEditor)
};
