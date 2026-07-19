#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

class BanquiseLookAndFeel : public juce::LookAndFeel_V4
{
public:
    BanquiseLookAndFeel();

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                            float sliderPosProportional, float rotaryStartAngle,
                            float rotaryEndAngle, juce::Slider& slider) override;

    juce::Font getLabelFont (juce::Label&) override;
    juce::Typeface::Ptr getTypefaceForFont (const juce::Font& font) override;

private:
    juce::Typeface::Ptr geoformTypeface;

    static constexpr float trackThickness = 4.0f;
    static constexpr float arcThickness   = 4.0f;
    static constexpr float knobRadiusRatio = 0.65f; // knob body radius, as a fraction of the arc radius
};