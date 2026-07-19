#pragma once

#include <juce_graphics/juce_graphics.h>

namespace Theme
{
    // Surfaces
    const juce::Colour background      { 0xff1a1a1a }; // main background
    const juce::Colour surfaceDarkest  { 0xff0d0d0d }; // deepest recess (e.g. meter track background)
    const juce::Colour surfaceRaised   { 0xff242424 }; // panels/cards sitting above the background

    // Content
    const juce::Colour fill  { 0xff808080 }; // default fill for shapes/knob bodies
    const juce::Colour label { 0xff808080 }; // default text color

    // Accent
    const juce::Colour highlight { 0xff99ccff }; // active states, selected solo, meter peak, focus rings
}