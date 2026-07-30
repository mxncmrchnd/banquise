#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <vector>
#include "../DSP/MeterSource.h"
#include "Theme.h"

class BandMeter : public juce::Component,
                  private juce::Timer
{
public:
    explicit BandMeter(MeterSource &sourceToDisplay);
    ~BandMeter() override;

    void paint(juce::Graphics &g) override;

    // Bar + gap + tick + label gap + enough room for a "-60"-sized label.
    static constexpr int preferredWidth = 46;

private:
    void timerCallback() override;
    void updateDisplayValue(float &displayDb, float rawLinearLevel);

    // Builds the dB gradation marks: every 3dB down to -12, every 6dB down to
    // -24, then every 12dB down to minDb (and up from 0 to maxDb).
    static std::vector<float> buildGradationValues();

    MeterSource &source;

    std::vector<float> gradationValues;

    float preDisplayDb = minDb;
    float postDisplayDb = minDb;

    static constexpr float minDb = -60.0f;
    static constexpr float maxDb = 6.0f; // headroom above 0dB

    static constexpr float attackCoeff = 0.2f;
    static constexpr float releaseCoeff = 0.92f;

    // Side-scale layout.
    static constexpr float barWidth = 12.0f;
    static constexpr float scaleGap = 4.0f;
    static constexpr float tickLength = 4.0f;
    static constexpr float labelGap = 3.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BandMeter)
};