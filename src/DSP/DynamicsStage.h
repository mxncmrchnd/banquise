#pragma once

#include <juce_dsp/juce_dsp.h>

/**
    Downward compression and upward boost, sharing one stereo-linked detector
    and one gain stage, so every channel always gets the same gain.

    - Compression reads the peak level, held over at least one half-cycle at
      50 Hz so the gain doesn't ripple (and distort) on bass.
    - Boost reads the RMS level. Loud peaks limit it (see transientHeadroomDb).
    - Attack and release are the time constants (63 %) of the gain in dB.
      "Attack" always follows a rising level: more compression, less boost.
*/
class DynamicsStage
{
public:
    struct Params
    {
        float thresholdDb = 0.0f;
        float ratio = 1.0f;
        float attackMs = 10.0f;
        float releaseMs = 100.0f;

        bool operator==(const Params &other) const
        {
            return thresholdDb == other.thresholdDb && ratio == other.ratio
                   && attackMs == other.attackMs && releaseMs == other.releaseMs;
        }
    };

    void prepare(const juce::dsp::ProcessSpec &spec);
    void reset();

    // Both stages are set together, so the result never depends on earlier
    // values. If the thresholds are too close, the boost one gives way.
    // boostRangeDb is the most the boost can add.
    void setParameters(const Params &newCompress, const Params &newBoost, float boostRangeDb);

    void process(juce::dsp::AudioBlock<float> &block);

    // The most gain reduction and boost applied during the last process() call.
    float getBlockCompressionDb() const { return blockCompressionDb; }
    float getBlockBoostDb() const { return blockBoostDb; }

    // The thresholds in use, after the constraints above. Safe from any thread.
    float getCompressThresholdDb() const { return compressThresholdDb.load(); }
    float getBoostThresholdDb() const { return boostThresholdDb.load(); }

private:
    struct Ballistics
    {
        float attackCoeff = 0.0f;
        float releaseCoeff = 0.0f;
    };

    float timeToCoeff(float ms) const;
    void updateCoefficients();

    float getCompressionDb(float peakDb) const;
    float getBoostDb(float rmsDb) const;

    static constexpr float floorDb = -60.0f;
    static constexpr float ceilingDb = 0.0f;
    static constexpr float thresholdPaddingDb = 6.0f;
    static constexpr float kneeDb = 6.0f;

    // The boost fades out between these levels, so silence and noise stay put.
    static constexpr float boostFadeStartDb = -70.0f;
    static constexpr float boostFadeEndDb = -80.0f;
    // Boosted peaks may not go further than this above the boost threshold.
    // Higher than the crest factor of ordinary material: only transients hit it.
    static constexpr float transientHeadroomDb = 12.0f;

    static constexpr float peakWindowMs = 10.0f;
    static constexpr float rmsTimeMs = 10.0f;
    static constexpr float transientTimeMs = 0.5f;
    static constexpr float silenceDb = -120.0f;

    double sampleRate = 44100.0;

    Params compress{-18.0f, 2.0f, 10.0f, 100.0f};
    Params boost{-40.0f, 2.0f, 10.0f, 100.0f};
    float boostRange = 9.0f;
    Ballistics compressBallistics, boostBallistics;
    float rmsCoeff = 0.0f;
    float transientCoeff = 0.0f;

    std::atomic<float> compressThresholdDb{-18.0f};
    std::atomic<float> boostThresholdDb{-40.0f};

    // Peak hold: the maximum of the current window and the previous one.
    int peakWindowSamples = 441;
    int peakWindowPos = 0;
    float currentWindowPeak = 0.0f;
    float previousWindowPeak = 0.0f;

    float meanPower = 0.0f;
    float compressionDb = 0.0f; // gain reduction, positive
    float boostDb = 0.0f;
    float blockCompressionDb = 0.0f;
    float blockBoostDb = 0.0f;
};
