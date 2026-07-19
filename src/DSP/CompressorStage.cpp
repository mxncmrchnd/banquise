#include "CompressorStage.h"

CompressorStage::CompressorStage(Direction directionToUse)
    : direction(directionToUse)
{
}

void CompressorStage::prepare(const juce::dsp::ProcessSpec &spec)
{
    compressor.prepare(spec);

    sampleRate = spec.sampleRate;
    updateEnvelopeCoefficients();
    envelopeDb = -100.0f;
}

void CompressorStage::reset()
{
    compressor.reset();
    envelopeDb = -100.0f;
}

void CompressorStage::setParameters(float newThresholdDb, float newRatio, float newAttackMs,
                                    float newReleaseMs)
{
    thresholdDb = newThresholdDb;
    ratio = newRatio;
    attackMs = newAttackMs;
    releaseMs = newReleaseMs;

    if (direction == Direction::Downward)
    {
        compressor.setThreshold(thresholdDb);
        compressor.setRatio(juce::jmax(1.0f, ratio));
        compressor.setAttack(attackMs);
        compressor.setRelease(releaseMs);
    }
    else
    {
        updateEnvelopeCoefficients();
    }
}

void CompressorStage::updateEnvelopeCoefficients()
{
    const float attackSeconds = juce::jmax(0.0001f, attackMs * 0.001f);
    const float releaseSeconds = juce::jmax(0.0001f, releaseMs * 0.001f);

    attackCoeff = std::exp(-1.0f / (attackSeconds * (float)sampleRate));
    releaseCoeff = std::exp(-1.0f / (releaseSeconds * (float)sampleRate));
}

namespace
{
    float peakLevelDb(const juce::dsp::AudioBlock<float> &block)
    {
        float peak = 0.0f;

        for (size_t ch = 0; ch < block.getNumChannels(); ++ch)
        {
            auto *data = block.getChannelPointer(ch);
            for (size_t i = 0; i < block.getNumSamples(); ++i)
                peak = juce::jmax(peak, std::abs(data[i]));
        }

        return juce::Decibels::gainToDecibels(peak, -100.0f);
    }
}

void CompressorStage::process(juce::dsp::AudioBlock<float> &block)
{
    if (direction == Direction::Upward)
    {
        processUpward(block);
        return;
    }

    const float preDb = peakLevelDb(block);

    juce::dsp::ProcessContextReplacing<float> context(block);
    compressor.process(context);

    const float postDb = peakLevelDb(block);

    const float estimatedGrDb = juce::jmax(0.0f, preDb - postDb);
    currentGainDb.store(estimatedGrDb);
}

void CompressorStage::processUpward(juce::dsp::AudioBlock<float> &block)
{
    const auto numChannels = block.getNumChannels();
    const auto numSamples = block.getNumSamples();

    float maxGainAppliedDb = 0.0f;

    for (size_t i = 0; i < numSamples; ++i)
    {
        float sampleMax = 0.0f;
        for (size_t ch = 0; ch < numChannels; ++ch)
            sampleMax = juce::jmax(sampleMax, std::abs(block.getChannelPointer(ch)[i]));

        const float sampleDb = juce::Decibels::gainToDecibels(sampleMax, -100.0f);

        const float coeff = (sampleDb > envelopeDb) ? attackCoeff : releaseCoeff;
        envelopeDb = coeff * envelopeDb + (1.0f - coeff) * sampleDb;

        float gainDb = 0.0f;
        if (envelopeDb > silenceFloorDb && envelopeDb < thresholdDb)
            gainDb = (thresholdDb - envelopeDb) * (1.0f - 1.0f / juce::jmax(1.0f, ratio));

        gainDb = juce::jmin(gainDb, maxBoostDb);

        if (sampleDb >= thresholdDb)
            gainDb = 0.0f;

        maxGainAppliedDb = juce::jmax(maxGainAppliedDb, gainDb);

        const float gainLinear = juce::Decibels::decibelsToGain(gainDb);

        for (size_t ch = 0; ch < numChannels; ++ch)
            block.getChannelPointer(ch)[i] *= gainLinear;
    }

    currentGainDb.store(maxGainAppliedDb);
}