#pragma once

#include <juce_core/juce_core.h>

// Centralized parameter ID functions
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

    // Example :  bandParam(Low, "compress", "threshold") -> "band_low_compress_threshold"
    inline juce::String bandParam(int bandIndex, const juce::String &stage, const juce::String &param)
    {
        return "band_" + bandName(bandIndex) + "_" + stage + "_" + param;
    }

    inline juce::String masterParam(const juce::String &stage, const juce::String &param)
    {
        return "master_" + stage + "_" + param;
    }

    static const juce::String solo = "solo";
    static const juce::String masterPrePost = "master_prepost";
    static const juce::String crossoverLowMid = "crossover_low_mid";
    static const juce::String crossoverMidHigh = "crossover_mid_high";
}