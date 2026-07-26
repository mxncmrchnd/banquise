#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "BanquiseLookAndFeel.h"

class LabeledKnob : public juce::Component
{
public:
    LabeledKnob(juce::AudioProcessorValueTreeState &apvts, const juce::String &paramID, const juce::String &displayLabel, bool compactValueText = false, const juce::String &unitSuffix = {});

    void resized() override;

    juce::Slider &getSlider() { return slider; }

private:
    juce::Slider slider;
    juce::Label label;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;

    static constexpr int maxKnobSize = 55;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LabeledKnob)
};