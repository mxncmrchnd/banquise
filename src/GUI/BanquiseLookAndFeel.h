#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

class BanquiseLookAndFeel : public juce::LookAndFeel_V4
{
public:
    BanquiseLookAndFeel();

    void drawRotarySlider(juce::Graphics &g, int x, int y, int width, int height, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle, juce::Slider &slider) override;

    juce::Font getLabelFont(juce::Label &) override;
    juce::Typeface::Ptr getTypefaceForFont(const juce::Font &font) override;

    juce::Font getBoldFont(float height) const;
    juce::Font getMonoFont(float height) const;

    static const juce::Identifier boldLabelProperty;

private:
    juce::Typeface::Ptr kodeMonoTypeface;
    juce::Typeface::Ptr manropeBoldTypeface;
    juce::Typeface::Ptr manropeRegularTypeface;

    // Visual tuning for the rotary
    static constexpr float trackThickness = 4.0f;
    static constexpr float arcThickness = 4.0f;
    static constexpr float knobRadiusRatio = 0.65f; // knob body radius, as a fraction of the arc radius

    // Pointer line
    static constexpr float pointerThickness = 2.0f;
    static constexpr float pointerInnerRatio = 0.25f;
    static constexpr float pointerOuterRatio = 0.9f;
};