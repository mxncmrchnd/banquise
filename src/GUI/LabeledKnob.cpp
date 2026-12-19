#include "LabeledKnob.h"

LabeledKnob::LabeledKnob (juce::AudioProcessorValueTreeState& apvts, const juce::String& paramID,
                           const juce::String& displayLabel, bool compactValueText,
                           const juce::String& unitSuffix)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, true, 70, 16);
    slider.getProperties().set ("compactValueText", compactValueText);
    slider.setTextValueSuffix (unitSuffix);

    if (compactValueText)
    {
        slider.setColour (juce::Slider::textBoxBackgroundColourId, Theme::screenBackground);
        slider.setColour (juce::Slider::textBoxOutlineColourId, Theme::label);
    }

    slider.onDragStart = [this] { userIsChanging = true; };
    slider.onDragEnd = [this] { userIsChanging = false; };
    slider.onValueChange = [this]
    {
        if (! userIsChanging || limitUserValue == nullptr)
            return;

        const double limited = limitUserValue (slider.getValue());
        if (limited != slider.getValue())
            slider.setValue (limited, juce::sendNotificationSync);
    };

    addAndMakeVisible (slider);

    label.setText (displayLabel, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (label);

    attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, paramID, slider);
}

void LabeledKnob::resized()
{
    auto bounds = getLocalBounds();
    label.setBounds (bounds.removeFromTop (16));

    bounds.reduce (juce::jmax (0, (bounds.getWidth() - maxKnobSize) / 2), juce::jmax (0, (bounds.getHeight() - maxKnobSize) / 2));
    slider.setBounds (bounds);
}