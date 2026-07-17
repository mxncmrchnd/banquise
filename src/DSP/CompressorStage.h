#pragma once

#include <juce_dsp/juce_dsp.h>

class CompressorStage
{
public:
    enum class Direction
    {
        Downward,   // classic compression: gain reduction above threshold
        Upward      // "boost": gain increase below threshold
    };

    explicit CompressorStage (Direction directionToUse);

    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();

    void setParameters (float thresholdDb, float ratio, float attackMs, float releaseMs, float makeupGainDb);

    void process (juce::dsp::AudioBlock<float>& block);

private:
    Direction direction;

    // TODO: juce::dsp::Compressor only implements downward compression.
    // For Direction::Downward this can wrap juce::dsp::Compressor directly.
    // For Direction::Upward, a custom envelope follower + gain computer
    // will be needed (see notes from design discussion).
    juce::dsp::Compressor<float> compressor;

    float thresholdDb = -24.0f;
    float ratio = 2.0f;
    float attackMs = 10.0f;
    float releaseMs = 100.0f;
    float makeupGainDb = 0.0f;
};