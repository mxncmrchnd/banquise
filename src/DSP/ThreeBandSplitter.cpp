#include "ThreeBandSplitter.h"

void ThreeBandSplitter::prepare(const juce::dsp::ProcessSpec &spec)
{
    using Type = juce::dsp::LinkwitzRileyFilter<float>::Type;

    lowMidLowPass.setType(Type::lowpass);
    lowMidHighPass.setType(Type::highpass);
    midHighLowPass.setType(Type::lowpass);
    midHighHighPass.setType(Type::highpass);

    lowMidLowPass.prepare(spec);
    lowMidHighPass.prepare(spec);
    midHighLowPass.prepare(spec);
    midHighHighPass.prepare(spec);

    lowMidFreqSmoothed.reset(spec.sampleRate, freqRampSeconds);
    midHighFreqSmoothed.reset(spec.sampleRate, freqRampSeconds);
    lowMidFreqSmoothed.setCurrentAndTargetValue(lowMidFreq);
    midHighFreqSmoothed.setCurrentAndTargetValue(midHighFreq);

    lowMidLowPass.setCutoffFrequency(lowMidFreq);
    lowMidHighPass.setCutoffFrequency(lowMidFreq);
    midHighLowPass.setCutoffFrequency(midHighFreq);
    midHighHighPass.setCutoffFrequency(midHighFreq);
}

void ThreeBandSplitter::reset()
{
    lowMidLowPass.reset();
    lowMidHighPass.reset();
    midHighLowPass.reset();
    midHighHighPass.reset();
}

void ThreeBandSplitter::setLowMidFrequency(float hz)
{
    const float structuralMax = ceilingHz / minCrossoverRatio;
    const float dynamicMax = midHighFreq / minCrossoverRatio;
    const float effectiveMax = juce::jmin(structuralMax, dynamicMax);

    lowMidFreq = juce::jlimit(floorHz, effectiveMax, hz);

    // Update the target only; process() advances toward it gradually.
    lowMidFreqSmoothed.setTargetValue(lowMidFreq);
}

void ThreeBandSplitter::setMidHighFrequency(float hz)
{
    const float structuralMin = floorHz * minCrossoverRatio;
    const float dynamicMin = lowMidFreq * minCrossoverRatio;
    const float effectiveMin = juce::jmax(structuralMin, dynamicMin);

    midHighFreq = juce::jlimit(effectiveMin, ceilingHz, hz);

    midHighFreqSmoothed.setTargetValue(midHighFreq);
}

void ThreeBandSplitter::process(const juce::dsp::AudioBlock<float> &input,
                                juce::dsp::AudioBlock<float> &lowBlock,
                                juce::dsp::AudioBlock<float> &midBlock,
                                juce::dsp::AudioBlock<float> &highBlock)
{
    jassert(lowBlock.getNumChannels() == input.getNumChannels());
    jassert(lowBlock.getNumSamples() == input.getNumSamples());
    jassert(midBlock.getNumChannels() == input.getNumChannels());
    jassert(highBlock.getNumChannels() == input.getNumChannels());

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

        lowMidLowPass.setCutoffFrequency(lowMidNow);
        lowMidHighPass.setCutoffFrequency(lowMidNow);
        midHighLowPass.setCutoffFrequency(midHighNow);
        midHighHighPass.setCutoffFrequency(midHighNow);

        auto lowChunk = lowBlock.getSubBlock(start, chunkSize);
        auto midChunk = midBlock.getSubBlock(start, chunkSize);
        auto highChunk = highBlock.getSubBlock(start, chunkSize);

        // Stage 1: split into low vs. (mid+high) at lowMidFreq
        juce::dsp::ProcessContextReplacing<float> lowContext(lowChunk);
        lowMidLowPass.process(lowContext);

        juce::dsp::ProcessContextReplacing<float> combinedContext(highChunk);
        lowMidHighPass.process(combinedContext);

        // Stage 2: split the combined mid+high signal (in highChunk) into mid vs. high
        midChunk.copyFrom(highChunk);

        juce::dsp::ProcessContextReplacing<float> midContext(midChunk);
        midHighLowPass.process(midContext);

        juce::dsp::ProcessContextReplacing<float> highContext(highChunk);
        midHighHighPass.process(highContext);

        start += chunkSize;
    }
}