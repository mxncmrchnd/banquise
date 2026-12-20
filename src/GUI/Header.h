#pragma once

#include "../PluginProcessor.h"
#include "LabeledKnob.h"

// Top strip: the logo (a link to the repository), then the controls that apply
// to the whole plugin: crossover frequencies and dry/wet mix.
class Header : public juce::Component
{
public:
    explicit Header(BanquiseAudioProcessor &processorToUse);

    void paint(juce::Graphics &g) override;
    void resized() override;

    static constexpr int preferredHeight = 52;

private:
    class LogoLink : public juce::Component
    {
    public:
        LogoLink();

        void paint(juce::Graphics &g) override;
        void mouseEnter(const juce::MouseEvent &) override { repaint(); }
        void mouseExit(const juce::MouseEvent &) override { repaint(); }
        void mouseUp(const juce::MouseEvent &e) override;

        int getWidthForHeight(int height) const;

    private:
        juce::Image image; // without the empty margins of the file
    };

    LogoLink logo;
    LabeledKnob lowMidKnob;
    LabeledKnob midHighKnob;
    LabeledKnob mixKnob;

    static constexpr float minCrossoverRatio = 1.26f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Header)
};
