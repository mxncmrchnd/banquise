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

    // Cutoff targets are smoothed rather than applied to the filters
    // instantly. setLowMidFrequency/setMidHighFrequency are called every
    // processBlock with the latest automation value; jumping the filter
    // coefficients straight to that value each time is a discontinuity
    // relative to the filter's existing internal state (equivalent to
    // injecting a small impulse), which is audible as clicking/distortion
    // on sustained material during a crossover sweep. process() advances
    // these ramps in small chunks instead of applying one jump per block.
    juce::SmoothedValue<float> lowMidFreqSmoothed;
    juce::SmoothedValue<float> midHighFreqSmoothed;

    static constexpr float minCrossoverRatio = 1.26f;

    static constexpr float floorHz   = 20.0f;
    static constexpr float ceilingHz = 20000.0f;

    static constexpr float freqRampSeconds = 0.03f; // 30ms glide to target
    static constexpr int coeffUpdateInterval = 32;   // samples between coefficient recalculations
};