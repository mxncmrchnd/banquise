#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class BanquiseAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit BanquiseAudioProcessorEditor (BanquiseAudioProcessor&);
    ~BanquiseAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    BanquiseAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BanquiseAudioProcessorEditor)
};