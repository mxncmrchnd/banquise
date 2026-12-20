#include "LabeledKnob.h"
#include "Style.h"

void Knob::mouseDown(const juce::MouseEvent &e)
{
    if (e.mods.isPopupMenu())
        return;

    juce::Slider::mouseDown(e); // starts the gesture
    lastDragY = e.position.y;
    dragProportion = valueToProportionOfLength(getValue());
}

void Knob::mouseDrag(const juce::MouseEvent &e)
{
    if (e.mods.isPopupMenu())
        return;

    const double pixelsForFullRange = e.mods.isShiftDown() ? 1500.0 : 150.0;
    dragProportion = juce::jlimit(0.0, 1.0, dragProportion + (double)(lastDragY - e.position.y) / pixelsForFullRange);
    lastDragY = e.position.y;
    setValue(proportionOfLengthToValue(dragProportion), juce::sendNotificationSync);
}

LabeledKnob::LabeledKnob(juce::AudioProcessorValueTreeState &apvts, const juce::String &paramID,
                         const juce::String &displayLabel, const juce::String &unitSuffix, Layout layoutToUse)
    : layout(layoutToUse)
{
    const bool stacked = layout == Layout::stacked;

    slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    // 270 degrees, with the gap at the bottom
    slider.setRotaryParameters(juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
    slider.setTextBoxStyle(stacked ? juce::Slider::TextBoxBelow : juce::Slider::TextBoxRight, false, stacked ? 70 : 56, textHeight);
    slider.setTextValueSuffix(unitSuffix);

    slider.onDragStart = [this]
    { userIsChanging = true; };
    slider.onDragEnd = [this]
    { userIsChanging = false; };
    slider.onValueChange = [this]
    {
        if (!userIsChanging || limitUserValue == nullptr)
            return;

        const double limited = limitUserValue(slider.getValue());
        if (limited != slider.getValue())
            slider.setValue(limited, juce::sendNotificationSync);
    };

    addAndMakeVisible(slider);

    label.setText(displayLabel, juce::dontSendNotification);
    label.setFont(Style::font(12.0f));
    label.setBorderSize({});
    label.setJustificationType(stacked ? juce::Justification::centred : juce::Justification::centredRight);
    label.setInterceptsMouseClicks(false, false);
    addAndMakeVisible(label);

    attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, paramID, slider);

    // After the attachment, which sets its own. Accepts a decimal comma.
    slider.valueFromTextFunction = [](const juce::String &text)
    { return text.replaceCharacter(',', '.').getDoubleValue(); };
}

void LabeledKnob::resized()
{
    auto bounds = getLocalBounds();

    if (layout == Layout::stacked)
    {
        label.setBounds(bounds.removeFromTop(textHeight));
    }
    else
    {
        bounds = bounds.withSizeKeepingCentre(getWidth(), knobSize);
        slider.setBounds(bounds.removeFromRight(knobSize + 60));
        label.setBounds(bounds.withTrimmedRight(4));
        return;
    }

    slider.setBounds(bounds);
}
