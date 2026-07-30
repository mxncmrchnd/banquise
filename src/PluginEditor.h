#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "GUI/BanquiseLookAndFeel.h"
#include "GUI/BandStrip.h"
#include "GUI/MasterStrip.h"
#include "GUI/CrossoverControls.h"

class BanquiseHyperlinkButton : public juce::HyperlinkButton
{
public:
    BanquiseHyperlinkButton(BanquiseLookAndFeel &lookAndFeelToUse) : lookAndFeel(lookAndFeelToUse) {}

    void paintButton(juce::Graphics &g, bool isMouseOverButton, bool isButtonDown) override
    {
        const auto textColour = findColour(juce::HyperlinkButton::textColourId);
        g.setColour(isButtonDown ? textColour.darker(0.3f) : textColour);

        auto font = lookAndFeel.getMonoFont(11.0f);
        font.setUnderline(isMouseOverButton);
        g.setFont(font);

        g.drawText(getButtonText(), getLocalBounds(), getJustificationType(), true);
    }

private:
    BanquiseLookAndFeel &lookAndFeel;
};

class BanquiseAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit BanquiseAudioProcessorEditor(BanquiseAudioProcessor &);
    ~BanquiseAudioProcessorEditor() override;

    void paint(juce::Graphics &) override;
    void resized() override;
    void visibilityChanged() override;

private:
    void timerCallback() override;
    void forceFullRelayout();
    juce::Rectangle<int> getBottomLeftTextArea() const;

    BanquiseAudioProcessor &audioProcessor;

    BanquiseLookAndFeel lookAndFeel;

    juce::Image logoImage;

    BandStrip lowStrip;
    BandStrip midStrip;
    BandStrip highStrip;
    MasterStrip masterStrip;
    CrossoverControls crossoverControls;

    BanquiseHyperlinkButton githubLink;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BanquiseAudioProcessorEditor)
};