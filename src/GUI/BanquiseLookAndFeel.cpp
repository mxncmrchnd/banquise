#include "BanquiseLookAndFeel.h"
#include "BinaryData.h"

const juce::Identifier BanquiseLookAndFeel::boldLabelProperty("boldLabel");

BanquiseLookAndFeel::BanquiseLookAndFeel()
{
    manropeBoldTypeface = juce::Typeface::createSystemTypefaceFor(BinaryData::ManropeBold_ttf, BinaryData::ManropeBold_ttfSize);
    kodeMonoTypeface = juce::Typeface::createSystemTypefaceFor(BinaryData::KodeMono_ttf, BinaryData::KodeMono_ttfSize);
    manropeRegularTypeface = juce::Typeface::createSystemTypefaceFor(BinaryData::ManropeRegular_ttf, BinaryData::ManropeRegular_ttfSize);

    setColour(juce::ResizableWindow::backgroundColourId, Theme::background);
    setColour(juce::Label::textColourId, Theme::label);
    setColour(juce::Slider::textBoxTextColourId, Theme::label);
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour(juce::Label::outlineColourId, juce::Colours::transparentBlack);
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
}

juce::Font BanquiseLookAndFeel::getLabelFont(juce::Label &label)
{
    bool isValueText = false;

    if (auto *parentSlider = dynamic_cast<juce::Slider *>(label.getParentComponent()))
        isValueText = (bool)parentSlider->getProperties().getWithDefault("compactValueText", false);

    const bool isBoldLabel = (bool)label.getProperties().getWithDefault(boldLabelProperty.toString(), false);

    if (isValueText)
        return juce::FontOptions(kodeMonoTypeface).withHeight(11.0f);

    if (isBoldLabel)
        return juce::FontOptions(manropeBoldTypeface).withHeight(14.0f);

    return juce::FontOptions(manropeRegularTypeface).withHeight(14.0f);
}

juce::Font BanquiseLookAndFeel::getBoldFont(float height) const
{
    return juce::FontOptions(manropeBoldTypeface).withHeight(height);
}

juce::Font BanquiseLookAndFeel::getMonoFont(float height) const
{
    return juce::FontOptions(kodeMonoTypeface).withHeight(height);
}

juce::Typeface::Ptr BanquiseLookAndFeel::getTypefaceForFont(const juce::Font &)
{
    return manropeRegularTypeface;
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