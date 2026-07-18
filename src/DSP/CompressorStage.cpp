#include "CompressorStage.h"

CompressorStage::CompressorStage (Direction directionToUse)
    : direction (directionToUse)
{
}

void CompressorStage::prepare (const juce::dsp::ProcessSpec& spec)
{
    compressor.prepare (spec);
    makeupGain.prepare (spec);
    makeupGain.setRampDurationSeconds (0.02); // avoid zipper noise on gain changes

    sampleRate = spec.sampleRate;
    updateEnvelopeCoefficients();
    envelopeDb = -100.0f;
}

void CompressorStage::reset()
{
    compressor.reset();
    makeupGain.reset();
    envelopeDb = -100.0f;
}

void CompressorStage::setParameters (float newThresholdDb, float newRatio, float newAttackMs,
                                      float newReleaseMs, float newMakeupGainDb)
{
    thresholdDb = newThresholdDb;
    ratio = newRatio;
    attackMs = newAttackMs;
    releaseMs = newReleaseMs;
    makeupGainDb = newMakeupGainDb;

    if (direction == Direction::Downward)
    {
        compressor.setThreshold (thresholdDb);
        compressor.setRatio (juce::jmax (1.0f, ratio)); // ratio < 1 is meaningless for downward comp
        compressor.setAttack (attackMs);
        compressor.setRelease (releaseMs);
    }
    else
    {
        updateEnvelopeCoefficients();
    }

    makeupGain.setGainDecibels (makeupGainDb);
}

void CompressorStage::updateEnvelopeCoefficients()
{
    // Standard one-pole ballistics coefficient: exp(-1 / (time_in_seconds * sampleRate)).
    // Guard against zero/negative times (instant response) to avoid div-by-zero.
    const float attackSeconds  = juce::jmax (0.0001f, attackMs  * 0.001f);
    const float releaseSeconds = juce::jmax (0.0001f, releaseMs * 0.001f);

    attackCoeff  = std::exp (-1.0f / (attackSeconds  * (float) sampleRate));
    releaseCoeff = std::exp (-1.0f / (releaseSeconds * (float) sampleRate));
}

namespace
{
    // Simple peak level in dB across all channels of a block, used only for
    // the coarse gain-reduction estimate below. Not a substitute for a real
    // metering ballistics implementation.
    float peakLevelDb (const juce::dsp::AudioBlock<float>& block)
    {
        float peak = 0.0f;

        for (size_t ch = 0; ch < block.getNumChannels(); ++ch)
        {
            auto* data = block.getChannelPointer (ch);
            for (size_t i = 0; i < block.getNumSamples(); ++i)
                peak = juce::jmax (peak, std::abs (data[i]));
        }

        return juce::Decibels::gainToDecibels (peak, -100.0f);
    }
}

void CompressorStage::process (juce::dsp::AudioBlock<float>& block)
{
    if (direction == Direction::Upward)
    {
        processUpward (block);
        return;
    }

    const float preDb = peakLevelDb (block);

    juce::dsp::ProcessContextReplacing<float> context (block);
    compressor.process (context);

    const float postDb = peakLevelDb (block);

    // Rough GR estimate: only meaningful once the compressor's envelope has
    // caught up, and only when the input is actually above threshold.
    // Good enough to drive a meter; not accurate sample-by-sample.
    const float estimatedGrDb = juce::jmax (0.0f, preDb - postDb);
    currentGainDb.store (estimatedGrDb);

    juce::dsp::ProcessContextReplacing<float> makeupContext (block);
    makeupGain.process (makeupContext);
}

void CompressorStage::processUpward (juce::dsp::AudioBlock<float>& block)
{
    const auto numChannels = block.getNumChannels();
    const auto numSamples  = block.getNumSamples();

    const float makeupGainLinear = juce::Decibels::decibelsToGain (makeupGainDb);
    float maxGainAppliedDb = 0.0f;

    for (size_t i = 0; i < numSamples; ++i)
    {
        // Stereo-linked envelope: track the loudest channel at this sample
        // so both channels get the same gain (avoids image shift).
        float sampleMax = 0.0f;
        for (size_t ch = 0; ch < numChannels; ++ch)
            sampleMax = juce::jmax (sampleMax, std::abs (block.getChannelPointer (ch)[i]));

        const float sampleDb = juce::Decibels::gainToDecibels (sampleMax, -100.0f);

        // One-pole ballistic follower: fast/slow depending on whether the
        // input is rising above or falling below the current envelope.
        const float coeff = (sampleDb > envelopeDb) ? attackCoeff : releaseCoeff;
        envelopeDb = coeff * envelopeDb + (1.0f - coeff) * sampleDb;

        // Mirror image of downward compression's gain computer, reflected
        // across the threshold: instead of pulling loud signal down toward
        // threshold, this pushes quiet signal up toward it.
        //   downward (envelope > threshold): outDb = thr + (envDb - thr) / ratio
        //   upward   (envelope < threshold): outDb = thr - (thr - envDb) / ratio
        // gainDb = outDb - envDb, which simplifies to the line below.
        float gainDb = 0.0f;
        if (envelopeDb > silenceFloorDb && envelopeDb < thresholdDb)
            gainDb = (thresholdDb - envelopeDb) * (1.0f - 1.0f / juce::jmax (1.0f, ratio));

        // Bound the spike that occurs when envelopeDb is still catching up
        // from a long silence (see maxBoostDb comment in the header).
        gainDb = juce::jmin (gainDb, maxBoostDb);

        // Safety check: never boost a sample that is, on its own raw level,
        // already above threshold — regardless of what the smoothed envelope
        // still thinks. Without this, a transient arriving right after
        // legitimately-boosted quiet content (e.g. a reverb tail) inherits
        // that residual gain for its first few samples, since the envelope
        // hasn't had time to fall yet. The envelope still controls *how much*
        // boost quiet material gets (for musical, non-jumpy behaviour); this
        // just guarantees a genuinely loud sample is never touched by it.
        if (sampleDb >= thresholdDb)
            gainDb = 0.0f;

        maxGainAppliedDb = juce::jmax (maxGainAppliedDb, gainDb);

        const float gainLinear = juce::Decibels::decibelsToGain (gainDb) * makeupGainLinear;

        for (size_t ch = 0; ch < numChannels; ++ch)
            block.getChannelPointer (ch)[i] *= gainLinear;
    }

    currentGainDb.store (maxGainAppliedDb);
}