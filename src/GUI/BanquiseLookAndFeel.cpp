#include "BanquiseLookAndFeel.h"
#include "Style.h"

BanquiseLookAndFeel::BanquiseLookAndFeel()
{
    setDefaultSansSerifTypeface(Style::typeface(Style::Weight::regular));

    setColour(juce::ResizableWindow::backgroundColourId, Theme::bg);
    setColour(juce::Label::textColourId, Theme::textMuted);
    setColour(juce::Label::outlineWhenEditingColourId, Theme::accent);
    setColour(juce::CaretComponent::caretColourId, Theme::text);
    setColour(juce::Slider::textBoxTextColourId, Theme::textMuted);
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
}

juce::Font BanquiseLookAndFeel::getLabelFont(juce::Label &label)
{
    return label.getFont();
}

juce::Label *BanquiseLookAndFeel::createSliderTextBox(juce::Slider &slider)
{
    auto *label = LookAndFeel_V4::createSliderTextBox(slider);
    label->setFont(Style::font(12.0f));
    label->setBorderSize({});
    if (slider.getTextBoxPosition() == juce::Slider::TextBoxRight)
        label->setJustificationType(juce::Justification::centredLeft);

    // While typing a value
    label->setColour(juce::TextEditor::textColourId, Theme::text);
    label->setColour(juce::TextEditor::backgroundColourId, Theme::bg);
    label->setColour(juce::TextEditor::highlightColourId, Theme::accent.withAlpha(0.35f));
    label->setColour(juce::TextEditor::highlightedTextColourId, Theme::text);
    label->onEditorShow = [label]
    {
        if (auto *editor = label->getCurrentTextEditor())
        {
            // The default margins don't fit in such a small box
            editor->setBorder({});
            editor->setIndents(2, 0);
            editor->setJustification(label->getJustificationType());
        }
    };

    return label;
}

// Designed at 40x40 and scaled: track arc (radius 16, stroke 3), value arc in
// accent, body (radius 11), pointer (radius 4 to 10, stroke 2)
void BanquiseLookAndFeel::drawRotarySlider(juce::Graphics &g, int x, int y, int width, int height, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle, juce::Slider &slider)
{
    const float scale = (float)juce::jmin(width, height) / 40.0f;
    const auto centre = juce::Rectangle<int>(x, y, width, height).toFloat().getCentre();
    const auto angleAt = [&](float proportion)
    { return rotaryStartAngle + proportion * (rotaryEndAngle - rotaryStartAngle); };

    const float arcRadius = 16.0f * scale;
    const juce::PathStrokeType arcStroke(3.0f * scale, juce::PathStrokeType::curved, juce::PathStrokeType::rounded);

    juce::Path track;
    track.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(Theme::border);
    g.strokePath(track, arcStroke);

    // Ranges that span zero (gains) are drawn from the centre
    const bool isBipolar = slider.getMinimum() < 0.0 && slider.getMaximum() > 0.0;
    const float fromAngle = angleAt(isBipolar ? (float)slider.valueToProportionOfLength(0.0) : 0.0f);
    const float angle = angleAt(sliderPosProportional);

    if (std::abs(angle - fromAngle) > 0.001f)
    {
        juce::Path value;
        value.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, juce::jmin(fromAngle, angle), juce::jmax(fromAngle, angle), true);
        g.setColour(Theme::accent);
        g.strokePath(value, arcStroke);
    }

    const auto body = juce::Rectangle<float>(22.0f * scale, 22.0f * scale).withCentre(centre);
    g.setColour(Theme::bg);
    g.fillEllipse(body);
    g.setColour(slider.isMouseOverOrDragging() ? Theme::accent : Theme::border);
    g.drawEllipse(body, 1.0f);

    const juce::Point<float> direction(std::sin(angle), -std::cos(angle));
    juce::Path pointer;
    pointer.startNewSubPath(centre + direction * (4.0f * scale));
    pointer.lineTo(centre + direction * (10.0f * scale));
    g.setColour(Theme::text);
    g.strokePath(pointer, juce::PathStrokeType(2.0f * scale, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}
