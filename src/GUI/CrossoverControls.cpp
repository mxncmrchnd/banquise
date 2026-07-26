#include "CrossoverControls.h"
#include "../Parameters.h"

CrossoverControls::CrossoverControls(BanquiseAudioProcessor &processorToUse)
    : lowMidKnob(processorToUse.apvts, ParamIDs::crossoverLowMid, "Low/Mid", false, " Hz"),
      midHighKnob(processorToUse.apvts, ParamIDs::crossoverMidHigh, "Mid/High", false, " Hz")
{
    addAndMakeVisible(lowMidKnob);
    addAndMakeVisible(midHighKnob);

    auto &lowMidSlider = lowMidKnob.getSlider();
    auto &midHighSlider = midHighKnob.getSlider();

    midHighSlider.onValueChange = [&lowMidSlider, &midHighSlider]
    {
        const double minAllowed = lowMidSlider.getValue() * minCrossoverRatio;
        if (midHighSlider.getValue() < minAllowed)
            midHighSlider.setValue(minAllowed, juce::sendNotificationSync);
    };

    lowMidSlider.onValueChange = [&lowMidSlider, &midHighSlider]
    {
        const double maxAllowed = midHighSlider.getValue() / minCrossoverRatio;
        if (lowMidSlider.getValue() > maxAllowed)
            lowMidSlider.setValue(maxAllowed, juce::sendNotificationSync);
    };
}

void CrossoverControls::resized()
{
    const int stripWidth = getWidth() / 4;
    const int knobWidth = 90;

    lowMidKnob.setBounds(juce::Rectangle<int>(0, 0, knobWidth, getHeight()).withCentre({stripWidth, getHeight() / 2}));

    midHighKnob.setBounds(juce::Rectangle<int>(0, 0, knobWidth, getHeight()).withCentre({stripWidth * 2, getHeight() / 2}));
}