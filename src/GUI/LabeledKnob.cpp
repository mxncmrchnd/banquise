#include "LabeledKnob.h"

LabeledKnob::LabeledKnob(juce::AudioProcessorValueTreeState &apvts, const juce::String &paramID,
                         const juce::String &displayLabel)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 16);
    slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    slider.setSliderSnapsToMousePosition(false);
    addAndMakeVisible(slider);

    label.setText(displayLabel, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label);

    attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, paramID, slider);
}

void LabeledKnob::resized()
{
    auto bounds = getLocalBounds();
    label.setBounds(bounds.removeFromTop(16));

    bounds.reduce(juce::jmax(0, (bounds.getWidth() - maxKnobSize) / 2),
                  juce::jmax(0, (bounds.getHeight() - maxKnobSize) / 2));
    slider.setBounds(bounds);
}