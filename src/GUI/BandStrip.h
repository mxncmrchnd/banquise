#pragma once

#include "../PluginProcessor.h"
#include "BandMeter.h"
#include "StageSection.h"

class BandStrip : public juce::Component,
                  private juce::Timer
{
public:
    BandStrip(BanquiseAudioProcessor &processorToUse, int bandIndexToUse);
    ~BandStrip() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    void timerCallback() override;
    void soloButtonClicked();

    BanquiseAudioProcessor &processor;
    int bandIndex;

    juce::Label bandNameLabel;
    BandMeter meter;
    StageSection compressSection;
    StageSection boostSection;
    juce::TextButton soloButton;

    // TODO: worth sharing this constant from a single place if it needs to change.
    static constexpr float thresholdPaddingDb = 6.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BandStrip)
};