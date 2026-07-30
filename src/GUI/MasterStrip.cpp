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

    prePostButton.setButtonText("Post");
    prePostButton.setClickingTogglesState(true);
    addAndMakeVisible(prePostButton);

    prePostAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        processor.apvts, ParamIDs::masterPrePost, prePostButton);

    prePostButton.onClick = [this]
    {
        prePostButton.setButtonText(prePostButton.getToggleState() ? "Post" : "Pre");
    };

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
    prePostButton.setBounds(toggleArea.reduced(40, 2));

    auto meterArea = bounds.removeFromLeft(BandMeter::preferredWidth + 6);
    meter.setBounds(meterArea.reduced(3).withTrimmedLeft(4));

    compressSection.setBounds(bounds.removeFromTop(StageSection::preferredHeight).reduced(2, 0));
    bounds.removeFromTop(sectionGap);
    boostSection.setBounds(bounds.removeFromTop(StageSection::preferredHeight).reduced(2, 0));
    bounds.removeFromTop(sectionGap);

    auto gainRow = bounds.removeFromTop(gainRowHeight);
    gainKnob.setBounds(gainRow.withSizeKeepingCentre(juce::jmin(gainRow.getWidth(), 80), gainRowHeight));
}