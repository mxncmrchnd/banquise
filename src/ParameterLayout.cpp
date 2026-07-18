#include "ParameterLayout.h"
#include "Parameters.h"

namespace
{
    using Param = juce::AudioParameterFloat;
    using Range = juce::NormalisableRange<float>;

    // Adds the 5 params (threshold/ratio/attack/release/gain) for one stage
    // (Compress or Boost) of one owner (a band or the master strip).
    //   idPrefix      e.g. "band_low_compress" or "master_boost"
    //   displayPrefix e.g. "LOW Compress" or "Master Boost"
    void addStageParams(juce::AudioProcessorValueTreeState::ParameterLayout &layout,
                        const juce::String &idPrefix, const juce::String &displayPrefix,
                        float defaultThresholdDb)
    {
        layout.add(std::make_unique<Param>(
            juce::ParameterID{idPrefix + "_threshold", 1}, displayPrefix + " Threshold",
            Range{-60.0f, 0.0f, 0.1f}, defaultThresholdDb, "dB"));

        layout.add(std::make_unique<Param>(
            juce::ParameterID{idPrefix + "_ratio", 1}, displayPrefix + " Ratio",
            Range{1.0f, 20.0f, 0.01f, 0.4f}, 2.0f, ":1"));

        layout.add(std::make_unique<Param>(
            juce::ParameterID{idPrefix + "_attack", 1}, displayPrefix + " Attack",
            Range{0.1f, 200.0f, 0.01f, 0.3f}, 10.0f, "ms"));

        layout.add(std::make_unique<Param>(
            juce::ParameterID{idPrefix + "_release", 1}, displayPrefix + " Release",
            Range{1.0f, 1000.0f, 0.1f, 0.3f}, 100.0f, "ms"));

        layout.add(std::make_unique<Param>(
            juce::ParameterID{idPrefix + "_gain", 1}, displayPrefix + " Gain",
            Range{-24.0f, 24.0f, 0.1f}, 0.0f, "dB"));
    }
}

juce::AudioProcessorValueTreeState::ParameterLayout ParameterLayout::create()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Per-band Compress/Boost
    for (int band = 0; band < 3; ++band)
    {
        const auto displayName = ParamIDs::bandName(band).toUpperCase();

        addStageParams(layout,
                       "band_" + ParamIDs::bandName(band) + "_compress",
                       displayName + " Compress",
                       -18.0f);

        addStageParams(layout,
                       "band_" + ParamIDs::bandName(band) + "_boost",
                       displayName + " Boost",
                       -40.0f);
    }

    // Master Compress/Boost
    addStageParams(layout, "master_compress", "Master Compress", -6.0f);
    addStageParams(layout, "master_boost", "Master Boost", -50.0f);

    // Master pre/post
    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID{ParamIDs::masterPrePost, 1}, "Master Pre/Post",
        juce::StringArray{"Pre", "Post"}, 1)); // default index 1 = "Post"

    // Solo
    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID{ParamIDs::solo, 1}, "Solo",
        juce::StringArray{"None", "Low", "Mid", "High"}, 0));

    // Crossover frequencies
    // Log-skewed ranges (skew 0.2-0.3) so the control feels perceptually even across the frequency spectrum rather than bunching all the useful range into the top of the slider's travel.
    layout.add(std::make_unique<Param>(
        juce::ParameterID{ParamIDs::crossoverLowMid, 1}, "Low/Mid Crossover",
        Range{20.0f, 2000.0f, 1.0f, 0.3f}, 200.0f, "Hz"));

    layout.add(std::make_unique<Param>(
        juce::ParameterID{ParamIDs::crossoverMidHigh, 1}, "Mid/High Crossover",
        Range{200.0f, 20000.0f, 1.0f, 0.3f}, 2000.0f, "Hz"));

    return layout;
}