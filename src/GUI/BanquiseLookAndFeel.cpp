#include "BanquiseLookAndFeel.h"
#include "BinaryData.h"

BanquiseLookAndFeel::BanquiseLookAndFeel()
{
    geoformTypeface = juce::Typeface::createSystemTypefaceFor(BinaryData::Geoform_otf, BinaryData::Geoform_otfSize);

    setColour(juce::ResizableWindow::backgroundColourId, Theme::background);
    setColour(juce::Label::textColourId, Theme::label);
    setColour(juce::Slider::textBoxTextColourId, Theme::label);
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour(juce::Label::outlineColourId, juce::Colours::transparentBlack);
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
}

juce::Font BanquiseLookAndFeel::getLabelFont(juce::Label &label)
{
    bool compact = false;

    if (auto *parentSlider = dynamic_cast<juce::Slider *>(label.getParentComponent()))
        compact = (bool)parentSlider->getProperties().getWithDefault("compactValueText", false);

    return juce::FontOptions(geoformTypeface).withHeight(compact ? 11.0f : 14.0f);
}

juce::Typeface::Ptr BanquiseLookAndFeel::getTypefaceForFont(const juce::Font &)
{
    // Every juce::Font request goes through here, so returning the Geoform
    // typeface unconditionally applies it plugin-wide without needing to
    // set it component-by-component.
    return geoformTypeface;
}

void BanquiseLookAndFeel::drawRotarySlider(juce::Graphics &g, int x, int y, int width, int height, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle, juce::Slider &)
{
    const auto bounds = juce::Rectangle<float>((float)x, (float)y, (float)width, (float)height).reduced(4.0f);
    const auto centre = bounds.getCentre();
    const auto arcRadius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.5f - arcThickness * 0.5f;

    const float currentAngle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    // Track
    juce::Path track;
    track.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                        rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(Theme::surfaceDarkest);
    g.strokePath(track, juce::PathStrokeType(trackThickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Value arc
    if (sliderPosProportional > 0.0f)
    {
        juce::Path valueArc;
        valueArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, currentAngle, true);
        g.setColour(Theme::highlight);
        g.strokePath(valueArc, juce::PathStrokeType(arcThickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // Knob body
    const float knobRadius = arcRadius * knobRadiusRatio;
    g.setColour(Theme::label);
    g.fillEllipse(centre.x - knobRadius, centre.y - knobRadius, knobRadius * 2.0f, knobRadius * 2.0f);

    // Pointer line
    const juce::Point<float> pointerInner(centre.x + pointerInnerRatio * knobRadius * std::sin(currentAngle), centre.y - pointerInnerRatio * knobRadius * std::cos(currentAngle));
    const juce::Point<float> pointerOuter(centre.x + pointerOuterRatio * knobRadius * std::sin(currentAngle), centre.y - pointerOuterRatio * knobRadius * std::cos(currentAngle));

    g.setColour(juce::Colours::white);
    g.drawLine(juce::Line<float>(pointerInner, pointerOuter), pointerThickness);
}