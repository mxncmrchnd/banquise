#include "CompressorStage.h"

CompressorStage::CompressorStage(Direction directionToUse)
    : direction(directionToUse)
{
}

void CompressorStage::prepare(const juce::dsp::ProcessSpec &spec)
{
    compressor.prepare(spec);
    sampleRate = spec.sampleRate;
    safetyCoeff = std::exp(-1.0f / (safetyTimeMs * 0.001f * (float)sampleRate));
    safetyGain = 1.0f;
    floorCoeff = std::exp(-1.0f / (floorGateTimeMs * 0.001f * (float)sampleRate));
    floorGain = 1.0f;
    updateEnvelopeCoefficients();
    envelopePower = 0.0f;
}

void CompressorStage::reset()
{
    compressor.reset();
    envelopePower = 0.0f;
    safetyGain = 1.0f;
    floorGain = 1.0f;
}

void CompressorStage::setParameters(float newThresholdDb, float newRatio, float newAttackMs, float newReleaseMs)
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

// Uses RMS instead of peak-following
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
        const float instPower = sampleMax * sampleMax;
        const float coeff = (instPower > envelopePower) ? attackCoeff : releaseCoeff;
        envelopePower = coeff * envelopePower + (1.0f - coeff) * instPower;
        const float envelopeDb = juce::Decibels::gainToDecibels(std::sqrt(envelopePower), -100.0f);
        float gainDb = 0.0f;
        if (envelopeDb < thresholdDb)
            gainDb = (thresholdDb - envelopeDb) * (1.0f - 1.0f / juce::jmax(1.0f, ratio));
        const float targetFloorGain = (envelopeDb > silenceFloorDb) ? 1.0f : 0.0f;
        floorGain = floorCoeff * floorGain + (1.0f - floorCoeff) * targetFloorGain;
        gainDb *= floorGain;
        gainDb = juce::jmin(gainDb, maxBoostDb);
        const float targetSafetyGain = (sampleDb >= thresholdDb) ? 0.0f : 1.0f;
        safetyGain = safetyCoeff * safetyGain + (1.0f - safetyCoeff) * targetSafetyGain;
        gainDb *= safetyGain;
        maxGainAppliedDb = juce::jmax(maxGainAppliedDb, gainDb);
        const float gainLinear = juce::Decibels::decibelsToGain(gainDb);
        for (size_t ch = 0; ch < numChannels; ++ch)
            block.getChannelPointer(ch)[i] *= gainLinear;
    }
    currentGainDb.store(maxGainAppliedDb);
}