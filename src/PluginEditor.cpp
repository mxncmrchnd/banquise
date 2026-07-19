#include "PluginEditor.h"

BanquiseAudioProcessorEditor::BanquiseAudioProcessorEditor (BanquiseAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),
      lowStrip  (audioProcessor, BanquiseAudioProcessor::Low),
      midStrip  (audioProcessor, BanquiseAudioProcessor::Mid),
      highStrip (audioProcessor, BanquiseAudioProcessor::High)
{
    setLookAndFeel (&lookAndFeel);

    addAndMakeVisible (lowStrip);
    addAndMakeVisible (midStrip);
    addAndMakeVisible (highStrip);

    // TODO: widen once the MASTER strip is added alongside these 3.
    setSize (900, 500);
}

BanquiseAudioProcessorEditor::~BanquiseAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

void BanquiseAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (Theme::background);
}

void BanquiseAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    const int stripWidth = bounds.getWidth() / 3;

    lowStrip.setBounds  (bounds.removeFromLeft (stripWidth).reduced (4));
    midStrip.setBounds  (bounds.removeFromLeft (stripWidth).reduced (4));
    highStrip.setBounds (bounds.reduced (4));
}