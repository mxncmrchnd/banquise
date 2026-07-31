#pragma once

#include <juce_dsp/juce_dsp.h>

class CompressorStage
{
public:
    enum class Direction
    {
        Downward,
        Upward
    };

    explicit CompressorStage(Direction directionToUse);

    void prepare(const juce::dsp::ProcessSpec &spec);
    void reset();

    void setParameters(float thresholdDb, float ratio, float attackMs, float releaseMs);

    void process(juce::dsp::AudioBlock<float> &block);

    float getCurrentGainDb() const { return currentGainDb.load(); }

private:
    Direction direction;

    juce::dsp::Compressor<float> compressor;

    float thresholdDb = -24.0f;
    float ratio = 2.0f;
    float attackMs = 10.0f;
    float releaseMs = 100.0f;

    std::atomic<float> currentGainDb{0.0f};

    // Upward state
    double sampleRate = 44100.0;
    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;
    float envelopePower =   0.0f;
    static constexpr float maxBoostDb = 9.0f;
    static constexpr float silenceFloorDb = -70.0f;
    float safetyGain = 1.0f;
    float safetyCoeff = 0.0f;
    static constexpr float safetyTimeMs = 4.0f;
    float floorGain = 1.0f;
    float floorCoeff = 0.0f;
    static constexpr float floorGateTimeMs = 3.0f;

    void updateEnvelopeCoefficients();
    void processUpward(juce::dsp::AudioBlock<float> &block);
};