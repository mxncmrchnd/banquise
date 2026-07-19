#pragma once

#include <juce_dsp/juce_dsp.h>
#include "CompressorStage.h"

class MasterCompressor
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

    void setPrePost(PrePost newMode) { mode = newMode; }
    PrePost getPrePost() const { return mode; }

    void process(juce::dsp::AudioBlock<float> &block);

private:
    CompressorStage compressStage{CompressorStage::Direction::Downward};
    CompressorStage boostStage{CompressorStage::Direction::Upward};
    juce::dsp::Gain<float> gain;

    PrePost mode = PrePost::Post;
};