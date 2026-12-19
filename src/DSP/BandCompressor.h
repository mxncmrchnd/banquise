#pragma once

#include <juce_dsp/juce_dsp.h>
#include "DynamicsStage.h"
#include "MeterSource.h"

class BandCompressor : public MeterSource
{
public:
    BandCompressor();

    void prepare(const juce::dsp::ProcessSpec &spec);
    void reset();

    void setParameters(const DynamicsStage::Params &compress, const DynamicsStage::Params &boost, float boostRangeDb);
    void setGainDb(float gainDb);

    float getCompressThresholdDb() const override { return dynamics.getCompressThresholdDb(); }
    float getBoostThresholdDb() const override { return dynamics.getBoostThresholdDb(); }

    void process(juce::dsp::AudioBlock<float> &block);

    void setSoloed(bool shouldBeSoloed) { soloed = shouldBeSoloed; }
    bool isSoloed() const { return soloed; }

private:
    DynamicsStage dynamics;
    juce::dsp::Gain<float> gain;

    bool soloed = false;

    static void pushPeak(PeakReadout &target, const juce::dsp::AudioBlock<float> &block);
};
