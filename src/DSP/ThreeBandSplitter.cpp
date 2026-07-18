#include "ThreeBandSplitter.h"

void ThreeBandSplitter::prepare (const juce::dsp::ProcessSpec& spec)
{
    using Type = juce::dsp::LinkwitzRileyFilter<float>::Type;

    lowMidLowPass.setType  (Type::lowpass);
    lowMidHighPass.setType (Type::highpass);
    midHighLowPass.setType  (Type::lowpass);
    midHighHighPass.setType (Type::highpass);

    lowMidLowPass.prepare (spec);
    lowMidHighPass.prepare (spec);
    midHighLowPass.prepare (spec);
    midHighHighPass.prepare (spec);

    setCrossoverFrequencies (lowMidFreq, midHighFreq);
}

void ThreeBandSplitter::reset()
{
    lowMidLowPass.reset();
    lowMidHighPass.reset();
    midHighLowPass.reset();
    midHighHighPass.reset();
}

void ThreeBandSplitter::setCrossoverFrequencies (float lowMidHz, float midHighHz)
{
    lowMidFreq  = lowMidHz;
    midHighFreq = midHighHz;

    lowMidLowPass.setCutoffFrequency  (lowMidFreq);
    lowMidHighPass.setCutoffFrequency (lowMidFreq);
    midHighLowPass.setCutoffFrequency  (midHighFreq);
    midHighHighPass.setCutoffFrequency (midHighFreq);
}

void ThreeBandSplitter::process (const juce::dsp::AudioBlock<float>& input,
                                  juce::dsp::AudioBlock<float>& lowBlock,
                                  juce::dsp::AudioBlock<float>& midBlock,
                                  juce::dsp::AudioBlock<float>& highBlock)
{
    jassert (lowBlock.getNumChannels() == input.getNumChannels());
    jassert (lowBlock.getNumSamples()  == input.getNumSamples());
    jassert (midBlock.getNumChannels() == input.getNumChannels());
    jassert (highBlock.getNumChannels() == input.getNumChannels());

    // Stage 1: split into low vs. (mid+high) at lowMidFreq
    lowBlock.copyFrom (input);
    highBlock.copyFrom (input); // temporarily holds the combined mid+high signal

    juce::dsp::ProcessContextReplacing<float> lowContext (lowBlock);
    lowMidLowPass.process (lowContext);

    juce::dsp::ProcessContextReplacing<float> combinedContext (highBlock);
    lowMidHighPass.process (combinedContext);

    // Stage 2: split the combined mid+high signal (in highBlock) into mid vs. high
    midBlock.copyFrom (highBlock);

    juce::dsp::ProcessContextReplacing<float> midContext (midBlock);
    midHighLowPass.process (midContext);

    juce::dsp::ProcessContextReplacing<float> highContext (highBlock);
    midHighHighPass.process (highContext);
}