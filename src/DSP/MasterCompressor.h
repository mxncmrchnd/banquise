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

    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    void setCompressParameters (float thresholdDb, float ratio, float attackMs, float releaseMs, float makeupGainDb);
    void setBoostParameters (float thresholdDb, float ratio, float attackMs, float releaseMs, float makeupGainDb);

    void setPrePost (PrePost newMode) { mode = newMode; }
    PrePost getPrePost() const { return mode; }

    void process (juce::dsp::AudioBlock<float>& block);

private:
    CompressorStage compressStage { CompressorStage::Direction::Downward };
    CompressorStage boostStage    { CompressorStage::Direction::Upward };

    PrePost mode = PrePost::Post;
};