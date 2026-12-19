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

    // Level bar + gap + tick + label gap + a "-60"-sized label + gain change bar.
    static constexpr int preferredWidth = 54;

private:
    void timerCallback() override;

    // A displayed dB value: jumps up to new peaks, falls back smoothly.
    struct Display
    {
        float valueDb;
        float restDb; // where it falls to when the audio stops
        float targetDb = restDb;
        int ticksWithoutData = 0;

        void update(bool hasNewData, float newDb);
    };

    void paintGainChange(juce::Graphics &g, juce::Rectangle<float> bar, juce::Rectangle<float> readout);

    // Builds the dB gradation marks: every 3dB down to -12, every 6dB down to
    // -24, then every 12dB down to minDb (and up from 0 to maxDb).
    static std::vector<float> buildGradationValues();

    MeterSource &source;

    std::vector<float> gradationValues;


    static constexpr float minDb = -60.0f;
    static constexpr float maxDb = 6.0f; // headroom above 0dB

    static constexpr float releaseCoeff = 0.92f;
    // Large host buffers can be longer than a few repaints: hold until then.
    static constexpr int maxTicksWithoutData = 12;

    Display input{minDb, minDb};
    Display output{minDb, minDb};
    Display compression{0.0f, 0.0f};
    Display boost{0.0f, 0.0f};

    // Gain change bar: centred on 0 dB, boost goes up, compression goes down.
    static constexpr float gainChangeRangeDb = 24.0f;
    static constexpr float gainChangeBarWidth = 8.0f;
    static constexpr float readoutHeight = 14.0f;

    // Side-scale layout.
    static constexpr float barWidth = 12.0f;
    static constexpr float scaleGap = 4.0f;
    static constexpr float tickLength = 4.0f;
    static constexpr float labelGap = 3.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BandMeter)
};