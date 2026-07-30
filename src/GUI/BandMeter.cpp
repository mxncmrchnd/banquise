#include "BandMeter.h"
#include "BanquiseLookAndFeel.h"

BandMeter::BandMeter(MeterSource &sourceToDisplay)
    : source(sourceToDisplay), gradationValues(buildGradationValues())
{
    startTimerHz(45);
}

std::vector<float> BandMeter::buildGradationValues()
{
    std::vector<float> values;
    float db = maxDb;

    while (db > minDb)
    {
        values.push_back(db);
        const float step = (db > -12.0f) ? 3.0f : (db > -24.0f ? 6.0f : 12.0f);
        db -= step;
    }

    values.push_back(minDb);
    return values;
}

BandMeter::~BandMeter()
{
    stopTimer();
}

void BandMeter::timerCallback()
{
    updateDisplayValue(preDisplayDb, source.getPreLevel());
    updateDisplayValue(postDisplayDb, source.getPostLevel());
    repaint();
}

void BandMeter::updateDisplayValue(float &displayDb, float rawLinearLevel)
{
    const float targetDb = juce::Decibels::gainToDecibels(rawLinearLevel, minDb);
    const float coeff = (targetDb > displayDb) ? attackCoeff : releaseCoeff;
    displayDb = coeff * displayDb + (1.0f - coeff) * targetDb;
}

void BandMeter::paint(juce::Graphics &g)
{
    auto bounds = getLocalBounds().toFloat();
    const auto barBounds = bounds.removeFromLeft(barWidth);

    // Base track.
    g.setColour(Theme::surfaceDarkest);
    g.fillRoundedRectangle(barBounds, 3.0f);

    const float compressThresholdDb = juce::jlimit(minDb, maxDb, source.getCompressThresholdDb());
    const float boostThresholdDb = juce::jlimit(minDb, maxDb, source.getBoostThresholdDb());

    auto dbToY = [&](float db)
    {
        const float t = (db - minDb) / (maxDb - minDb);
        return barBounds.getBottom() - t * barBounds.getHeight();
    };

    const float compressY = dbToY(compressThresholdDb);
    const float boostY = dbToY(boostThresholdDb);

    g.setColour(Theme::highlight.withAlpha(0.15f));
    g.fillRect(barBounds.withBottom(compressY));

    g.setColour(Theme::highlight.withAlpha(0.08f));
    g.fillRect(barBounds.withTop(boostY));

    auto drawPeakLine = [&](float levelDb, juce::Colour colour, float lineThickness)
    {
        const float y = dbToY(juce::jlimit(minDb, maxDb, levelDb));
        g.setColour(colour);
        g.fillRect(barBounds.getX(), y - lineThickness * 0.5f, barBounds.getWidth(), lineThickness);
    };

    drawPeakLine(preDisplayDb, Theme::fill, 2.0f);
    drawPeakLine(postDisplayDb, Theme::highlight, 2.0f);

    // contours
    g.setColour(Theme::screenBackground);
    g.drawRoundedRectangle(barBounds.reduced(0.5f), 3.0f, 1.0f);

    // dB scale: ticks + labels to the right of the bar.
    bounds.removeFromLeft(scaleGap);
    const auto tickArea = bounds.removeFromLeft(tickLength);
    bounds.removeFromLeft(labelGap);

    if (auto *laf = dynamic_cast<BanquiseLookAndFeel *>(&getLookAndFeel()))
        g.setFont(laf->getMonoFont(9.0f));

    const float halfTextHeight = 5.0f;

    for (float db : gradationValues)
    {
        const float y = dbToY(db);

        g.setColour(Theme::label.withAlpha(0.5f));
        g.drawLine(tickArea.getX(), y, tickArea.getRight(), y, 1.0f);

        // Keep the top/bottom labels from being clipped against the component edge.
        const float textY = juce::jlimit(bounds.getY() + halfTextHeight, bounds.getBottom() - halfTextHeight, y);

        g.setColour(Theme::label);
        g.drawFittedText(juce::String((int)db),
                          juce::Rectangle<int>((int)bounds.getX(), (int)(textY - halfTextHeight), (int)bounds.getWidth(), (int)(halfTextHeight * 2.0f)),
                          juce::Justification::centredLeft, 1);
    }
}