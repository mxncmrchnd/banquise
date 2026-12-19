#pragma once

#include <juce_dsp/juce_dsp.h>

class ThreeBandSplitter
{
public:
    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    // Set together so the result never depends on earlier values. If they are
    // too close, the mid/high crossover gives way.
    void setFrequencies (float lowMidHz, float midHighHz);

    float getLowMidFrequency() const  { return lowMidFreq; }
    float getMidHighFrequency() const { return midHighFreq; }

    // dryBlock is processed in place: it gets the same phase shift as the sum
    // of the bands, so the two can be mixed without comb filtering.
    void process (const juce::dsp::AudioBlock<float>& input,
                  juce::dsp::AudioBlock<float>& lowBlock,
                  juce::dsp::AudioBlock<float>& midBlock,
                  juce::dsp::AudioBlock<float>& highBlock,
                  juce::dsp::AudioBlock<float>& dryBlock);

private:
    juce::dsp::LinkwitzRileyFilter<float> lowMidLowPass, lowMidHighPass;

    juce::dsp::LinkwitzRileyFilter<float> midHighLowPass, midHighHighPass;

    // The mid and high bands go through the mid/high split, which shifts their
    // phase. The low band gets the same shift so the three bands sum flat.
    juce::dsp::LinkwitzRileyFilter<float> lowAllPass;

    juce::dsp::LinkwitzRileyFilter<float> dryLowMidAllPass, dryMidHighAllPass;

    void updateFrequencies();
    void setCutoffs (float lowMidHz, float midHighHz);

    double sampleRate = 44100.0;
    float requestedLowMid = 200.0f;
    float requestedMidHigh = 2000.0f;

    float lowMidFreq  = 200.0f;
    float midHighFreq = 2000.0f;

    // Cutoff targets are smoothed rather than applied to the filters
    // instantly. setFrequencies is called every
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
    static constexpr float maxSampleRateRatio = 0.45f; // keeps the cutoffs below Nyquist

    static constexpr float freqRampSeconds = 0.03f; // 30ms glide to target
    static constexpr int coeffUpdateInterval = 32;   // samples between coefficient recalculations
};