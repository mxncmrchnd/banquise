#include "PluginEditor.h"

BanquiseAudioProcessorEditor::BanquiseAudioProcessorEditor (BanquiseAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),
      lowStrip  (audioProcessor, BanquiseAudioProcessor::Low),
      midStrip  (audioProcessor, BanquiseAudioProcessor::Mid),
      highStrip (audioProcessor, BanquiseAudioProcessor::High)
{
    setLookAndFeel (&lookAndFeel);
    setOpaque (true);

    addAndMakeVisible (lowStrip);
    addAndMakeVisible (midStrip);
    addAndMakeVisible (highStrip);

    setSize (700, BandStrip::preferredHeight + 16);

    startTimer (100);
}

BanquiseAudioProcessorEditor::~BanquiseAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void BanquiseAudioProcessorEditor::visibilityChanged()
{
    if (isVisible())
    {
        startTimer (50);
    }
}

void BanquiseAudioProcessorEditor::timerCallback()
{
    stopTimer();
    forceFullRelayout();
}

void BanquiseAudioProcessorEditor::forceFullRelayout()
{
    resized();

    std::function<void (juce::Component&)> repaintRecursively = [&] (juce::Component& c)
    {
        c.repaint();
        for (int i = 0; i < c.getNumChildComponents(); ++i)
            if (auto* child = c.getChildComponent (i))
                repaintRecursively (*child);
    };

    repaintRecursively (*this);
}

void BanquiseAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (Theme::background);
}

void BanquiseAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    const int stripWidth = bounds.getWidth() / 3;

    lowStrip.setBounds  (bounds.removeFromLeft (stripWidth).reduced (3));
    midStrip.setBounds  (bounds.removeFromLeft (stripWidth).reduced (3));
    highStrip.setBounds (bounds.reduced (3));
}