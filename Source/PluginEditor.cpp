#include "PluginEditor.h"

DrawFxEditor::DrawFxEditor (DrawFxProcessor& owner)
    : AudioProcessorEditor (&owner), processor_ (owner),
      phoneAttachment (owner.state, "phone", phoneSlider)
{
    setLookAndFeel (&lookAndFeel);
    const char* names[] = { "THROW", "REVERSE", "STUTTER", "TAPE", "DEMON", "DOUBLER", "PHONE", "HARMONY" };
    const juce::uint32 colours[] = { 0xff00e5ff, 0xffb388ff, 0xffff4081, 0xffffab40,
                                     0xffff5252, 0xff69f0ae, 0xffffd740, 0xff448aff };

    for (size_t i = 0; i < pills.size(); ++i)
    {
        auto& pill = pills[i];
        const juce::Colour colour (colours[i]);
        pill.setButtonText (names[i]);
        pill.setColour (juce::TextButton::textColourOffId, colour);
        pill.setColour (juce::TextButton::textColourOnId, colour);
        pill.setClickingTogglesState (true);
        pill.setRadioGroupId (1);
        pill.onClick = [this, colour] { accent = colour; };
        addAndMakeVisible (pill);
    }

    pills[0].setToggleState (true, juce::dontSendNotification);
    addAndMakeVisible (canvas);
    addAndMakeVisible (phoneSlider);
    setSize (960, 540);
    startTimerHz (60);
}

DrawFxEditor::~DrawFxEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void DrawFxEditor::paint (juce::Graphics& g)
{
    g.fillAll (Palette::background);
    g.setColour (Palette::text);
    g.setFont (juce::FontOptions (26.0f, juce::Font::bold));
    g.drawText ("DRAWFX", 20, 12, 200, 32, juce::Justification::centredLeft);
    g.setFont (juce::FontOptions (15.0f));
    g.drawText (juce::String (processor_.hostBpm.load(), 2) + " BPM",
                getWidth() - 180, 12, 160, 32, juce::Justification::centredRight);
    g.drawText ("PHONE", 20, getHeight() - 48, 70, 28, juce::Justification::centredLeft);
}

void DrawFxEditor::resized()
{
    auto area = getLocalBounds().reduced (20);
    area.removeFromTop (38);
    auto row = area.removeFromTop (36);
    const int width = row.getWidth() / static_cast<int> (pills.size());

    for (auto& pill : pills)
        pill.setBounds (row.removeFromLeft (width).reduced (3, 0));

    auto bottom = area.removeFromBottom (36);
    bottom.removeFromLeft (70);
    phoneSlider.setBounds (bottom);
    canvas.setBounds (area.reduced (0, 12));
}

void DrawFxEditor::timerCallback()
{
    canvas.update (processor_.outputPeak.load(), accent);
    repaint (getWidth() - 180, 12, 160, 32);
}
