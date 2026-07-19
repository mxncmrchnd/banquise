#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "GUI/BanquiseLookAndFeel.h"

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

    // TEMPORARY: throwaway slider to visually validate the LookAndFeel
    // before building the real per-band strip components.
    juce::Slider testKnob;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> testKnobAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BanquiseAudioProcessorEditor)
};