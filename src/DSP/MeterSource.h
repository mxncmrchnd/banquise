#pragma once

#include <atomic>

/**
    Carries the maximum of a value from the audio thread to one meter. Holding
    it until it is read means no short peak is lost between two repaints.
*/
class PeakReadout
{
public:
    static constexpr float noNewData = -1.0f;

    // Audio thread. The value must be >= 0.
    void push(float newValue)
    {
        float current = value.load();
        while (newValue > current && !value.compare_exchange_weak(current, newValue))
        {
        }
    }

    // Maximum since the last read, or noNewData if nothing was pushed.
    float read() { return value.exchange(noNewData); }

private:
    std::atomic<float> value{noNewData};
};

// Each readout is emptied when read, so a source feeds a single meter.
struct MeterSource
{
    virtual ~MeterSource() = default;

    virtual float getCompressThresholdDb() const = 0;
    virtual float getBoostThresholdDb() const = 0;

    PeakReadout inputLevel;    // linear, before the dynamics
    PeakReadout outputLevel;   // linear, after the dynamics and the gain
    PeakReadout compressionDb; // gain reduction
    PeakReadout boostDb;
};
