#pragma once

#include "../PluginProcessor.h"
#include "LabeledKnob.h"

// The bottom row: crossover frequencies and dry/wet mix.
class CrossoverControls : public juce::Component
{
public:
    explicit CrossoverControls(BanquiseAudioProcessor &processorToUse);

    void resized() override;

    static constexpr int preferredHeight = 90; // label (16) + knob (~55) + breathing room

private:
    LabeledKnob lowMidKnob;
    LabeledKnob midHighKnob;
    LabeledKnob mixKnob;

    static constexpr float minCrossoverRatio = 1.26f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CrossoverControls)
};