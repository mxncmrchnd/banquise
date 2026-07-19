#include "MasterCompressor.h"

MasterCompressor::MasterCompressor() = default;

void MasterCompressor::prepare(const juce::dsp::ProcessSpec &spec)
{
    compressStage.prepare(spec);
    boostStage.prepare(spec);

    gain.prepare(spec);
    gain.setRampDurationSeconds(0.02);
}

void MasterCompressor::reset()
{
    compressStage.reset();
    boostStage.reset();
    gain.reset();
}

void MasterCompressor::setCompressParameters(float thresholdDb, float ratio, float attackMs, float releaseMs)
{
    compressStage.setParameters(thresholdDb, ratio, attackMs, releaseMs);
}

void MasterCompressor::setBoostParameters(float thresholdDb, float ratio, float attackMs, float releaseMs)
{
    boostStage.setParameters(thresholdDb, ratio, attackMs, releaseMs);
}

void MasterCompressor::setGainDb(float gainDb)
{
    gain.setGainDecibels(gainDb);
}

void MasterCompressor::process(juce::dsp::AudioBlock<float> &block)
{
    compressStage.process(block);
    boostStage.process(block);

    juce::dsp::ProcessContextReplacing<float> gainContext(block);
    gain.process(gainContext);
}