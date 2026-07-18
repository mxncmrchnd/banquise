#pragma once

#include <juce_dsp/juce_dsp.h>

class ThreeBandSplitter
{
public:
    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    // midHighHz must be greater than lowMidHz — no enforcement here yet
    // (TODO: add the same kind of hard constraint we're planning for the Compress/Boost threshold padding, once this is driven by APVTS).
    void setCrossoverFrequencies (float lowMidHz, float midHighHz);

    float getLowMidFrequency() const  { return lowMidFreq; }
    float getMidHighFrequency() const { return midHighFreq; }

    void process (const juce::dsp::AudioBlock<float>& input,
                  juce::dsp::AudioBlock<float>& lowBlock,
                  juce::dsp::AudioBlock<float>& midBlock,
                  juce::dsp::AudioBlock<float>& highBlock);

private:
    // First split: low vs. everything above it.
    juce::dsp::LinkwitzRileyFilter<float> lowMidLowPass, lowMidHighPass;

    // Second split: applied to the "everything above lowMidFreq" signal, dividing it into mid vs. high.
    juce::dsp::LinkwitzRileyFilter<float> midHighLowPass, midHighHighPass;

    float lowMidFreq  = 200.0f;
    float midHighFreq = 2000.0f;
};