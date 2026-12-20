#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

// Fonts and shared drawing
namespace Style
{
    // Inter, embedded
    enum class Weight
    {
        regular,
        bold
    };

    juce::Typeface::Ptr typeface(Weight weight);
    juce::Font font(float size, Weight weight = Weight::regular);

    // Panel: surface fill, 1 px border, with its title in the top-left corner
    void panel(juce::Graphics &g, juce::Rectangle<int> bounds, const juce::String &title);
    // Group inside a panel: 1 px border, with a smaller title
    void groupBox(juce::Graphics &g, juce::Rectangle<int> bounds, const juce::String &title);

    constexpr int panelPadding = 8;
    constexpr int panelTitleHeight = 34;
    constexpr int groupTitleHeight = 20;
}
