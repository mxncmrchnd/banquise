#pragma once

#include <juce_graphics/juce_graphics.h>

namespace Theme
{
    // Surfaces
    const juce::Colour background      { 0xff171b21 }; // main background
    const juce::Colour surfaceDarkest  { 0xff0d1015 }; // deepest recess (e.g. meter track background)
    const juce::Colour surfaceRaised   { 0xff232933 }; // panels/cards sitting above the background
    const juce::Colour screenBackground { 0xff090b10 }; // recessed digital-readout background, darker than surfaceDarkest

    // Content
    const juce::Colour fill  { 0xff77808c }; // default fill for shapes/knob bodies
    const juce::Colour label { 0xff808080 }; // default text color

    // Accent
    const juce::Colour highlight { 0xff99ccff }; // active states, selected solo, meter peak, focus rings
}