#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "LabeledKnob.h"
#include "Theme.h"

class StageSection : public juce::Component
{
public:
    StageSection(juce::AudioProcessorValueTreeState &apvts, const juce::String &idPrefix,
                 const juce::String &title);

    void paint(juce::Graphics &g) override;
    void resized() override;

    juce::Slider &getThresholdSlider() { return threshold.getSlider(); }

private:
    juce::String sectionTitle;

    LabeledKnob threshold, ratio, gain, attack, release;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StageSection)
};