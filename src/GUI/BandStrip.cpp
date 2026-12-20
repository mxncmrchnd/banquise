#include "BandStrip.h"
#include "../Parameters.h"

BandStrip::BandStrip(BanquiseAudioProcessor &processorToUse, int bandIndexToUse)
    : processor(processorToUse), bandIndex(bandIndexToUse),
      meter(processor.bands[(size_t)bandIndex]),
      compressSection(processor.apvts, "band_" + ParamIDs::bandName(bandIndex) + "_compress", "Compress"),
      boostSection(processor.apvts, "band_" + ParamIDs::bandName(bandIndex) + "_boost", "Boost"),
      boostRangeKnob(processor.apvts, ParamIDs::bandBoostRangeParam(bandIndex), "Boost Range", " dB"),
      gainKnob(processor.apvts, ParamIDs::bandGainParam(bandIndex), "Gain", " dB"),
      soloToggle(processor.apvts, ParamIDs::solo, "SOLO", bandIndex + 1) // choice 0 is "None"
{
    addAndMakeVisible(meter);
    addAndMakeVisible(compressSection);
    addAndMakeVisible(boostSection);
    addAndMakeVisible(boostRangeKnob);
    addAndMakeVisible(gainKnob);

    addAndMakeVisible(soloToggle);

    auto &compressThreshold = compressSection.getThresholdKnob();
    auto &boostThreshold = boostSection.getThresholdKnob();

    boostThreshold.limitUserValue = [&compressThreshold](double value)
    { return juce::jmin(value, compressThreshold.getSlider().getValue() - thresholdPaddingDb); };

    compressThreshold.limitUserValue = [&boostThreshold](double value)
    { return juce::jmax(value, boostThreshold.getSlider().getValue() + thresholdPaddingDb); };
}

void BandStrip::paint(juce::Graphics &g)
{
    Style::panel(g, getLocalBounds(), ParamIDs::bandName(bandIndex));
}

void BandStrip::resized()
{
    auto bounds = getLocalBounds().reduced(Style::panelPadding, 0);

    auto titleRow = bounds.removeFromTop(Style::panelTitleHeight);
    soloToggle.setBounds(titleRow.removeFromRight(56).withSizeKeepingCentre(56, 22));

    meter.setBounds(bounds.removeFromLeft(BandMeter::preferredWidth).withTrimmedBottom(Style::panelPadding));
    bounds.removeFromLeft(Style::panelPadding);

    compressSection.setBounds(bounds.removeFromTop(StageSection::preferredHeight));
    bounds.removeFromTop(sectionGap);
    boostSection.setBounds(bounds.removeFromTop(StageSection::preferredHeight));
    bounds.removeFromTop(sectionGap);

    auto gainRow = bounds.removeFromTop(LabeledKnob::preferredHeight);
    boostRangeKnob.setBounds(gainRow.removeFromLeft(gainRow.getWidth() / 2));
    gainKnob.setBounds(gainRow);
}
