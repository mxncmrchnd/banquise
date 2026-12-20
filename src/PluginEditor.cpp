#include "PluginEditor.h"

BanquiseAudioProcessorEditor::BanquiseAudioProcessorEditor(BanquiseAudioProcessor &p) : AudioProcessorEditor(&p), audioProcessor(p),
                                                                                        lowStrip(audioProcessor, BanquiseAudioProcessor::Low),
                                                                                        midStrip(audioProcessor, BanquiseAudioProcessor::Mid),
                                                                                        highStrip(audioProcessor, BanquiseAudioProcessor::High),
                                                                                        masterStrip(audioProcessor),
                                                                                        header(audioProcessor)
{
    setOpaque(true);

    addAndMakeVisible(lowStrip);
    addAndMakeVisible(midStrip);
    addAndMakeVisible(highStrip);
    addAndMakeVisible(masterStrip);
    addAndMakeVisible(header);

    // After adding the children: they rebuild their text boxes with it
    setLookAndFeel(&lookAndFeel);

    setSize(stripWidth * 4 + margin * 5, Header::preferredHeight + BandStrip::preferredHeight + margin * 2);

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
    g.fillAll(Theme::bg);
}

void BanquiseAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    header.setBounds(bounds.removeFromTop(Header::preferredHeight));

    bounds.reduce(margin, margin);
    for (juce::Component *strip : {(juce::Component *)&lowStrip, (juce::Component *)&midStrip, (juce::Component *)&highStrip, (juce::Component *)&masterStrip})
    {
        strip->setBounds(bounds.removeFromLeft(stripWidth));
        bounds.removeFromLeft(margin);
    }
}
