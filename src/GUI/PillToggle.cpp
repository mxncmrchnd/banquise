#include "PillToggle.h"
#include "Style.h"

PillToggle::PillToggle(juce::AudioProcessorValueTreeState &apvts, const juce::String &paramID, const juce::StringArray &choiceLabels)
    : labels(choiceLabels), firstChoice(0),
      attachment(*apvts.getParameter(paramID), [this](float value) { selectedChoice = juce::roundToInt(value); repaint(); })
{
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
    attachment.sendInitialUpdate();
}

PillToggle::PillToggle(juce::AudioProcessorValueTreeState &apvts, const juce::String &paramID, const juce::String &label, int choiceWhenOn)
    : labels(label), firstChoice(choiceWhenOn),
      attachment(*apvts.getParameter(paramID), [this](float value) { selectedChoice = juce::roundToInt(value); repaint(); })
{
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
    attachment.sendInitialUpdate();
}

juce::Rectangle<float> PillToggle::getSegment(int index) const
{
    const auto inner = getLocalBounds().toFloat().reduced(2.5f);
    const float width = inner.getWidth() / (float)labels.size();
    return inner.withWidth(width).translated(width * (float)index, 0.0f);
}

void PillToggle::mouseDown(const juce::MouseEvent &e)
{
    for (int i = 0; i < labels.size(); ++i)
    {
        if (!getSegment(i).contains(e.position))
            continue;

        const bool isOn = getChoice(i) == selectedChoice;
        if (!isOn)
            attachment.setValueAsCompleteGesture((float)getChoice(i));
        else if (labels.size() == 1)
            attachment.setValueAsCompleteGesture(0.0f);
    }
}

void PillToggle::paint(juce::Graphics &g)
{
    const auto bounds = getLocalBounds().toFloat().reduced(0.5f);
    g.setColour(Theme::border);
    g.drawRoundedRectangle(bounds, bounds.getHeight() * 0.5f, 1.0f);

    const auto mouse = getMouseXYRelative().toFloat();
    g.setFont(Style::font(11.0f, Style::Weight::bold).withExtraKerningFactor(0.05f));

    for (int i = 0; i < labels.size(); ++i)
    {
        const auto segment = getSegment(i);
        const bool isOn = getChoice(i) == selectedChoice;

        if (isOn)
        {
            g.setColour(Theme::accent);
            g.fillRoundedRectangle(segment, segment.getHeight() * 0.5f);
        }

        g.setColour(isOn ? Theme::onAccent : isMouseOver() && segment.contains(mouse) ? Theme::text
                                                                                      : Theme::textMuted);
        g.drawText(labels[i], segment, juce::Justification::centred, false);
    }
}
