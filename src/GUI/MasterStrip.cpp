#include "MasterStrip.h"
#include "../Parameters.h"

MasterStrip::MasterStrip(BanquiseAudioProcessor &processorToUse)
    : processor(processorToUse),
      meter(processor.masterComp),
      compressSection(processor.apvts, "master_compress", "Compress"),
      boostSection(processor.apvts, "master_boost", "Boost"),
      boostRangeKnob(processor.apvts, ParamIDs::masterBoostRange, "Boost Range", " dB"),
      gainKnob(processor.apvts, ParamIDs::masterGain, "Gain", " dB"),
      prePostToggle(processor.apvts, ParamIDs::masterPrePost, {"PRE", "POST"})
{
    addAndMakeVisible(meter);
    addAndMakeVisible(compressSection);
    addAndMakeVisible(boostSection);
    addAndMakeVisible(boostRangeKnob);
    addAndMakeVisible(gainKnob);

    addAndMakeVisible(prePostToggle);

    auto &compressThreshold = compressSection.getThresholdKnob();
    auto &boostThreshold = boostSection.getThresholdKnob();

    boostThreshold.limitUserValue = [&compressThreshold](double value)
    { return juce::jmin(value, compressThreshold.getSlider().getValue() - thresholdPaddingDb); };

    compressThreshold.limitUserValue = [&boostThreshold](double value)
    { return juce::jmax(value, boostThreshold.getSlider().getValue() + thresholdPaddingDb); };
}

void MasterStrip::paint(juce::Graphics &g)
{
    Style::panel(g, getLocalBounds(), "Master");
}

void MasterStrip::resized()
{
    auto bounds = getLocalBounds().reduced(Style::panelPadding, 0);

    auto titleRow = bounds.removeFromTop(Style::panelTitleHeight);
    prePostToggle.setBounds(titleRow.removeFromRight(92).withSizeKeepingCentre(92, 22));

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
