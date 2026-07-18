#pragma once

#include <juce_dsp/juce_dsp.h>
#include "CompressorStage.h"

class BandCompressor
{
public:
    BandCompressor();

    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    void setCompressParameters (float thresholdDb, float ratio, float attackMs, float releaseMs, float makeupGainDb);
    void setBoostParameters (float thresholdDb, float ratio, float attackMs, float releaseMs, float makeupGainDb);

    float getCompressThresholdDb() const { return compressParams.thresholdDb; }
    float getBoostThresholdDb() const    { return boostParams.thresholdDb; }

    void process (juce::dsp::AudioBlock<float>& block);

    void setSoloed (bool shouldBeSoloed) { soloed = shouldBeSoloed; }
    bool isSoloed() const { return soloed; }

    float getPreLevel() const  { return preLevel.load(); }
    float getPostLevel() const { return postLevel.load(); }

private:
    CompressorStage compressStage { CompressorStage::Direction::Downward };
    CompressorStage boostStage    { CompressorStage::Direction::Upward };

    bool soloed = false;

    std::atomic<float> preLevel  { 0.0f };
    std::atomic<float> postLevel { 0.0f };

    // TODO: replace with a proper peak/RMS follower + decay smoothing.
    void updateLevel (std::atomic<float>& target, const juce::dsp::AudioBlock<float>& block);

    // Padding between compress and boost
    static constexpr float thresholdPaddingDb = 6.0f;

    struct StageParams
    {
        float thresholdDb;
        float ratio;
        float attackMs;
        float releaseMs;
        float makeupGainDb;
    };

    StageParams compressParams { -18.0f, 4.0f, 10.0f, 100.0f, 0.0f };
    StageParams boostParams    { -40.0f, 3.0f, 30.0f, 200.0f, 0.0f };

    void applyBothStages();
};