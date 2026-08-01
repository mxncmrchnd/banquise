#include "MasterStrip.h"
#include "../Parameters.h"

MasterStrip::MasterStrip(BanquiseAudioProcessor &processorToUse)
    : processor(processorToUse),
      meter(processor.masterComp),
      compressSection(processor.apvts, "master_compress", "Compress"),
      boostSection(processor.apvts, "master_boost", "Boost"),
      gainKnob(processor.apvts, ParamIDs::masterGain, "Gain", true, " dB")
{
    nameLabel.setText("MASTER", juce::dontSendNotification);
    nameLabel.setJustificationType(juce::Justification::centred);
    nameLabel.getProperties().set(BanquiseLookAndFeel::boldLabelProperty, true);
    addAndMakeVisible(nameLabel);

    addAndMakeVisible(meter);
    addAndMakeVisible(compressSection);
    addAndMakeVisible(boostSection);
    addAndMakeVisible(gainKnob);

    preLight.onClick = [this] { setPrePost (false); };
    postLight.onClick = [this] { setPrePost (true); };
    addAndMakeVisible(preLight);
    addAndMakeVisible(postLight);

    auto &compressThresholdSlider = compressSection.getThresholdSlider();
    auto &boostThresholdSlider = boostSection.getThresholdSlider();

    boostThresholdSlider.onValueChange = [&compressThresholdSlider, &boostThresholdSlider]
    {
        const double maxAllowed = compressThresholdSlider.getValue() - thresholdPaddingDb;
        if (boostThresholdSlider.getValue() > maxAllowed)
            boostThresholdSlider.setValue(maxAllowed, juce::sendNotificationSync);
    };

    compressThresholdSlider.onValueChange = [&compressThresholdSlider, &boostThresholdSlider]
    {
        const double minAllowed = boostThresholdSlider.getValue() + thresholdPaddingDb;
        if (compressThresholdSlider.getValue() < minAllowed)
            compressThresholdSlider.setValue(minAllowed, juce::sendNotificationSync);
    };

    startTimerHz(30);
}

MasterStrip::~MasterStrip()
{
    stopTimer();
}

void MasterStrip::setPrePost (bool wantsPost)
{
    auto *param = processor.apvts.getParameter (ParamIDs::masterPrePost);
    if (param == nullptr)
        return;

    // Choice param: index 0 = "Pre", 1 = "Post".
    param->setValueNotifyingHost (param->convertTo0to1 (wantsPost ? 1.0f : 0.0f));
}

void MasterStrip::timerCallback()
{
    auto *param = processor.apvts.getParameter (ParamIDs::masterPrePost);
    if (param == nullptr)
        return;

    const int currentIndex = (int) std::round (param->convertFrom0to1 (param->getValue()));

    preLight.setLit (currentIndex == 0);
    postLight.setLit (currentIndex == 1);
}

void MasterStrip::paint(juce::Graphics &g)
{
    g.setColour(Theme::label);
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.0f), 4.0f, 1.5f);
}

void MasterStrip::resized()
{
    auto bounds = getLocalBounds();

    nameLabel.setBounds(bounds.removeFromTop(nameLabelHeight));

    auto toggleArea = bounds.removeFromBottom(toggleHeight);
    auto preArea  = toggleArea.removeFromLeft (toggleArea.getWidth() / 2);
    auto postArea = toggleArea;

    preLight.setBounds  (preArea.withSizeKeepingCentre  (juce::jmin (preArea.getWidth(), 60), toggleHeight).reduced (0, 2));
    postLight.setBounds (postArea.withSizeKeepingCentre (juce::jmin (postArea.getWidth(), 60), toggleHeight).reduced (0, 2));

    auto meterArea = bounds.removeFromLeft(BandMeter::preferredWidth + 6);
    meter.setBounds(meterArea.reduced(3).withTrimmedLeft(4));

    compressSection.setBounds(bounds.removeFromTop(StageSection::preferredHeight).reduced(2, 0));
    bounds.removeFromTop(sectionGap);
    boostSection.setBounds(bounds.removeFromTop(StageSection::preferredHeight).reduced(2, 0));
    bounds.removeFromTop(sectionGap);

    auto gainRow = bounds.removeFromTop(gainRowHeight);
    gainKnob.setBounds(gainRow.withSizeKeepingCentre(juce::jmin(gainRow.getWidth(), 80), gainRowHeight));
}