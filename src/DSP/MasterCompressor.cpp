#include "MasterCompressor.h"

MasterCompressor::MasterCompressor() = default;

void MasterCompressor::prepare(const juce::dsp::ProcessSpec &spec)
{
    dynamics.prepare(spec);

    gain.prepare(spec);
    gain.setRampDurationSeconds(0.02);
}

void MasterCompressor::reset()
{
    dynamics.reset();
    gain.reset();
}

void MasterCompressor::setParameters(const DynamicsStage::Params &compress, const DynamicsStage::Params &boost, float boostRangeDb)
{
    dynamics.setParameters(compress, boost, boostRangeDb);
}

void MasterCompressor::setGainDb(float gainDb)
{
    gain.setGainDecibels(gainDb);
}

void MasterCompressor::process(juce::dsp::AudioBlock<float> &block)
{
    pushPeak(inputLevel, block);

    dynamics.process(block);
    compressionDb.push(dynamics.getBlockCompressionDb());
    boostDb.push(dynamics.getBlockBoostDb());

    juce::dsp::ProcessContextReplacing<float> gainContext(block);
    gain.process(gainContext);

    pushPeak(outputLevel, block);
}

void MasterCompressor::pushPeak(PeakReadout &target, const juce::dsp::AudioBlock<float> &block)
{
    float peak = 0.0f;

    for (size_t ch = 0; ch < block.getNumChannels(); ++ch)
    {
        auto *data = block.getChannelPointer(ch);
        for (size_t i = 0; i < block.getNumSamples(); ++i)
            peak = juce::jmax(peak, std::abs(data[i]));
    }

    target.push(peak);
}