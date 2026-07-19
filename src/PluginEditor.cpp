#include "PluginEditor.h"
#include "Parameters.h"

BanquiseAudioProcessorEditor::BanquiseAudioProcessorEditor (BanquiseAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lookAndFeel);

    testKnob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    testKnob.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible (testKnob);

    testKnobAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        audioProcessor.apvts, ParamIDs::bandParam (ParamIDs::Low, "compress", "threshold"), testKnob);

    addAndMakeVisible (testMeter);

    setSize (400, 300);
}

BanquiseAudioProcessorEditor::~BanquiseAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

void BanquiseAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (Theme::background);
}

void BanquiseAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    testMeter.setBounds (bounds.removeFromLeft (60).reduced (4));
    testKnob.setBounds (bounds.withSizeKeepingCentre (120, 140));
}