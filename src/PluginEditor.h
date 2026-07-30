#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "GUI/BanquiseLookAndFeel.h"
#include "GUI/BandStrip.h"
#include "GUI/MasterStrip.h"
#include "GUI/CrossoverControls.h"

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

    juce::Image logoImage;

    BandStrip lowStrip;
    BandStrip midStrip;
    BandStrip highStrip;
    MasterStrip masterStrip;
    CrossoverControls crossoverControls;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BanquiseAudioProcessorEditor)
};