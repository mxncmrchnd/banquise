#include "DynamicsStage.h"

void DynamicsStage::prepare(const juce::dsp::ProcessSpec &spec)
{
    sampleRate = spec.sampleRate;
    peakWindowSamples = juce::jmax(1, (int)std::ceil(peakWindowMs * 0.001 * sampleRate));
    rmsCoeff = timeToCoeff(rmsTimeMs);
    transientCoeff = timeToCoeff(transientTimeMs);
    updateCoefficients();
    reset();
}

void DynamicsStage::reset()
{
    peakWindowPos = 0;
    currentWindowPeak = 0.0f;
    previousWindowPeak = 0.0f;
    meanPower = 0.0f;
    compressionDb = 0.0f;
    boostDb = 0.0f;
}

void DynamicsStage::setParameters(const Params &newCompress, const Params &newBoost, float boostRangeDb)
{
    boostRange = juce::jmax(0.0f, boostRangeDb);

    auto c = newCompress;
    auto b = newBoost;

    c.thresholdDb = juce::jlimit(floorDb + thresholdPaddingDb, ceilingDb, c.thresholdDb);
    b.thresholdDb = juce::jlimit(floorDb, c.thresholdDb - thresholdPaddingDb, b.thresholdDb);
    c.ratio = juce::jmax(1.0f, c.ratio);
    b.ratio = juce::jmax(1.0f, b.ratio);

    if (c == compress && b == boost)
        return;

    compress = c;
    boost = b;
    compressThresholdDb.store(c.thresholdDb);
    boostThresholdDb.store(b.thresholdDb);
    updateCoefficients();
}

float DynamicsStage::timeToCoeff(float ms) const
{
    return (float)std::exp(-1000.0 / (juce::jmax(0.01, (double)ms) * sampleRate));
}

void DynamicsStage::updateCoefficients()
{
    compressBallistics = {timeToCoeff(compress.attackMs), timeToCoeff(compress.releaseMs)};
    boostBallistics = {timeToCoeff(boost.attackMs), timeToCoeff(boost.releaseMs)};
}

namespace
{
    // How far x is past the threshold (x > 0), with a quadratic knee around 0.
    float softKnee(float x, float knee)
    {
        if (x <= -knee * 0.5f)
            return 0.0f;
        if (x >= knee * 0.5f)
            return x;
        const float t = x + knee * 0.5f;
        return t * t / (2.0f * knee);
    }
}

float DynamicsStage::getCompressionDb(float peakDb) const
{
    return softKnee(peakDb - compress.thresholdDb, kneeDb) * (1.0f - 1.0f / compress.ratio);
}

float DynamicsStage::getBoostDb(float rmsDb) const
{
    const float gainDb = softKnee(boost.thresholdDb - rmsDb, kneeDb) * (1.0f - 1.0f / boost.ratio);
    const float fade = juce::jlimit(0.0f, 1.0f, (rmsDb - boostFadeEndDb) / (boostFadeStartDb - boostFadeEndDb));
    return juce::jmin(gainDb, boostRange) * fade;
}

void DynamicsStage::process(juce::dsp::AudioBlock<float> &block)
{
    const auto numChannels = block.getNumChannels();
    const auto numSamples = block.getNumSamples();

    blockCompressionDb = 0.0f;
    blockBoostDb = 0.0f;

    for (size_t i = 0; i < numSamples; ++i)
    {
        // Detector: the loudest channel drives the gain of all of them
        float level = 0.0f;
        for (size_t ch = 0; ch < numChannels; ++ch)
            level = juce::jmax(level, std::abs(block.getChannelPointer(ch)[i]));

        if (peakWindowPos >= peakWindowSamples)
        {
            previousWindowPeak = currentWindowPeak;
            currentWindowPeak = 0.0f;
            peakWindowPos = 0;
        }
        ++peakWindowPos;
        currentWindowPeak = juce::jmax(currentWindowPeak, level);

        const float power = level * level;
        meanPower = power + rmsCoeff * (meanPower - power);

        const float peakDb = juce::Decibels::gainToDecibels(juce::jmax(currentWindowPeak, previousWindowPeak), silenceDb);
        const float rmsDb = juce::Decibels::gainToDecibels(std::sqrt(meanPower), silenceDb);

        // Compression
        const float targetCompression = getCompressionDb(peakDb);
        const float compressCoeff = targetCompression > compressionDb ? compressBallistics.attackCoeff
                                                                      : compressBallistics.releaseCoeff;
        compressionDb = targetCompression + compressCoeff * (compressionDb - targetCompression);

        // Boost
        const float boostLimit = juce::jmax(0.0f, boost.thresholdDb + transientHeadroomDb - peakDb);
        const float targetBoost = juce::jmin(getBoostDb(rmsDb), boostLimit);
        float boostCoeff = targetBoost < boostDb ? boostBallistics.attackCoeff
                                                 : boostBallistics.releaseCoeff;
        if (boostDb > boostLimit) // a transient: don't wait for the attack
            boostCoeff = juce::jmin(boostCoeff, transientCoeff);
        boostDb = targetBoost + boostCoeff * (boostDb - targetBoost);

        blockCompressionDb = juce::jmax(blockCompressionDb, compressionDb);
        blockBoostDb = juce::jmax(blockBoostDb, boostDb);

        const float gain = juce::Decibels::decibelsToGain(boostDb - compressionDb);
        for (size_t ch = 0; ch < numChannels; ++ch)
            block.getChannelPointer(ch)[i] *= gain;
    }
}
