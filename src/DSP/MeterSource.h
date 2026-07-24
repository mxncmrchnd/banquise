#pragma once

class MeterSource
{
public:
    virtual ~MeterSource() = default;

    virtual float getPreLevel() const = 0;
    virtual float getPostLevel() const = 0;
    virtual float getCompressThresholdDb() const = 0;
    virtual float getBoostThresholdDb() const = 0;
};