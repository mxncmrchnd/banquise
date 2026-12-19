#pragma once

#include <juce_core/juce_core.h>

namespace ParamIDs
{
    enum Band
    {
        Low = 0,
        Mid = 1,
        High = 2
    };

    inline juce::String bandName(int bandIndex)
    {
        switch (bandIndex)
        {
        case Low:
            return "low";
        case Mid:
            return "mid";
        case High:
            return "high";
        default:
            jassertfalse;
            return "band" + juce::String(bandIndex);
        }
    }

    inline juce::String bandParam(int bandIndex, const juce::String &stage, const juce::String &param)
    {
        return "band_" + bandName(bandIndex) + "_" + stage + "_" + param;
    }

    inline juce::String masterParam(const juce::String &stage, const juce::String &param)
    {
        return "master_" + stage + "_" + param;
    }

    inline juce::String bandGainParam(int bandIndex)
    {
        return "band_" + bandName(bandIndex) + "_gain";
    }

    inline juce::String bandBoostRangeParam(int bandIndex)
    {
        return bandParam(bandIndex, "boost", "range");
    }

    static const juce::String masterBoostRange = "master_boost_range";
    static const juce::String mix = "mix";
    static const juce::String masterGain = "master_gain";
    static const juce::String solo = "solo";
    static const juce::String masterPrePost = "master_prepost";
    static const juce::String crossoverLowMid = "crossover_low_mid";
    static const juce::String crossoverMidHigh = "crossover_mid_high";
}