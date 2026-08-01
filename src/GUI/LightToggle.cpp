#include "LightToggle.h"

LightToggle::LightToggle (const juce::String& labelText)
{
    label.setText (labelText, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centredLeft);

    // Clicks pass through to this component rather than being consumed by
    // the label — this is what makes "click the label" and "click the
    // light" both trigger the same onClick.
    label.setInterceptsMouseClicks (false, false);
    addAndMakeVisible (label);

    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void LightToggle::setLit (bool shouldBeLit)
{
    if (lit != shouldBeLit)
    {
        lit = shouldBeLit;
        repaint();
    }
}

void LightToggle::mouseUp (const juce::MouseEvent&)
{
    if (onClick)
        onClick();
}

void LightToggle::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();
    const float cy = bounds.getCentreY();
    const float cx = bounds.getX() + (float) lightDiameter * 0.5f + 2.0f;

    g.setColour (lit ? Theme::highlight : Theme::surfaceDarkest);
    g.fillEllipse (cx - (float) lightDiameter * 0.5f, cy - (float) lightDiameter * 0.5f,
                   (float) lightDiameter, (float) lightDiameter);

    // Subtle ring so the light reads clearly even when unlit, against a
    // background that's otherwise a similar dark tone.
    g.setColour (Theme::label.withAlpha (0.4f));
    g.drawEllipse (cx - (float) lightDiameter * 0.5f, cy - (float) lightDiameter * 0.5f,
                   (float) lightDiameter, (float) lightDiameter, 1.0f);
}

void LightToggle::resized()
{
    auto bounds = getLocalBounds();
    bounds.removeFromLeft (lightDiameter + 8); // room for the light circle
    label.setBounds (bounds);
}