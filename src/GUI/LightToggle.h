#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

/**
    A small analog-style "light" indicator + label, both clickable as a
    single unit (clicking the label does the same thing as clicking the
    light). Purely cosmetic/interaction — the actual on/off state and what
    a click means are entirely up to whatever owns this (see BandStrip's
    solo sync logic, which drives setLit() and handles onClick).

    Built generically enough to reuse for the master strip's Pre/Post
    lights later, not just Solo.
*/
class LightToggle : public juce::Component
{
public:
    explicit LightToggle (const juce::String& labelText);

    void paint (juce::Graphics& g) override;
    void resized() override;
    void mouseUp (const juce::MouseEvent&) override;

    void setLit (bool shouldBeLit);
    bool isLit() const { return lit; }

    std::function<void()> onClick;

private:
    bool lit = false;
    juce::Label label;

    static constexpr int lightDiameter = 10;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LightToggle)
};