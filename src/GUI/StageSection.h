#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "LabeledKnob.h"
#include "Theme.h"

class StageSection : public juce::Component
{
public:
    StageSection(juce::AudioProcessorValueTreeState &apvts, const juce::String &idPrefix, const juce::String &title);

    void paint(juce::Graphics &g) override;
    void resized() override;

    juce::Slider &getThresholdSlider() { return threshold.getSlider(); }

    static constexpr int titleHeight = 16;
    static constexpr int rowHeight = 74;
    static constexpr int preferredHeight = titleHeight + rowHeight * 2;

private:
    juce::String sectionTitle;

    // 2x2 grid: Threshold/Ratio top row, Attack/Release bottom row.
    LabeledKnob threshold, ratio, attack, release;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StageSection)
};