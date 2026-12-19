#include "ParameterLayout.h"
#include "Parameters.h"

namespace
{
    using Param = juce::AudioParameterFloat;
    using Range = juce::NormalisableRange<float>;

    void addStageParams (juce::AudioProcessorValueTreeState::ParameterLayout& layout,
                          const juce::String& idPrefix, const juce::String& displayPrefix,
                          float defaultThresholdDb)
    {
        layout.add (std::make_unique<Param> (
            juce::ParameterID { idPrefix + "_threshold", 1 }, displayPrefix + " Threshold",
            Range { -60.0f, 0.0f, 0.1f }, defaultThresholdDb,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));

        layout.add (std::make_unique<Param> (
            juce::ParameterID { idPrefix + "_ratio", 1 }, displayPrefix + " Ratio",
            Range { 1.0f, 20.0f, 0.01f, 0.4f }, 2.0f,
            juce::AudioParameterFloatAttributes().withLabel (":1")));

        layout.add (std::make_unique<Param> (
            juce::ParameterID { idPrefix + "_attack", 1 }, displayPrefix + " Attack",
            Range { 0.1f, 200.0f, 0.01f, 0.3f }, 10.0f,
            juce::AudioParameterFloatAttributes().withLabel ("ms")));

        layout.add (std::make_unique<Param> (
            juce::ParameterID { idPrefix + "_release", 1 }, displayPrefix + " Release",
            Range { 1.0f, 1000.0f, 0.1f, 0.3f }, 100.0f,
            juce::AudioParameterFloatAttributes().withLabel ("ms")));
    }

    // The most gain the boost can add
    void addBoostRange (juce::AudioProcessorValueTreeState::ParameterLayout& layout,
                        const juce::String& id, const juce::String& displayPrefix)
    {
        layout.add (std::make_unique<Param> (
            juce::ParameterID { id, 1 }, displayPrefix + " Boost Range",
            Range { 0.0f, 24.0f, 0.1f }, 9.0f,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));
    }
}

juce::AudioProcessorValueTreeState::ParameterLayout ParameterLayout::create()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Bands
    for (int band = 0; band < 3; ++band)
    {
        const auto displayName = ParamIDs::bandName (band).toUpperCase();

        addStageParams (layout,
                        "band_" + ParamIDs::bandName (band) + "_compress",
                        displayName + " Compress",
                        -18.0f);

        addStageParams (layout,
                        "band_" + ParamIDs::bandName (band) + "_boost",
                        displayName + " Boost",
                        -40.0f);

        addBoostRange (layout, ParamIDs::bandBoostRangeParam (band), displayName);

        // Per-band makeup gain
        layout.add (std::make_unique<Param> (
            juce::ParameterID { ParamIDs::bandGainParam (band), 1 }, displayName + " Gain",
            Range { -24.0f, 24.0f, 0.1f }, 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));
    }

    // Master compress + boost
    addStageParams (layout, "master_compress", "Master Compress", -6.0f);
    addStageParams (layout, "master_boost", "Master Boost", -50.0f);
    addBoostRange (layout, ParamIDs::masterBoostRange, "Master");

    // Master overall makeup gain
    layout.add (std::make_unique<Param> (
        juce::ParameterID { ParamIDs::masterGain, 1 }, "Master Gain",
        Range { -24.0f, 24.0f, 0.1f }, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    // Dry/wet mix
    layout.add (std::make_unique<Param> (
        juce::ParameterID { ParamIDs::mix, 1 }, "Mix",
        Range { 0.0f, 100.0f, 0.1f }, 100.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    // Master pre/post
    layout.add (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { ParamIDs::masterPrePost, 1 }, "Master Pre/Post",
        juce::StringArray { "Pre", "Post" }, 1)); // default index 1 = "Post"

    // Solo
    layout.add (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { ParamIDs::solo, 1 }, "Solo",
        juce::StringArray { "None", "Low", "Mid", "High" }, 0)); // default index 0 = "None"

    // Crossover frequencies
    layout.add (std::make_unique<Param> (
        juce::ParameterID { ParamIDs::crossoverLowMid, 1 }, "Low/Mid Crossover",
        Range { 20.0f, 2000.0f, 1.0f, 0.3f }, 200.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));

    layout.add (std::make_unique<Param> (
        juce::ParameterID { ParamIDs::crossoverMidHigh, 1 }, "Mid/High Crossover",
        Range { 200.0f, 20000.0f, 1.0f, 0.3f }, 2000.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));

    return layout;
}