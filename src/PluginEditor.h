#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "GUI/BanquiseLookAndFeel.h"
#include "GUI/BandStrip.h"
#include "GUI/MasterStrip.h"
#include "GUI/Header.h"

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

    BanquiseAudioProcessor &audioProcessor;

    BanquiseLookAndFeel lookAndFeel;

    BandStrip lowStrip;
    BandStrip midStrip;
    BandStrip highStrip;
    MasterStrip masterStrip;
    Header header;

    static constexpr int stripWidth = 214;
    static constexpr int margin = 8;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BanquiseAudioProcessorEditor)
};