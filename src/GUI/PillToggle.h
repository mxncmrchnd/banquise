#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

// Pill-shaped control attached to a choice parameter. The lit segment is an
// accent pill.
class PillToggle : public juce::Component
{
public:
    // One segment per choice
    PillToggle(juce::AudioProcessorValueTreeState &apvts, const juce::String &paramID, const juce::StringArray &choiceLabels);
    // A single segment, lit when the parameter is at the given choice. A click
    // selects it, or goes back to the first choice.
    PillToggle(juce::AudioProcessorValueTreeState &apvts, const juce::String &paramID, const juce::String &label, int choiceWhenOn);

    void paint(juce::Graphics &g) override;
    void mouseDown(const juce::MouseEvent &e) override;
    void mouseEnter(const juce::MouseEvent &) override { repaint(); }
    void mouseMove(const juce::MouseEvent &) override { repaint(); }
    void mouseExit(const juce::MouseEvent &) override { repaint(); }

private:
    juce::Rectangle<float> getSegment(int index) const;
    int getChoice(int segment) const { return firstChoice + segment; }

    const juce::StringArray labels;
    const int firstChoice;
    int selectedChoice = 0;
    juce::ParameterAttachment attachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PillToggle)
};
