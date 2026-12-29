#include "WaveformCanvas.h"
#include "CustomLookAndFeel.h"

WaveformCanvas::WaveformCanvas() { formats.registerBasicFormats(); }

bool WaveformCanvas::isInterestedInFileDrag (const juce::StringArray& files)
{
    return files.size() == 1 && files[0].endsWithIgnoreCase (".wav");
}

void WaveformCanvas::filesDropped (const juce::StringArray& files, int x, int y)
{
    juce::ignoreUnused (x, y);
    thumbnail.setSource (new juce::FileInputSource (juce::File (files[0])));
    repaint();
}

void WaveformCanvas::update (float peak, juce::Colour newAccent)
{
    glow = juce::jmax (juce::jmin (peak, 1.0f), glow * 0.9f);
    accent = accent.interpolatedWith (newAccent, 0.2f);
    repaint();
}

void WaveformCanvas::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat().reduced (1.0f);
    g.setColour (Palette::panel);
    g.fillRoundedRectangle (area, 12.0f);
    g.setColour (Palette::border);
    g.drawRoundedRectangle (area, 12.0f, 1.0f);

    for (int i = 1; i < 16; ++i)
        g.drawVerticalLine (getWidth() * i / 16, 8.0f, static_cast<float> (getHeight() - 8));

    g.setColour (accent.withAlpha (0.55f + 0.45f * glow));

    if (thumbnail.getTotalLength() > 0.0)
        thumbnail.drawChannels (g, getLocalBounds().reduced (12), 0.0, thumbnail.getTotalLength(), 0.9f);
    else
        g.drawText ("Arrastra un WAV aqui", getLocalBounds(), juce::Justification::centred);
}
