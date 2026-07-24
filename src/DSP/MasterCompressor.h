#pragma once

#include <juce_dsp/juce_dsp.h>
#include "CompressorStage.h"
#include "MeterSource.h"

class MasterCompressor : public MeterSource
{
public:
    enum class PrePost
    {
        Pre,
        Post
    };

    MasterCompressor();

    void prepare(const juce::dsp::ProcessSpec &spec);
    void reset();

    void setCompressParameters(float thresholdDb, float ratio, float attackMs, float releaseMs);
    void setBoostParameters(float thresholdDb, float ratio, float attackMs, float releaseMs);
    void setGainDb(float gainDb);

    float getCompressThresholdDb() const override { return compressParams.thresholdDb; }
    float getBoostThresholdDb() const override { return boostParams.thresholdDb; }

    float getPreLevel() const override { return preLevel.load(); }
    float getPostLevel() const override { return postLevel.load(); }

    void setPrePost(PrePost newMode) { mode = newMode; }
    PrePost getPrePost() const { return mode; }

    void process(juce::dsp::AudioBlock<float> &block);

private:
    CompressorStage compressStage{CompressorStage::Direction::Downward};
    CompressorStage boostStage{CompressorStage::Direction::Upward};
    juce::dsp::Gain<float> gain;

    PrePost mode = PrePost::Post;

    std::atomic<float> preLevel{0.0f};
    std::atomic<float> postLevel{0.0f};

    void updateLevel(std::atomic<float> &target, const juce::dsp::AudioBlock<float> &block);

    static constexpr float thresholdPaddingDb = 6.0f;
    static constexpr float floorDb = -60.0f;
    static constexpr float ceilingDb = 0.0f;

    struct StageParams
    {
        float thresholdDb;
        float ratio;
        float attackMs;
        float releaseMs;
    };

    StageParams compressParams{-6.0f, 2.0f, 15.0f, 150.0f};
    StageParams boostParams{-50.0f, 2.0f, 30.0f, 250.0f};

    void applyBothStages();
};