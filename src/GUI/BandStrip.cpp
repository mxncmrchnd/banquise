#include "BandStrip.h"
#include "../Parameters.h"

BandStrip::BandStrip(BanquiseAudioProcessor &processorToUse, int bandIndexToUse)
    : processor(processorToUse), bandIndex(bandIndexToUse),
      meter(processor.bands[(size_t)bandIndex]),
      compressSection(processor.apvts, "band_" + ParamIDs::bandName(bandIndex) + "_compress", "Compress"),
      boostSection(processor.apvts, "band_" + ParamIDs::bandName(bandIndex) + "_boost", "Boost"),
      gainKnob(processor.apvts, ParamIDs::bandGainParam(bandIndex), "Gain", true, " dB")
{
    bandNameLabel.setText(ParamIDs::bandName(bandIndex).toUpperCase(), juce::dontSendNotification);
    bandNameLabel.setJustificationType(juce::Justification::centred);
    bandNameLabel.getProperties().set(BanquiseLookAndFeel::boldLabelProperty, true);
    addAndMakeVisible(bandNameLabel);

    addAndMakeVisible(meter);
    addAndMakeVisible(compressSection);
    addAndMakeVisible(boostSection);
    addAndMakeVisible(gainKnob);

    soloButton.setButtonText("Solo");
    soloButton.setClickingTogglesState(false);
    soloButton.onClick = [this]
    { soloButtonClicked(); };
    addAndMakeVisible(soloButton);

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

BandStrip::~BandStrip()
{
    stopTimer();
}

void BandStrip::soloButtonClicked()
{
    auto *param = processor.apvts.getParameter(ParamIDs::solo);
    if (param == nullptr)
        return;

    const int currentIndex = (int)std::round(param->convertFrom0to1(param->getValue()));
    const int thisIndex = bandIndex + 1; // 0=None, 1=Low, 2=Mid, 3=High

    const int newIndex = (currentIndex == thisIndex) ? 0 : thisIndex;

    param->setValueNotifyingHost(param->convertTo0to1((float)newIndex));
}

void BandStrip::timerCallback()
{
    auto *param = processor.apvts.getParameter(ParamIDs::solo);
    if (param == nullptr)
        return;

    const int currentIndex = (int)std::round(param->convertFrom0to1(param->getValue()));
    const bool isThisSoloed = (currentIndex == bandIndex + 1);

    soloButton.setColour(juce::TextButton::buttonColourId, isThisSoloed ? Theme::highlight : Theme::surfaceRaised);
    soloButton.setColour(juce::TextButton::textColourOffId, isThisSoloed ? Theme::surfaceDarkest : Theme::label);
}

void BandStrip::paint(juce::Graphics &g)
{
    g.setColour(Theme::label);
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.0f), 4.0f, 1.5f);
}

void BandStrip::resized()
{
    auto bounds = getLocalBounds();

    bandNameLabel.setBounds(bounds.removeFromTop(nameLabelHeight));

    auto soloArea = bounds.removeFromBottom(soloHeight);
    soloButton.setBounds(soloArea.reduced(40, 2));

    auto meterArea = bounds.removeFromLeft(BandMeter::preferredWidth + 6);
    meter.setBounds(meterArea.reduced(3).withTrimmedLeft(4));

    compressSection.setBounds(bounds.removeFromTop(StageSection::preferredHeight).reduced(2, 0));
    bounds.removeFromTop(sectionGap);
    boostSection.setBounds(bounds.removeFromTop(StageSection::preferredHeight).reduced(2, 0));
    bounds.removeFromTop(sectionGap);

    auto gainRow = bounds.removeFromTop(gainRowHeight);
    gainKnob.setBounds(gainRow.withSizeKeepingCentre(juce::jmin(gainRow.getWidth(), 80), gainRowHeight));
}