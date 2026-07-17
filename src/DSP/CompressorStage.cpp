#include "CompressorStage.h"

CompressorStage::CompressorStage (Direction directionToUse)
    : direction (directionToUse)
{
}

void CompressorStage::prepare (const juce::dsp::ProcessSpec& spec)
{
    compressor.prepare (spec);
}

void CompressorStage::reset()
{
    compressor.reset();
}

void CompressorStage::setParameters (float newThresholdDb, float newRatio, float newAttackMs,
                                      float newReleaseMs, float newMakeupGainDb)
{
    thresholdDb = newThresholdDb;
    ratio = newRatio;
    attackMs = newAttackMs;
    releaseMs = newReleaseMs;
    makeupGainDb = newMakeupGainDb;

    // TODO: only valid for Direction::Downward right now.
    compressor.setThreshold (thresholdDb);
    compressor.setRatio (ratio);
    compressor.setAttack (attackMs);
    compressor.setRelease (releaseMs);
}

void CompressorStage::process (juce::dsp::AudioBlock<float>& block)
{
    // TODO: branch on direction once the Upward gain computer exists.
    // For now this just passes through downward compression.
    juce::dsp::ProcessContextReplacing<float> context (block);
    compressor.process (context);

    // TODO: apply makeupGainDb after compression.
    juce::ignoreUnused (makeupGainDb);
}