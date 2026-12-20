#include "ParameterLayout.h"
#include "Parameters.h"

namespace
{
    using Param = juce::AudioParameterFloat;
    using Range = juce::NormalisableRange<float>;

    struct StageDefaults
    {
        float thresholdDb, ratio, attackMs, releaseMs;
    };

    // Slower on the lows (keeps the punch), faster on the highs. The highs also
    // get lower thresholds, since most music has less level there.
    constexpr StageDefaults bandCompressDefaults[] { { -18.0f, 2.0f, 30.0f, 200.0f },
                                                     { -20.0f, 2.0f, 10.0f, 120.0f },
                                                     { -26.0f, 2.0f, 3.0f, 80.0f } };
    constexpr StageDefaults bandBoostDefaults[] { { -40.0f, 2.0f, 20.0f, 250.0f },
                                                  { -40.0f, 2.0f, 20.0f, 200.0f },
                                                  { -44.0f, 2.0f, 10.0f, 150.0f } };

    // At 1:1 the master does nothing until its ratios are raised
    constexpr StageDefaults masterCompressDefaults { -6.0f, 1.0f, 30.0f, 200.0f };
    constexpr StageDefaults masterBoostDefaults { -50.0f, 1.0f, 20.0f, 250.0f };

    void addStageParams (juce::AudioProcessorValueTreeState::ParameterLayout& layout,
                          const juce::String& idPrefix, const juce::String& displayPrefix,
                          const StageDefaults& defaults)
    {
        layout.add (std::make_unique<Param> (
            juce::ParameterID { idPrefix + "_threshold", 1 }, displayPrefix + " Threshold",
            Range { -60.0f, 0.0f, 0.1f }, defaults.thresholdDb,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));

        layout.add (std::make_unique<Param> (
            juce::ParameterID { idPrefix + "_ratio", 1 }, displayPrefix + " Ratio",
            Range { 1.0f, 20.0f, 0.01f, 0.4f }, defaults.ratio,
            juce::AudioParameterFloatAttributes().withLabel (":1")));

        layout.add (std::make_unique<Param> (
            juce::ParameterID { idPrefix + "_attack", 1 }, displayPrefix + " Attack",
            Range { 0.1f, 200.0f, 0.01f, 0.3f }, defaults.attackMs,
            juce::AudioParameterFloatAttributes().withLabel ("ms")));

        layout.add (std::make_unique<Param> (
            juce::ParameterID { idPrefix + "_release", 1 }, displayPrefix + " Release",
            Range { 1.0f, 1000.0f, 0.1f, 0.3f }, defaults.releaseMs,
            juce::AudioParameterFloatAttributes().withLabel ("ms")));
    }

    // The most gain the boost can add
    void addBoostRange (juce::AudioProcessorValueTreeState::ParameterLayout& layout,
                        const juce::String& id, const juce::String& displayPrefix)
    {
        layout.add (std::make_unique<Param> (
            juce::ParameterID { id, 1 }, displayPrefix + " Boost Range",
            Range { 0.0f, 24.0f, 0.1f }, 6.0f,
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
                        bandCompressDefaults[band]);

        addStageParams (layout,
                        "band_" + ParamIDs::bandName (band) + "_boost",
                        displayName + " Boost",
                        bandBoostDefaults[band]);

        addBoostRange (layout, ParamIDs::bandBoostRangeParam (band), displayName);

        // Per-band makeup gain
        layout.add (std::make_unique<Param> (
            juce::ParameterID { ParamIDs::bandGainParam (band), 1 }, displayName + " Gain",
            Range { -24.0f, 24.0f, 0.1f }, 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));
    }

    // Master compress + boost
    addStageParams (layout, "master_compress", "Master Compress", masterCompressDefaults);
    addStageParams (layout, "master_boost", "Master Boost", masterBoostDefaults);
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