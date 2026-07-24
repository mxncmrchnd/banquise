#pragma once

#include "../PluginProcessor.h"
#include "BandMeter.h"
#include "StageSection.h"
#include "LabeledKnob.h"

class MasterStrip : public juce::Component
{
public:
    explicit MasterStrip(BanquiseAudioProcessor &processorToUse);

    void paint(juce::Graphics &g) override;
    void resized() override;

    static constexpr int nameLabelHeight = 20;
    static constexpr int gainRowHeight = StageSection::rowHeight;
    static constexpr int toggleHeight = 26;
    static constexpr int sectionGap = 4;
    static constexpr int preferredHeight = nameLabelHeight + StageSection::preferredHeight * 2 + sectionGap * 2 + gainRowHeight + toggleHeight;

private:
    BanquiseAudioProcessor &processor;

    juce::Label nameLabel;
    BandMeter meter;
    StageSection compressSection;
    StageSection boostSection;
    LabeledKnob gainKnob;
    juce::TextButton prePostButton;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> prePostAttachment;

    static constexpr float thresholdPaddingDb = 6.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MasterStrip)
};