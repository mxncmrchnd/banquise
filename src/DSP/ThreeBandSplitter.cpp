#include "ThreeBandSplitter.h"

void ThreeBandSplitter::prepare(const juce::dsp::ProcessSpec &spec)
{
    sampleRate = spec.sampleRate;
    updateFrequencies();

    using Type = juce::dsp::LinkwitzRileyFilter<float>::Type;

    lowMidLowPass.setType(Type::lowpass);
    lowMidHighPass.setType(Type::highpass);
    midHighLowPass.setType(Type::lowpass);
    midHighHighPass.setType(Type::highpass);
    lowAllPass.setType(Type::allpass);
    dryLowMidAllPass.setType(Type::allpass);
    dryMidHighAllPass.setType(Type::allpass);

    lowMidLowPass.prepare(spec);
    lowMidHighPass.prepare(spec);
    midHighLowPass.prepare(spec);
    midHighHighPass.prepare(spec);
    lowAllPass.prepare(spec);
    dryLowMidAllPass.prepare(spec);
    dryMidHighAllPass.prepare(spec);

    lowMidFreqSmoothed.reset(spec.sampleRate, freqRampSeconds);
    midHighFreqSmoothed.reset(spec.sampleRate, freqRampSeconds);
    lowMidFreqSmoothed.setCurrentAndTargetValue(lowMidFreq);
    midHighFreqSmoothed.setCurrentAndTargetValue(midHighFreq);

    setCutoffs(lowMidFreq, midHighFreq);
}

void ThreeBandSplitter::reset()
{
    lowMidLowPass.reset();
    lowMidHighPass.reset();
    midHighLowPass.reset();
    midHighHighPass.reset();
    lowAllPass.reset();
    dryLowMidAllPass.reset();
    dryMidHighAllPass.reset();
}

void ThreeBandSplitter::setFrequencies(float lowMidHz, float midHighHz)
{
    requestedLowMid = lowMidHz;
    requestedMidHigh = midHighHz;
    updateFrequencies();
}

void ThreeBandSplitter::updateFrequencies()
{
    const float maxHz = juce::jmin(ceilingHz, (float)sampleRate * maxSampleRateRatio);

    lowMidFreq = juce::jlimit(floorHz, maxHz / minCrossoverRatio, requestedLowMid);
    midHighFreq = juce::jlimit(juce::jmin(lowMidFreq * minCrossoverRatio, maxHz), maxHz, requestedMidHigh);

    // Update the targets only; process() advances toward them gradually.
    lowMidFreqSmoothed.setTargetValue(lowMidFreq);
    midHighFreqSmoothed.setTargetValue(midHighFreq);
}

void ThreeBandSplitter::setCutoffs(float lowMidHz, float midHighHz)
{
    lowMidLowPass.setCutoffFrequency(lowMidHz);
    lowMidHighPass.setCutoffFrequency(lowMidHz);
    midHighLowPass.setCutoffFrequency(midHighHz);
    midHighHighPass.setCutoffFrequency(midHighHz);
    lowAllPass.setCutoffFrequency(midHighHz);
    dryLowMidAllPass.setCutoffFrequency(lowMidHz);
    dryMidHighAllPass.setCutoffFrequency(midHighHz);
}

void ThreeBandSplitter::process(const juce::dsp::AudioBlock<float> &input,
                                juce::dsp::AudioBlock<float> &lowBlock,
                                juce::dsp::AudioBlock<float> &midBlock,
                                juce::dsp::AudioBlock<float> &highBlock,
                                juce::dsp::AudioBlock<float> &dryBlock)
{
    jassert(lowBlock.getNumChannels() == input.getNumChannels());
    jassert(lowBlock.getNumSamples() == input.getNumSamples());
    jassert(midBlock.getNumChannels() == input.getNumChannels());
    jassert(highBlock.getNumChannels() == input.getNumChannels());
    jassert(dryBlock.getNumChannels() == input.getNumChannels());

    lowBlock.copyFrom(input);
    highBlock.copyFrom(input);

    const auto numSamples = input.getNumSamples();
    size_t start = 0;

    // Process in small chunks, recomputing filter coefficients once per
    // chunk from the smoothed frequency values. This bounds how large a
    // single coefficient change can be, regardless of how abruptly the
    // host automation moves the crossover parameter between blocks.
    while (start < numSamples)
    {
        const size_t chunkSize = juce::jmin((size_t)coeffUpdateInterval, numSamples - start);

        const float lowMidNow = lowMidFreqSmoothed.getCurrentValue();
        const float midHighNow = midHighFreqSmoothed.getCurrentValue();
        lowMidFreqSmoothed.skip((int)chunkSize);
        midHighFreqSmoothed.skip((int)chunkSize);

        setCutoffs(lowMidNow, midHighNow);

        auto lowChunk = lowBlock.getSubBlock(start, chunkSize);
        auto midChunk = midBlock.getSubBlock(start, chunkSize);
        auto highChunk = highBlock.getSubBlock(start, chunkSize);

        // Stage 1: split into low vs. (mid+high) at lowMidFreq
        juce::dsp::ProcessContextReplacing<float> lowContext(lowChunk);
        lowMidLowPass.process(lowContext);
        lowAllPass.process(lowContext);

        juce::dsp::ProcessContextReplacing<float> combinedContext(highChunk);
        lowMidHighPass.process(combinedContext);

        // Stage 2: split the combined mid+high signal (in highChunk) into mid vs. high
        midChunk.copyFrom(highChunk);

        juce::dsp::ProcessContextReplacing<float> midContext(midChunk);
        midHighLowPass.process(midContext);

        juce::dsp::ProcessContextReplacing<float> highContext(highChunk);
        midHighHighPass.process(highContext);

        auto dryChunk = dryBlock.getSubBlock(start, chunkSize);
        juce::dsp::ProcessContextReplacing<float> dryContext(dryChunk);
        dryLowMidAllPass.process(dryContext);
        dryMidHighAllPass.process(dryContext);

        start += chunkSize;
    }
}