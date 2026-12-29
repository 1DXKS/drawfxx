#include "PluginEditor.h"

DrawFxEditor::DrawFxEditor (DrawFxProcessor& owner)
    : AudioProcessorEditor (&owner), processor_ (owner), canvas (owner)
{
    setLookAndFeel (&lookAndFeel);
    const char* names[] = { "THROW", "REVERSE", "STUTTER", "TAPE", "DEMON", "DOUBLER", "PHONE", "HARMONY" };
    const juce::uint32 colours[] = { 0xff00e5ff, 0xffb388ff, 0xffff4081, 0xffffab40,
                                     0xffff5252, 0xff69f0ae, 0xffffd740, 0xff448aff };

    for (size_t i = 0; i < pills.size(); ++i)
    {
        auto& pill = pills[i];
        const int fx = static_cast<int> (i);
        pill.setButtonText (names[i]);
        pill.setColour (juce::TextButton::textColourOffId, juce::Colour (colours[i]));
        pill.setColour (juce::TextButton::textColourOnId, juce::Colour (colours[i]));
        pill.setClickingTogglesState (true);
        pill.setRadioGroupId (1);
        pill.setEnabled (fx != fxDemon && fx != fxDoubler && fx != fxHarmony);  // pendientes
        pill.onClick = [this, fx] { canvas.activeFx = fx; canvas.repaint(); };
        addAndMakeVisible (pill);
    }

    pills[0].setToggleState (true, juce::dontSendNotification);
    playButton.onClick = [this] { processor_.togglePlay(); };
    clearButton.onClick = [this] { processor_.curves = {}; processor_.render(); canvas.repaint(); };
    dragButton.addMouseListener (this, false);

    for (auto* button : { &playButton, &clearButton, &dragButton })
        addAndMakeVisible (button);

    addAndMakeVisible (canvas);
    setSize (960, 540);
    startTimerHz (30);
}

DrawFxEditor::~DrawFxEditor()
{
    stopTimer();
    dragButton.removeMouseListener (this);
    setLookAndFeel (nullptr);
}

void DrawFxEditor::mouseDrag (const juce::MouseEvent& e)
{
    if (e.eventComponent != &dragButton || dragging || processor_.rendered.getNumSamples() == 0)
        return;

    const auto folder = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("DRAWFX");
    folder.createDirectory();
    const auto file = folder.getNonexistentChildFile ("drawfx", ".wav");
    std::unique_ptr<juce::OutputStream> stream = file.createOutputStream();

    if (stream == nullptr)
        return;

    juce::WavAudioFormat wav;
    auto writer = wav.createWriterFor (stream, juce::AudioFormatWriterOptions()
        .withSampleRate (processor_.clipRate)
        .withNumChannels (2)
        .withBitsPerSample (32)
        .withSampleFormat (juce::AudioFormatWriterOptions::SampleFormat::floatingPoint));

    if (writer == nullptr)
        return;

    writer->writeFromAudioSampleBuffer (processor_.rendered, 0, processor_.rendered.getNumSamples());
    writer.reset();

    dragging = true;
    performExternalDragDropOfFiles ({ file.getFullPathName() }, false, this, [this] { dragging = false; });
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
}

void DrawFxEditor::resized()
{
    auto area = getLocalBounds().reduced (20);
    area.removeFromTop (38);
    auto row = area.removeFromTop (36);
    const int width = row.getWidth() / numFx;

    for (auto& pill : pills)
        pill.setBounds (row.removeFromLeft (width).reduced (3, 0));

    auto bottom = area.removeFromBottom (40);
    playButton.setBounds (bottom.removeFromLeft (140).reduced (3));
    clearButton.setBounds (bottom.removeFromLeft (140).reduced (3));
    dragButton.setBounds (bottom.removeFromRight (240).reduced (3));
    canvas.setBounds (area.reduced (0, 12));
}

void DrawFxEditor::timerCallback()
{
    playButton.setButtonText (processor_.playing.load() ? "STOP" : "PLAY");
    canvas.repaint();
    repaint (getWidth() - 180, 12, 160, 32);
}
