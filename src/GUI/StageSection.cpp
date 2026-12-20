#include "StageSection.h"

StageSection::StageSection(juce::AudioProcessorValueTreeState &apvts, const juce::String &idPrefix, const juce::String &title)
    : sectionTitle(title),
      threshold(apvts, idPrefix + "_threshold", "Threshold", " dB"),
      ratio(apvts, idPrefix + "_ratio", "Ratio", ":1"),
      attack(apvts, idPrefix + "_attack", "Attack", " ms"),
      release(apvts, idPrefix + "_release", "Release", " ms")
{
    addAndMakeVisible(threshold);
    addAndMakeVisible(ratio);
    addAndMakeVisible(attack);
    addAndMakeVisible(release);
}

void StageSection::paint(juce::Graphics &g)
{
    Style::groupBox(g, getLocalBounds(), sectionTitle);
}

void StageSection::resized()
{
    auto bounds = getLocalBounds().reduced(1, 0);
    bounds.removeFromTop(Style::groupTitleHeight + rowGap);

    auto topRow = bounds.removeFromTop(LabeledKnob::preferredHeight);
    bounds.removeFromTop(rowGap);
    auto bottomRow = bounds.removeFromTop(LabeledKnob::preferredHeight);

    const int knobWidth = topRow.getWidth() / 2;
    threshold.setBounds(topRow.removeFromLeft(knobWidth));
    ratio.setBounds(topRow);

    attack.setBounds(bottomRow.removeFromLeft(knobWidth));
    release.setBounds(bottomRow);
}
