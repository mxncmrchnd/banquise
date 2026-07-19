#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "GUI/BanquiseLookAndFeel.h"
#include "GUI/BandStrip.h"

class BanquiseAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit BanquiseAudioProcessorEditor (BanquiseAudioProcessor&);
    ~BanquiseAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    BanquiseAudioProcessor& audioProcessor;

    BanquiseLookAndFeel lookAndFeel;

    // TODO: MASTER strip not built yet — this is Low/Mid/High only.
    BandStrip lowStrip;
    BandStrip midStrip;
    BandStrip highStrip;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BanquiseAudioProcessorEditor)
};