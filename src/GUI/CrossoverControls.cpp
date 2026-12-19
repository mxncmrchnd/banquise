#include "CrossoverControls.h"
#include "../Parameters.h"

CrossoverControls::CrossoverControls(BanquiseAudioProcessor &processorToUse)
    : lowMidKnob(processorToUse.apvts, ParamIDs::crossoverLowMid, "Low/Mid", true, " Hz"),
      midHighKnob(processorToUse.apvts, ParamIDs::crossoverMidHigh, "Mid/High", true, " Hz"),
      mixKnob(processorToUse.apvts, ParamIDs::mix, "Mix", true, " %")
{
    addAndMakeVisible(lowMidKnob);
    addAndMakeVisible(midHighKnob);

    addAndMakeVisible(mixKnob);

    midHighKnob.limitUserValue = [this](double value)
    { return juce::jmax(value, lowMidKnob.getSlider().getValue() * minCrossoverRatio); };

    lowMidKnob.limitUserValue = [this](double value)
    { return juce::jmin(value, midHighKnob.getSlider().getValue() / minCrossoverRatio); };
}

void CrossoverControls::resized()
{
    const int stripWidth = getWidth() / 4;
    const int knobWidth = 90;

    lowMidKnob.setBounds(juce::Rectangle<int>(0, 0, knobWidth, getHeight()).withCentre({stripWidth, getHeight() / 2}));

    midHighKnob.setBounds(juce::Rectangle<int>(0, 0, knobWidth, getHeight()).withCentre({stripWidth * 2, getHeight() / 2}));

    // Between the crossovers and the logo
    mixKnob.setBounds(juce::Rectangle<int>(0, 0, knobWidth, getHeight()).withCentre({stripWidth * 2 + 150, getHeight() / 2}));
}