#include "PluginEditor.h"

BanquiseAudioProcessorEditor::BanquiseAudioProcessorEditor (BanquiseAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (400, 300);
}

BanquiseAudioProcessorEditor::~BanquiseAudioProcessorEditor()
{
}

void BanquiseAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (16.0f));
    g.drawFittedText ("Banquise (placeholder editor)", getLocalBounds(), juce::Justification::centred, 1);
}

void BanquiseAudioProcessorEditor::resized()
{
}