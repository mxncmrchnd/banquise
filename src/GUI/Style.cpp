#include "Style.h"
#include "BinaryData.h"

juce::Typeface::Ptr Style::typeface(Weight weight)
{
    static auto regular = juce::Typeface::createSystemTypefaceFor(BinaryData::InterRegular_ttf, BinaryData::InterRegular_ttfSize);
    static auto bold = juce::Typeface::createSystemTypefaceFor(BinaryData::InterBold_ttf, BinaryData::InterBold_ttfSize);

    return weight == Weight::bold ? bold : regular;
}

juce::Font Style::font(float size, Weight weight)
{
    return juce::Font(juce::FontOptions(typeface(weight))).withHeight(size);
}

namespace
{
    void drawTitle(juce::Graphics &g, juce::Rectangle<int> area, const juce::String &title, float size)
    {
        g.setFont(Style::font(size, Style::Weight::bold).withExtraKerningFactor(0.08f));
        g.setColour(Theme::textMuted);
        g.drawText(title.toUpperCase(), area, juce::Justification::centredLeft);
    }
}

void Style::panel(juce::Graphics &g, juce::Rectangle<int> bounds, const juce::String &title)
{
    const auto box = bounds.toFloat().reduced(0.5f);
    g.setColour(Theme::surface);
    g.fillRoundedRectangle(box, 8.0f);
    g.setColour(Theme::border);
    g.drawRoundedRectangle(box, 8.0f, 1.0f);

    drawTitle(g, bounds.removeFromTop(panelTitleHeight).reduced(panelPadding + 2, 0), title, 14.0f);
}

void Style::groupBox(juce::Graphics &g, juce::Rectangle<int> bounds, const juce::String &title)
{
    g.setColour(Theme::border);
    g.drawRoundedRectangle(bounds.toFloat().reduced(0.5f), 6.0f, 1.0f);

    drawTitle(g, bounds.removeFromTop(groupTitleHeight).reduced(8, 0).translated(0, 2), title, 11.0f);
}
