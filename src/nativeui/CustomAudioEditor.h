#pragma once

#include "JuceHeader.h"
#include "RNBO.h"
#include "RNBO_JuceAudioProcessor.h"
#include "KnobBinaryData.h"

// ---------------------------------------------------------------------
// Knob OSCILLATOR: PNG con 2 fotogrammi (-45 gradi = Cycle, +45 gradi = Saw).
// Non gira l'immagine: mostra il fotogramma giusto in base al valore.
// ---------------------------------------------------------------------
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

        const bool horizontal = knobImage.getWidth() >= knobImage.getHeight();

        const int frameW = horizontal ? knobImage.getWidth() / numFrames : knobImage.getWidth();
        const int frameH = horizontal ? knobImage.getHeight() : knobImage.getHeight() / numFrames;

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

// ---------------------------------------------------------------------
// Knob VOLUME continuo: disco fermo (volume_base.png) + tappo che gira
// (volume_cap.png). Il tappo gira attorno al centro del disco.
// ---------------------------------------------------------------------
class VolumeKnobLookAndFeel : public LookAndFeel_V4
{
public:
    VolumeKnobLookAndFeel()
    {
        baseImage = ImageCache::getFromMemory (KnobBinaryData::volume_base_png,
                                               KnobBinaryData::volume_base_pngSize);
        capImage  = ImageCache::getFromMemory (KnobBinaryData::volume_cap_png,
                                               KnobBinaryData::volume_cap_pngSize);
    }

    void drawRotarySlider (Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle, float rotaryEndAngle,
                           Slider&) override
    {
        if (baseImage.isNull() || capImage.isNull())
            return;

        auto bounds = Rectangle<float> ((float) x, (float) y, (float) width, (float) height);
        const float side = jmin (bounds.getWidth(), bounds.getHeight());
        const auto centre = bounds.getCentre();

        // Il disco riempie il quadrato; il tappo ha la stessa scala, quindi
        // resta in proporzione anche se il PNG del tappo è più piccolo.
        const float scale = side / (float) jmax (baseImage.getWidth(), baseImage.getHeight());

        g.setImageResamplingQuality (Graphics::highResamplingQuality);

        // 1) Disco fermo
        auto baseArea = Rectangle<float> ((float) baseImage.getWidth()  * scale,
                                          (float) baseImage.getHeight() * scale).withCentre (centre);
        g.drawImage (baseImage, baseArea);

        // 2) Tappo che gira
        const float angle = rotaryStartAngle
                          + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        auto capArea = Rectangle<float> ((float) capImage.getWidth()  * scale,
                                         (float) capImage.getHeight() * scale).withCentre (centre);

        auto transform = AffineTransform::scale (scale)
                             .translated (capArea.getX(), capArea.getY())
                             .rotated (angle, centre.x, centre.y);

        g.drawImageTransformed (capImage, transform);
    }

private:
    Image baseImage, capImage;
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

    // I look and feel devono stare PRIMA degli slider, così vengono distrutti per ultimi.
    KnobLookAndFeel       _knobLookAndFeel;
    VolumeKnobLookAndFeel _volumeLookAndFeel;

    // Gli slider devono stare PRIMA degli attachment.
    Slider _oscillatorKnob;   // 2 scatti: -45 gradi = Cycle, +45 gradi = Saw
    Slider _volumeKnob;       // continuo: da -150 a +150 gradi

    Label  _titleLabel;
    Label  _cycleLabel, _sawLabel;
    Label  _volumeLabel;

    SliderParameterAttachment _oscillatorAttachment;
    SliderParameterAttachment _volumeAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CustomAudioEditor)
};
