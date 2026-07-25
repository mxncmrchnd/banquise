#include "PluginEditor.h"

BanquiseAudioProcessorEditor::BanquiseAudioProcessorEditor(BanquiseAudioProcessor &p) : AudioProcessorEditor(&p), audioProcessor(p),
      lowStrip(audioProcessor, BanquiseAudioProcessor::Low),
      midStrip(audioProcessor, BanquiseAudioProcessor::Mid),
      highStrip(audioProcessor, BanquiseAudioProcessor::High),
      masterStrip(audioProcessor),
      crossoverControls(audioProcessor)
{
    setLookAndFeel(&lookAndFeel);
    setOpaque(true);

    addAndMakeVisible(lowStrip);
    addAndMakeVisible(midStrip);
    addAndMakeVisible(highStrip);
    addAndMakeVisible(masterStrip);
    addAndMakeVisible(crossoverControls);

    const int preferredHeight = juce::jmax(BandStrip::preferredHeight, MasterStrip::preferredHeight);
    setSize(940, preferredHeight + CrossoverControls::preferredHeight + 16);

    startTimer(100);
}

BanquiseAudioProcessorEditor::~BanquiseAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
}

void BanquiseAudioProcessorEditor::visibilityChanged()
{
    if (isVisible())
        startTimer(50);
}

void BanquiseAudioProcessorEditor::timerCallback()
{
    stopTimer();
    forceFullRelayout();
}

void BanquiseAudioProcessorEditor::forceFullRelayout()
{
    resized();

    std::function<void(juce::Component &)> repaintRecursively = [&](juce::Component &c)
    {
        c.repaint();
        for (int i = 0; i < c.getNumChildComponents(); ++i)
            if (auto *child = c.getChildComponent(i))
                repaintRecursively(*child);
    };

    repaintRecursively(*this);
}

void BanquiseAudioProcessorEditor::paint(juce::Graphics &g)
{
    g.fillAll(Theme::background);
}

void BanquiseAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();

    crossoverControls.setBounds(bounds.removeFromBottom(CrossoverControls::preferredHeight));

    const int stripWidth = bounds.getWidth() / 4;

    lowStrip.setBounds(bounds.removeFromLeft(stripWidth).reduced(3));
    midStrip.setBounds(bounds.removeFromLeft(stripWidth).reduced(3));
    highStrip.setBounds(bounds.removeFromLeft(stripWidth).reduced(3));
    masterStrip.setBounds(bounds.reduced(3));
}