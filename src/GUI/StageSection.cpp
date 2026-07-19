#include "StageSection.h"

StageSection::StageSection(juce::AudioProcessorValueTreeState &apvts, const juce::String &idPrefix,
                           const juce::String &title)
    : sectionTitle(title),
      threshold(apvts, idPrefix + "_threshold", "Threshold"),
      ratio(apvts, idPrefix + "_ratio", "Ratio"),
      attack(apvts, idPrefix + "_attack", "Attack"),
      release(apvts, idPrefix + "_release", "Release")
{
    addAndMakeVisible(threshold);
    addAndMakeVisible(ratio);
    addAndMakeVisible(attack);
    addAndMakeVisible(release);
}

void StageSection::paint(juce::Graphics &g)
{
    auto bounds = getLocalBounds().toFloat();

    g.setColour(Theme::surfaceRaised);
    g.fillRoundedRectangle(bounds, 4.0f);

    g.setColour(Theme::surfaceDarkest);
    g.drawRoundedRectangle(bounds.reduced(0.75f), 4.0f, 1.5f);

    g.setColour(Theme::label);
    g.drawFittedText(sectionTitle, getLocalBounds().removeFromTop(titleHeight).reduced(4, 0), juce::Justification::centredLeft, 1);
}

void StageSection::resized()
{
    auto bounds = getLocalBounds();
    bounds.removeFromTop(titleHeight);

    auto topRow = bounds.removeFromTop(rowHeight);
    auto bottomRow = bounds.removeFromTop(rowHeight);

    // 2x2 grid: Threshold/Ratio top, Attack/Release bottom.
    const int knobWidth = topRow.getWidth() / 2;
    threshold.setBounds(topRow.removeFromLeft(knobWidth));
    ratio.setBounds(topRow);

    attack.setBounds(bottomRow.removeFromLeft(knobWidth));
    release.setBounds(bottomRow);
}