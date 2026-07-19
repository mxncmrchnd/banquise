#include "BandMeter.h"

BandMeter::BandMeter (BandCompressor& bandToDisplay)
    : band (bandToDisplay)
{
    startTimerHz (45);
}

BandMeter::~BandMeter()
{
    stopTimer();
}

void BandMeter::timerCallback()
{
    updateDisplayValue (preDisplayDb, band.getPreLevel());
    updateDisplayValue (postDisplayDb, band.getPostLevel());
    repaint();
}

void BandMeter::updateDisplayValue (float& displayDb, float rawLinearLevel)
{
    const float targetDb = juce::Decibels::gainToDecibels (rawLinearLevel, minDb);
    const float coeff = (targetDb > displayDb) ? attackCoeff : releaseCoeff;
    displayDb = coeff * displayDb + (1.0f - coeff) * targetDb;
}

void BandMeter::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();

    // Base track
    g.setColour (Theme::surfaceDarkest);
    g.fillRoundedRectangle (bounds, 3.0f);

    const float compressThresholdDb = juce::jlimit (minDb, maxDb, band.getCompressThresholdDb());
    const float boostThresholdDb    = juce::jlimit (minDb, maxDb, band.getBoostThresholdDb());

    auto dbToY = [&] (float db)
    {
        const float t = (db - minDb) / (maxDb - minDb);
        return bounds.getBottom() - t * bounds.getHeight();
    };

    const float compressY = dbToY (compressThresholdDb);
    const float boostY    = dbToY (boostThresholdDb);

    g.setColour (Theme::highlight.withAlpha (0.15f));
    g.fillRect (bounds.withBottom (compressY));

    g.setColour (Theme::highlight.withAlpha (0.08f));
    g.fillRect (bounds.withTop (boostY));

    // Peak indicators
    auto drawPeakLine = [&] (float levelDb, juce::Colour colour, float lineThickness)
    {
        const float y = dbToY (juce::jlimit (minDb, maxDb, levelDb));
        g.setColour (colour);
        g.fillRect (bounds.getX(), y - lineThickness * 0.5f, bounds.getWidth(), lineThickness);
    };

    drawPeakLine (preDisplayDb, Theme::fill, 2.0f);
    drawPeakLine (postDisplayDb, Theme::highlight, 2.0f);
}