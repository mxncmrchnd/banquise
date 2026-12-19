#pragma once

#include "../PluginProcessor.h"
#include "BandMeter.h"
#include "StageSection.h"
#include "LabeledKnob.h"
#include "LightToggle.h"

class MasterStrip : public juce::Component,
                     private juce::Timer
{
public:
    explicit MasterStrip(BanquiseAudioProcessor &processorToUse);
    ~MasterStrip() override;

    void paint(juce::Graphics &g) override;
    void resized() override;

    static constexpr int nameLabelHeight = 20;
    static constexpr int gainRowHeight = StageSection::rowHeight;
    static constexpr int toggleHeight = 26;
    static constexpr int sectionGap = 4;
    static constexpr int preferredHeight = nameLabelHeight + StageSection::preferredHeight * 2 + sectionGap * 2 + gainRowHeight + toggleHeight;

private:
    void timerCallback() override;
    void setPrePost (bool wantsPost);

    BanquiseAudioProcessor &processor;

    juce::Label nameLabel;
    BandMeter meter;
    StageSection compressSection;
    StageSection boostSection;
    LabeledKnob boostRangeKnob;
    LabeledKnob gainKnob;
    LightToggle preLight { "Pre" };
    LightToggle postLight { "Post" };

    static constexpr float thresholdPaddingDb = 6.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MasterStrip)
};