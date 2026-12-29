#include "WaveformCanvas.h"
#include "CustomLookAndFeel.h"

namespace
{
    const juce::uint32 fxColours[] = { 0xff00e5ff, 0xffb388ff, 0xffff4081, 0xffffab40,
                                       0xffff5252, 0xff69f0ae, 0xffffd740, 0xff448aff };
}

WaveformCanvas::WaveformCanvas (DrawFxProcessor& owner) : processor (owner) {}

bool WaveformCanvas::isInterestedInFileDrag (const juce::StringArray& files)
{
    return files.size() == 1 && files[0].endsWithIgnoreCase (".wav");
}

void WaveformCanvas::filesDropped (const juce::StringArray& files, int x, int y)
{
    juce::ignoreUnused (x, y);
    processor.loadClip (juce::File (files[0]));
    repaint();
}

void WaveformCanvas::draw (const juce::MouseEvent& e)
{
    const int index = juce::jlimit (0, curveSize - 1, e.x * curveSize / juce::jmax (1, getWidth()));
    const float value = e.mods.isRightButtonDown()
        ? 0.0f
        : juce::jlimit (0.0f, 1.0f, 1.0f - static_cast<float> (e.y) / static_cast<float> (getHeight()));
    const int from = lastIndex < 0 ? index : lastIndex;

    for (int i = juce::jmin (from, index); i <= juce::jmax (from, index); ++i)
        processor.curves[static_cast<size_t> (activeFx)][static_cast<size_t> (i)] = value;

    lastIndex = index;
    repaint();
}

void WaveformCanvas::mouseDown (const juce::MouseEvent& e) { lastIndex = -1; draw (e); }
void WaveformCanvas::mouseDrag (const juce::MouseEvent& e) { draw (e); }
void WaveformCanvas::mouseUp (const juce::MouseEvent& e)
{
    juce::ignoreUnused (e);
    processor.render();
}

void WaveformCanvas::paint (juce::Graphics& g)
{
    g.fillAll (Palette::panel);
    const int length = processor.clip.getNumSamples();
    const int width = getWidth();
    const float height = static_cast<float> (getHeight());

    if (length == 0)
    {
        g.setColour (Palette::text);
        g.drawText ("Arrastra un WAV aqui", getLocalBounds(), juce::Justification::centred);
        return;
    }

    g.setColour (Palette::text.withAlpha (0.35f));

    for (int x = 0; x < width; ++x)
    {
        const int start = static_cast<int> (static_cast<juce::int64> (x) * length / width);
        const int count = juce::jmax (1, length / width);
        const float peak = processor.clip.getMagnitude (start, juce::jmin (count, length - start)) * height * 0.45f;
        g.drawVerticalLine (x, height * 0.5f - peak, height * 0.5f + peak + 1.0f);
    }

    for (size_t fx = 0; fx < numFx; ++fx)
    {
        juce::Path path;
        path.startNewSubPath (0.0f, height);

        for (int i = 0; i < curveSize; ++i)
            path.lineTo (static_cast<float> (i * width) / curveSize, height - processor.curves[fx][static_cast<size_t> (i)] * (height - 2.0f));

        path.lineTo (static_cast<float> (width), height);
        const juce::Colour colour (fxColours[fx]);
        g.setColour (colour.withAlpha (0.20f));
        g.fillPath (path);
        g.setColour (colour.withAlpha (static_cast<int> (fx) == activeFx ? 1.0f : 0.45f));
        g.strokePath (path, juce::PathStrokeType (2.0f));
    }

    if (processor.playing.load())
    {
        g.setColour (Palette::text);
        g.drawVerticalLine (static_cast<int> (processor.position.load() / length * width), 0.0f, height);
    }
}
