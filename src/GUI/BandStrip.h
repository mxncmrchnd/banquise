#pragma once

#include "../PluginProcessor.h"
#include "BandMeter.h"
#include "StageSection.h"
#include "LabeledKnob.h"
#include "LightToggle.h"

class BandStrip : public juce::Component, private juce::Timer
{
public:
    BandStrip(BanquiseAudioProcessor &processorToUse, int bandIndexToUse);
    ~BandStrip() override;

    void paint(juce::Graphics &g) override;
    void resized() override;

    static constexpr int nameLabelHeight = 20;
    static constexpr int gainRowHeight = StageSection::rowHeight;
    static constexpr int soloHeight = 26;
    static constexpr int sectionGap = 4;
    static constexpr int preferredHeight = nameLabelHeight + StageSection::preferredHeight * 2 + sectionGap * 2 + gainRowHeight + soloHeight;

private:
    void timerCallback() override;
    void soloButtonClicked();

    BanquiseAudioProcessor &processor;
    int bandIndex;

    juce::Label bandNameLabel;
    BandMeter meter;
    StageSection compressSection;
    StageSection boostSection;
    LabeledKnob boostRangeKnob;
    LabeledKnob gainKnob;
    LightToggle soloLight { "Solo" };

    static constexpr float thresholdPaddingDb = 6.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BandStrip)
};