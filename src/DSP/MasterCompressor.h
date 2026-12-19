#pragma once

#include <juce_dsp/juce_dsp.h>
#include "DynamicsStage.h"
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

    void setParameters(const DynamicsStage::Params &compress, const DynamicsStage::Params &boost, float boostRangeDb);
    void setGainDb(float gainDb);

    float getCompressThresholdDb() const override { return dynamics.getCompressThresholdDb(); }
    float getBoostThresholdDb() const override { return dynamics.getBoostThresholdDb(); }

    void setPrePost(PrePost newMode) { mode = newMode; }
    PrePost getPrePost() const { return mode; }

    void process(juce::dsp::AudioBlock<float> &block);

private:
    DynamicsStage dynamics;
    juce::dsp::Gain<float> gain;

    PrePost mode = PrePost::Post;

    static void pushPeak(PeakReadout &target, const juce::dsp::AudioBlock<float> &block);
};
