#include "StageSection.h"

StageSection::StageSection (juce::AudioProcessorValueTreeState& apvts, const juce::String& idPrefix,
                             const juce::String& title)
    : sectionTitle (title),
      threshold (apvts, idPrefix + "_threshold", "Threshold"),
      ratio     (apvts, idPrefix + "_ratio",     "Ratio"),
      gain      (apvts, idPrefix + "_gain",      "Gain"),
      attack    (apvts, idPrefix + "_attack",    "Attack"),
      release   (apvts, idPrefix + "_release",   "Release")
{
    addAndMakeVisible (threshold);
    addAndMakeVisible (ratio);
    addAndMakeVisible (gain);
    addAndMakeVisible (attack);
    addAndMakeVisible (release);
}

void StageSection::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    g.setColour (Theme::surfaceRaised);
    g.fillRoundedRectangle (bounds, 4.0f);

    g.setColour (Theme::surfaceDarkest);
    g.drawRoundedRectangle (bounds, 4.0f, 1.5f);

    g.setColour (Theme::label);
    g.drawFittedText (sectionTitle, getLocalBounds().removeFromTop (20).reduced (4, 0),
                       juce::Justification::centredLeft, 1);
}

void StageSection::resized()
{
    auto bounds = getLocalBounds();
    bounds.removeFromTop (20); // space for the title drawn in paint()

    auto topRow    = bounds.removeFromTop (bounds.getHeight() / 2);
    auto bottomRow = bounds;

    const int topKnobWidth = topRow.getWidth() / 3;
    threshold.setBounds (topRow.removeFromLeft (topKnobWidth));
    ratio.setBounds     (topRow.removeFromLeft (topKnobWidth));
    gain.setBounds      (topRow);

    const int bottomKnobWidth = bottomRow.getWidth() / 2;
    attack.setBounds  (bottomRow.removeFromLeft (bottomKnobWidth));
    release.setBounds (bottomRow);
}