#include "MasterCompressor.h"

MasterCompressor::MasterCompressor() = default;

void MasterCompressor::prepare (const juce::dsp::ProcessSpec& spec)
{
    compressStage.prepare (spec);
    boostStage.prepare (spec);
}

void MasterCompressor::reset()
{
    compressStage.reset();
    boostStage.reset();
}

void MasterCompressor::setCompressParameters (float thresholdDb, float ratio, float attackMs,
                                               float releaseMs, float makeupGainDb)
{
    compressStage.setParameters (thresholdDb, ratio, attackMs, releaseMs, makeupGainDb);
}

void MasterCompressor::setBoostParameters (float thresholdDb, float ratio, float attackMs,
                                            float releaseMs, float makeupGainDb)
{
    boostStage.setParameters (thresholdDb, ratio, attackMs, releaseMs, makeupGainDb);
}

void MasterCompressor::process (juce::dsp::AudioBlock<float>& block)
{
    compressStage.process (block);
    boostStage.process (block);
}