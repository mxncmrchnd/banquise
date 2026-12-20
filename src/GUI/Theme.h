#pragma once

#include <juce_graphics/juce_graphics.h>

// Every colour of the UI, by role. Same palette as Adelie and rackhopper, with
// a light blue accent.
namespace Theme
{
    const juce::Colour bg{0xff13171c};        // window, knob body, meter bars
    const juce::Colour surface{0xff1c2229};   // panels
    const juce::Colour border{0xff2e3741};    // outlines, knob track
    const juce::Colour text{0xffeef1f4};      // main text, knob pointer
    const juce::Colour textMuted{0xff98a3af}; // labels, values, titles
    const juce::Colour accent{0xff99ccff};    // value arcs, on states, hover
    const juce::Colour onAccent{0xff13171c};  // text on an accent fill
    const juce::Colour headerBg{0xff0b0e12};  // top strip
}
