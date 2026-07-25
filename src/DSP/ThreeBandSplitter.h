#pragma once

#include <juce_dsp/juce_dsp.h>

class ThreeBandSplitter
{
public:
    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    void setLowMidFrequency (float hz);
    void setMidHighFrequency (float hz);

    float getLowMidFrequency() const  { return lowMidFreq; }
    float getMidHighFrequency() const { return midHighFreq; }

    void process (const juce::dsp::AudioBlock<float>& input,
                  juce::dsp::AudioBlock<float>& lowBlock,
                  juce::dsp::AudioBlock<float>& midBlock,
                  juce::dsp::AudioBlock<float>& highBlock);

private:
    juce::dsp::LinkwitzRileyFilter<float> lowMidLowPass, lowMidHighPass;

    juce::dsp::LinkwitzRileyFilter<float> midHighLowPass, midHighHighPass;

    float lowMidFreq  = 200.0f;
    float midHighFreq = 2000.0f;

    static constexpr float minCrossoverRatio = 1.26f;

    static constexpr float floorHz   = 20.0f;
    static constexpr float ceilingHz = 20000.0f;

    void applyBothFilters();
};