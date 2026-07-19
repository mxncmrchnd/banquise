#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../DSP/BandCompressor.h"
#include "Theme.h"

class BandMeter : public juce::Component,
                   private juce::Timer
{
public:
    explicit BandMeter (BandCompressor& bandToDisplay);
    ~BandMeter() override;

    void paint (juce::Graphics& g) override;

private:
    void timerCallback() override;
    void updateDisplayValue (float& displayDb, float rawLinearLevel);

    BandCompressor& band;

    float preDisplayDb  = minDb;
    float postDisplayDb = minDb;

    static constexpr float minDb = -60.0f;
    static constexpr float maxDb = 0.0f;

    // Coefficients for the timer smoother
    static constexpr float attackCoeff  = 0.2f;
    static constexpr float releaseCoeff = 0.92f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BandMeter)
};