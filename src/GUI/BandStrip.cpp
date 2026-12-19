#include "BandStrip.h"
#include "../Parameters.h"

BandStrip::BandStrip(BanquiseAudioProcessor &processorToUse, int bandIndexToUse)
    : processor(processorToUse), bandIndex(bandIndexToUse),
      meter(processor.bands[(size_t)bandIndex]),
      compressSection(processor.apvts, "band_" + ParamIDs::bandName(bandIndex) + "_compress", "Compress"),
      boostSection(processor.apvts, "band_" + ParamIDs::bandName(bandIndex) + "_boost", "Boost"),
      boostRangeKnob(processor.apvts, ParamIDs::bandBoostRangeParam(bandIndex), "Boost Range", true, " dB"),
      gainKnob(processor.apvts, ParamIDs::bandGainParam(bandIndex), "Gain", true, " dB")
{
    bandNameLabel.setText(ParamIDs::bandName(bandIndex).toUpperCase(), juce::dontSendNotification);
    bandNameLabel.setJustificationType(juce::Justification::centred);
    bandNameLabel.getProperties().set(BanquiseLookAndFeel::boldLabelProperty, true);
    addAndMakeVisible(bandNameLabel);

    addAndMakeVisible(meter);
    addAndMakeVisible(compressSection);
    addAndMakeVisible(boostSection);
    addAndMakeVisible(boostRangeKnob);
    addAndMakeVisible(gainKnob);

    soloLight.onClick = [this]
    { soloButtonClicked(); };
    addAndMakeVisible(soloLight);

    auto &compressThreshold = compressSection.getThresholdKnob();
    auto &boostThreshold = boostSection.getThresholdKnob();

    boostThreshold.limitUserValue = [&compressThreshold](double value)
    { return juce::jmin(value, compressThreshold.getSlider().getValue() - thresholdPaddingDb); };

    compressThreshold.limitUserValue = [&boostThreshold](double value)
    { return juce::jmax(value, boostThreshold.getSlider().getValue() + thresholdPaddingDb); };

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

    soloLight.setLit(isThisSoloed);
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
    soloLight.setBounds(soloArea.withSizeKeepingCentre(juce::jmin(soloArea.getWidth(), 70), soloHeight).reduced(0, 2));

    auto meterArea = bounds.removeFromLeft(BandMeter::preferredWidth + 6);
    meter.setBounds(meterArea.reduced(3).withTrimmedLeft(4));

    compressSection.setBounds(bounds.removeFromTop(StageSection::preferredHeight).reduced(2, 0));
    bounds.removeFromTop(sectionGap);
    boostSection.setBounds(bounds.removeFromTop(StageSection::preferredHeight).reduced(2, 0));
    bounds.removeFromTop(sectionGap);

    auto gainRow = bounds.removeFromTop(gainRowHeight);
    boostRangeKnob.setBounds(gainRow.removeFromLeft(gainRow.getWidth() / 2));
    gainKnob.setBounds(gainRow);
}