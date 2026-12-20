#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class BanquiseLookAndFeel : public juce::LookAndFeel_V4
{
public:
    BanquiseLookAndFeel();

    void drawRotarySlider(juce::Graphics &g, int x, int y, int width, int height, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle, juce::Slider &slider) override;

    juce::Label *createSliderTextBox(juce::Slider &slider) override;
    juce::Font getLabelFont(juce::Label &label) override;
};
