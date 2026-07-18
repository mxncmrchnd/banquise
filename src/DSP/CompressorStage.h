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

    float getCurrentGainDb() const { return currentGainDb.load(); }

private:
    Direction direction;

    juce::dsp::Compressor<float> compressor;
    juce::dsp::Gain<float> makeupGain;

    float thresholdDb = -24.0f;
    float ratio = 2.0f;
    float attackMs = 10.0f;
    float releaseMs = 100.0f;
    float makeupGainDb = 0.0f;

    std::atomic<float> currentGainDb { 0.0f };

    // --- Upward-only state: custom envelope follower ---
    double sampleRate = 44100.0;
    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;
    float envelopeDb = -100.0f; // running envelope level, stereo-linked (one value across all channels)

    static constexpr float maxBoostDb = 9.0f;

    static constexpr float silenceFloorDb = -70.0f;

    void updateEnvelopeCoefficients();
    void processUpward (juce::dsp::AudioBlock<float>& block);
};