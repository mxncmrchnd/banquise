#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "BanquiseLookAndFeel.h"

class LabeledKnob : public juce::Component
{
public:
    LabeledKnob(juce::AudioProcessorValueTreeState &apvts, const juce::String &paramID, const juce::String &displayLabel, bool compactValueText = false, const juce::String &unitSuffix = {});

    void resized() override;

    juce::Slider &getSlider() { return slider; }

    // Limits the value while the user moves the knob. Values from the host
    // (session load, automation) are always shown as they are.
    std::function<double(double)> limitUserValue;

private:
    juce::Slider slider;
    bool userIsChanging = false;
    juce::Label label;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;

    static constexpr int maxKnobSize = 55;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LabeledKnob)
};