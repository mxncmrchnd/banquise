#include "PluginEditor.h"
#include "BinaryData.h"

BanquiseAudioProcessorEditor::BanquiseAudioProcessorEditor(BanquiseAudioProcessor &p) : AudioProcessorEditor(&p), audioProcessor(p),
                                                                                        lowStrip(audioProcessor, BanquiseAudioProcessor::Low),
                                                                                        midStrip(audioProcessor, BanquiseAudioProcessor::Mid),
                                                                                        highStrip(audioProcessor, BanquiseAudioProcessor::High),
                                                                                        masterStrip(audioProcessor),
                                                                                        crossoverControls(audioProcessor),
                                                                                        githubLink(lookAndFeel)
{
    logoImage = juce::ImageCache::getFromMemory(BinaryData::logo_png, BinaryData::logo_pngSize);

    setLookAndFeel(&lookAndFeel);
    setOpaque(true);

    addAndMakeVisible(lowStrip);
    addAndMakeVisible(midStrip);
    addAndMakeVisible(highStrip);
    addAndMakeVisible(masterStrip);
    addAndMakeVisible(crossoverControls);

    githubLink.setButtonText("github.com/mxncmrchnd/banquise");
    githubLink.setURL(juce::URL("https://github.com/mxncmrchnd/banquise"));
    githubLink.setJustificationType(juce::Justification::centredLeft);
    githubLink.setColour(juce::HyperlinkButton::textColourId, Theme::label.withAlpha(0.7f));
    addAndMakeVisible(githubLink);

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

juce::Rectangle<int> BanquiseAudioProcessorEditor::getBottomLeftTextArea() const
{
    const int margin = 12;
    const int rowTop = getHeight() - CrossoverControls::preferredHeight;
    const int rowHeight = CrossoverControls::preferredHeight;
    const int lineHeight = 16;
    const int numLines = 4; // name, version, copyright, github link
    const int textBlockHeight = lineHeight * numLines;
    const int textTop = rowTop + (rowHeight - textBlockHeight) / 2;
    const int textWidth = 220;

    return { margin, textTop, textWidth, textBlockHeight };
}

void BanquiseAudioProcessorEditor::paint(juce::Graphics &g)
{
    g.fillAll(Theme::background);

    // painting the logo
    if (logoImage.isValid())
    {
        const int margin = 12;
        const int rowTop = getHeight() - CrossoverControls::preferredHeight;
        const int rowHeight = CrossoverControls::preferredHeight;

        const float logoHeight = 64.0f; // leaves room for the mix knob
        const float logoWidth = logoHeight * (float)logoImage.getWidth() / (float)logoImage.getHeight();

        juce::Rectangle<float> logoBounds(getWidth() - margin - logoWidth, (float)rowTop + ((float)rowHeight - logoHeight) * 0.5f, logoWidth, logoHeight);

        g.drawImage(logoImage, logoBounds, juce::RectanglePlacement::centred);
    }

    // bottom-left text
    if (auto *laf = dynamic_cast<BanquiseLookAndFeel *>(&getLookAndFeel()))
    {
        const auto textArea = getBottomLeftTextArea();
        const int lineHeight = 16;

        g.setFont(laf->getBoldFont(13.0f));
        g.setColour(Theme::label);
        g.drawFittedText(JucePlugin_Name,
                         textArea.getX(), textArea.getY(), textArea.getWidth(), lineHeight,
                         juce::Justification::centredLeft, 1);

        g.setFont(laf->getMonoFont(11.0f));
        g.setColour(Theme::label.withAlpha(0.7f));
        g.drawFittedText("v" + juce::String(JucePlugin_VersionString),
                         textArea.getX(), textArea.getY() + lineHeight, textArea.getWidth(), lineHeight,
                         juce::Justification::centredLeft, 1);

        g.drawFittedText("2026, Maxence Marchand - GPL v3",
                         textArea.getX(), textArea.getY() + lineHeight * 2, textArea.getWidth(), lineHeight,
                         juce::Justification::centredLeft, 1);

    }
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

    const auto textArea = getBottomLeftTextArea();
    const int lineHeight = 16;
    githubLink.setBounds(textArea.getX(), textArea.getY() + lineHeight * 3, textArea.getWidth(), lineHeight);
}