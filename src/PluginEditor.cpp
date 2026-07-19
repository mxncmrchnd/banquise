#include "PluginEditor.h"

BanquiseAudioProcessorEditor::BanquiseAudioProcessorEditor (BanquiseAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),
      lowStrip  (audioProcessor, BanquiseAudioProcessor::Low),
      midStrip  (audioProcessor, BanquiseAudioProcessor::Mid),
      highStrip (audioProcessor, BanquiseAudioProcessor::High)
{
    setLookAndFeel (&lookAndFeel);
    setOpaque (true);

    // NOTE: deliberately NOT using setBufferedToImage(true) here — it
    // conflicts with BandMeter/BandStrip's own active Timer-driven repaints
    // (45Hz / 30Hz), producing ghosted/shifted partial-buffer artifacts.
    // The real bug is that resized() doesn't reliably re-run with correct
    // bounds when the host re-shows this window; fixed directly below via
    // visibilityChanged() + a short debounce timer rather than masking it
    // with buffering.

    addAndMakeVisible (lowStrip);
    addAndMakeVisible (midStrip);
    addAndMakeVisible (highStrip);

    // TODO: widen once the MASTER strip is added alongside these 3.
    setSize (900, 500);

    // Covers the initial/cold-open case, same debounce as visibilityChanged.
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
        // Debounced rather than immediate: many hosts fire the visibility
        // event slightly before the window has actually settled into its
        // real, final size — re-laying-out immediately can still pick up
        // stale bounds. A short delay lets the host finish first.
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
    // resized() re-sets every child's bounds from scratch — this is what
    // actually fixes wrong/stale positions and sizes, not just stale pixels.
    resized();

    // Explicit recursive repaint as a belt-and-braces measure: setBounds()
    // only triggers an automatic repaint when a component's bounds actually
    // change, so a child that happens to end up with identical bounds to
    // before wouldn't otherwise get its stale pixels cleared.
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

    lowStrip.setBounds  (bounds.removeFromLeft (stripWidth).reduced (4));
    midStrip.setBounds  (bounds.removeFromLeft (stripWidth).reduced (4));
    highStrip.setBounds (bounds.reduced (4));
}