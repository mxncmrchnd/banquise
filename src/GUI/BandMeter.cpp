#include "BandMeter.h"
#include "BanquiseLookAndFeel.h"

BandMeter::BandMeter(MeterSource &sourceToDisplay)
    : source(sourceToDisplay), gradationValues(buildGradationValues())
{
    // Drop whatever was held while no editor was open
    source.inputLevel.read();
    source.outputLevel.read();
    source.compressionDb.read();
    source.boostDb.read();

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
    const float in = source.inputLevel.read();
    const float out = source.outputLevel.read();
    const float compressionDb = source.compressionDb.read();
    const float boostDb = source.boostDb.read();

    input.update(in >= 0.0f, juce::Decibels::gainToDecibels(in, minDb));
    output.update(out >= 0.0f, juce::Decibels::gainToDecibels(out, minDb));
    compression.update(compressionDb >= 0.0f, compressionDb);
    boost.update(boostDb >= 0.0f, boostDb);

    repaint();
}

void BandMeter::Display::update(bool hasNewData, float newDb)
{
    if (hasNewData)
    {
        targetDb = newDb;
        ticksWithoutData = 0;
    }
    else if (++ticksWithoutData > maxTicksWithoutData)
    {
        targetDb = restDb;
    }

    valueDb = targetDb > valueDb ? targetDb
                                 : releaseCoeff * valueDb + (1.0f - releaseCoeff) * targetDb;
}

void BandMeter::paintGainChange(juce::Graphics &g, juce::Rectangle<float> bar, juce::Rectangle<float> readout)
{
    const float gainDb = boost.valueDb - compression.valueDb;
    const float centreY = bar.getCentreY();
    const float y = centreY - juce::jlimit(-1.0f, 1.0f, gainDb / gainChangeRangeDb) * bar.getHeight() * 0.5f;

    g.setColour(Theme::surfaceDarkest);
    g.fillRoundedRectangle(bar, 3.0f);

    g.setColour(Theme::highlight);
    g.fillRect(bar.withTop(juce::jmin(y, centreY)).withBottom(juce::jmax(y, centreY)));

    g.setColour(Theme::label);
    g.fillRect(bar.withTop(centreY - 0.5f).withHeight(1.0f));

    g.setColour(Theme::screenBackground);
    g.drawRoundedRectangle(bar.reduced(0.5f), 3.0f, 1.0f);

    const bool isZero = std::abs(gainDb) < 0.05f;
    if (auto *laf = dynamic_cast<BanquiseLookAndFeel *>(&getLookAndFeel()))
        g.setFont(laf->getMonoFont(10.0f));
    g.setColour(isZero ? Theme::label : Theme::highlight);
    g.drawText(isZero ? juce::String("0.0") : (gainDb > 0.0f ? "+" : "") + juce::String(gainDb, 1),
               readout, juce::Justification::centredRight, false);
}

void BandMeter::paint(juce::Graphics &g)
{
    auto bounds = getLocalBounds().toFloat();
    const auto readout = bounds.removeFromBottom(readoutHeight);
    paintGainChange(g, bounds.removeFromRight(gainChangeBarWidth), readout);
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

    drawPeakLine(input.valueDb, Theme::fill, 2.0f);
    drawPeakLine(output.valueDb, Theme::highlight, 2.0f);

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