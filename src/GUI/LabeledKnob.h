#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

// Rotary knob: vertical drag, 150 px for the full range, Shift for fine (x10)
class Knob : public juce::Slider
{
public:
    void mouseDown(const juce::MouseEvent &e) override;
    void mouseDrag(const juce::MouseEvent &e) override;

private:
    float lastDragY = 0.0f;
    double dragProportion = 0.0;
};

// A knob attached to a parameter, with its name and value. Click the value to
// type one, double-click the knob to reset it.
class LabeledKnob : public juce::Component
{
public:
    enum class Layout
    {
        stacked, // name above, value below
        inlined  // name on the left, value on the right
    };

    LabeledKnob(juce::AudioProcessorValueTreeState &apvts, const juce::String &paramID, const juce::String &displayLabel, const juce::String &unitSuffix, Layout layoutToUse = Layout::stacked);

    void resized() override;

    juce::Slider &getSlider() { return slider; }

    // Limits the value while the user moves the knob. Values from the host
    // (session load, automation) are always shown as they are.
    std::function<double(double)> limitUserValue;

    static constexpr int knobSize = 40;
    static constexpr int textHeight = 14;
    static constexpr int preferredHeight = textHeight * 2 + knobSize;

private:
    const Layout layout;
    Knob slider;
    bool userIsChanging = false;
    juce::Label label;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LabeledKnob)
};
