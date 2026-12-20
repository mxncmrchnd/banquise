#include "Header.h"
#include "BinaryData.h"
#include "Style.h"

namespace
{
    // The drawn part of logo.png, in its pixels
    const juce::Rectangle<int> logoArea{47, 50, 705, 117};
}

Header::LogoLink::LogoLink()
{
    const auto file = juce::ImageCache::getFromMemory(BinaryData::logo_png, BinaryData::logo_pngSize);
    image = file.getClippedImage(logoArea);
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
}

int Header::LogoLink::getWidthForHeight(int height) const
{
    return juce::roundToInt((float)height * (float)image.getWidth() / (float)image.getHeight());
}

void Header::LogoLink::paint(juce::Graphics &g)
{
    g.setOpacity(isMouseOver() ? 0.8f : 1.0f);
    g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
    g.drawImage(image, getLocalBounds().toFloat(), juce::RectanglePlacement::centred);
}

void Header::LogoLink::mouseUp(const juce::MouseEvent &e)
{
    if (e.mouseWasClicked() && contains(e.getPosition()))
        juce::URL("https://github.com/mxncmrchnd/banquise").launchInDefaultBrowser();
}

Header::Header(BanquiseAudioProcessor &processorToUse)
    : lowMidKnob(processorToUse.apvts, ParamIDs::crossoverLowMid, "Low/Mid", " Hz", LabeledKnob::Layout::inlined),
      midHighKnob(processorToUse.apvts, ParamIDs::crossoverMidHigh, "Mid/High", " Hz", LabeledKnob::Layout::inlined),
      mixKnob(processorToUse.apvts, ParamIDs::mix, "Mix", " %", LabeledKnob::Layout::inlined)
{
    addAndMakeVisible(logo);
    addAndMakeVisible(lowMidKnob);
    addAndMakeVisible(midHighKnob);
    addAndMakeVisible(mixKnob);

    midHighKnob.limitUserValue = [this](double value)
    { return juce::jmax(value, lowMidKnob.getSlider().getValue() * minCrossoverRatio); };

    lowMidKnob.limitUserValue = [this](double value)
    { return juce::jmin(value, midHighKnob.getSlider().getValue() / minCrossoverRatio); };
}

void Header::paint(juce::Graphics &g)
{
    g.fillAll(Theme::headerBg);
    g.setColour(Theme::border);
    g.fillRect(getLocalBounds().removeFromBottom(1));
}

void Header::resized()
{
    auto bounds = getLocalBounds().reduced(16, 0);

    constexpr int logoHeight = 26;
    logo.setBounds(bounds.removeFromLeft(logo.getWidthForHeight(logoHeight)).withSizeKeepingCentre(logo.getWidthForHeight(logoHeight), logoHeight));

    mixKnob.setBounds(bounds.removeFromRight(130));
    midHighKnob.setBounds(bounds.removeFromRight(158));
    lowMidKnob.setBounds(bounds.removeFromRight(158));
}
