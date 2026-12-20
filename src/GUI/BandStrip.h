#pragma once

#include "../PluginProcessor.h"
#include "BandMeter.h"
#include "StageSection.h"
#include "LabeledKnob.h"
#include "PillToggle.h"

class BandStrip : public juce::Component
{
public:
    BandStrip(BanquiseAudioProcessor &processorToUse, int bandIndexToUse);

    void paint(juce::Graphics &g) override;
    void resized() override;

    static constexpr int sectionGap = 6;
    static constexpr int preferredHeight = Style::panelTitleHeight + StageSection::preferredHeight * 2 + sectionGap * 2 + LabeledKnob::preferredHeight + Style::panelPadding;

private:
    BanquiseAudioProcessor &processor;
    int bandIndex;

    BandMeter meter;
    StageSection compressSection;
    StageSection boostSection;
    LabeledKnob boostRangeKnob;
    LabeledKnob gainKnob;
    PillToggle soloToggle;

    static constexpr float thresholdPaddingDb = 6.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BandStrip)
};