#include "BandCompressor.h"

BandCompressor::BandCompressor() = default;

void BandCompressor::prepare(const juce::dsp::ProcessSpec &spec)
{
    compressStage.prepare(spec);
    boostStage.prepare(spec);
}

void BandCompressor::reset()
{
    compressStage.reset();
    boostStage.reset();
}

void BandCompressor::setCompressParameters(float thresholdDb, float ratio, float attackMs,
                                           float releaseMs, float makeupGainDb)
{
    compressParams = {thresholdDb, ratio, attackMs, releaseMs, makeupGainDb};

    const float maxBoostThreshold = compressParams.thresholdDb - thresholdPaddingDb;
    if (boostParams.thresholdDb > maxBoostThreshold)
        boostParams.thresholdDb = maxBoostThreshold;

    applyBothStages();
}

void BandCompressor::setBoostParameters(float thresholdDb, float ratio, float attackMs,
                                        float releaseMs, float makeupGainDb)
{
    boostParams = {thresholdDb, ratio, attackMs, releaseMs, makeupGainDb};

    const float minCompressThreshold = boostParams.thresholdDb + thresholdPaddingDb;
    if (compressParams.thresholdDb < minCompressThreshold)
        compressParams.thresholdDb = minCompressThreshold;

    applyBothStages();
}

void BandCompressor::applyBothStages()
{
    compressStage.setParameters(compressParams.thresholdDb, compressParams.ratio,
                                compressParams.attackMs, compressParams.releaseMs,
                                compressParams.makeupGainDb);

    boostStage.setParameters(boostParams.thresholdDb, boostParams.ratio,
                             boostParams.attackMs, boostParams.releaseMs,
                             boostParams.makeupGainDb);
}

void BandCompressor::process(juce::dsp::AudioBlock<float> &block)
{
    updateLevel(preLevel, block);

    compressStage.process(block);
    boostStage.process(block);

    updateLevel(postLevel, block);
}

void BandCompressor::updateLevel(std::atomic<float> &target, const juce::dsp::AudioBlock<float> &block)
{
    // TODO: replace with a real peak/RMS follower with attack/release smoothing
    // suitable for driving the pre/post meter in the editor.
    float peak = 0.0f;

    for (size_t ch = 0; ch < block.getNumChannels(); ++ch)
    {
        auto *data = block.getChannelPointer(ch);
        for (size_t i = 0; i < block.getNumSamples(); ++i)
            peak = juce::jmax(peak, std::abs(data[i]));
    }

    target.store(peak);
}