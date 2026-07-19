#include "BandCompressor.h"

BandCompressor::BandCompressor() = default;

void BandCompressor::prepare(const juce::dsp::ProcessSpec &spec)
{
    compressStage.prepare(spec);
    boostStage.prepare(spec);

    gain.prepare(spec);
    gain.setRampDurationSeconds(0.02);
}

void BandCompressor::reset()
{
    compressStage.reset();
    boostStage.reset();
    gain.reset();
}

void BandCompressor::setCompressParameters(float thresholdDb, float ratio, float attackMs,
                                           float releaseMs)
{
    const float structuralMin = floorDb + thresholdPaddingDb;
    const float dynamicMin = boostParams.thresholdDb + thresholdPaddingDb;
    const float effectiveMin = juce::jmax(structuralMin, dynamicMin);

    compressParams = {juce::jlimit(effectiveMin, ceilingDb, thresholdDb),
                      ratio, attackMs, releaseMs};

    applyBothStages();
}

void BandCompressor::setBoostParameters(float thresholdDb, float ratio, float attackMs,
                                        float releaseMs)
{
    const float structuralMax = ceilingDb - thresholdPaddingDb;
    const float dynamicMax = compressParams.thresholdDb - thresholdPaddingDb;
    const float effectiveMax = juce::jmin(structuralMax, dynamicMax);

    boostParams = {juce::jlimit(floorDb, effectiveMax, thresholdDb),
                   ratio, attackMs, releaseMs};

    applyBothStages();
}

void BandCompressor::setGainDb(float gainDb)
{
    gain.setGainDecibels(gainDb);
}

void BandCompressor::applyBothStages()
{
    compressStage.setParameters(compressParams.thresholdDb, compressParams.ratio,
                                compressParams.attackMs, compressParams.releaseMs);

    boostStage.setParameters(boostParams.thresholdDb, boostParams.ratio,
                             boostParams.attackMs, boostParams.releaseMs);
}

void BandCompressor::process(juce::dsp::AudioBlock<float> &block)
{
    updateLevel(preLevel, block);

    compressStage.process(block);
    boostStage.process(block);

    updateLevel(postLevel, block);

    juce::dsp::ProcessContextReplacing<float> gainContext(block);
    gain.process(gainContext);
}

void BandCompressor::updateLevel(std::atomic<float> &target, const juce::dsp::AudioBlock<float> &block)
{
    float peak = 0.0f;

    for (size_t ch = 0; ch < block.getNumChannels(); ++ch)
    {
        auto *data = block.getChannelPointer(ch);
        for (size_t i = 0; i < block.getNumSamples(); ++i)
            peak = juce::jmax(peak, std::abs(data[i]));
    }

    target.store(peak);
}