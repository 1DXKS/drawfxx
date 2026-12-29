#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace Palette
{
    const juce::Colour background { 0xff0b0c10 }, panel { 0xff14161d },
                       border { 0xff232733 }, text { 0xffe8ecf4 };
}

class DrawFxLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    DrawFxLookAndFeel()
    {
        setColour (juce::Slider::textBoxTextColourId, Palette::text);
        setColour (juce::Slider::textBoxOutlineColourId, Palette::border);
    }

    void drawButtonBackground (juce::Graphics& g, juce::Button& button, const juce::Colour&,
                               bool highlighted, bool down) override
    {
        const auto area = button.getLocalBounds().toFloat().reduced (1.5f);
        const auto neon = button.findColour (juce::TextButton::textColourOffId);
        const float alpha = button.getToggleState() || down ? 0.30f : (highlighted ? 0.18f : 0.07f);
        g.setColour (neon.withAlpha (alpha));
        g.fillRoundedRectangle (area, 9.0f);
        g.setColour (neon.withAlpha (button.getToggleState() ? 1.0f : 0.5f));
        g.drawRoundedRectangle (area, 9.0f, 1.5f);
    }
};
