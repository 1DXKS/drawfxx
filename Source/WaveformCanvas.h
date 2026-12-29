#pragma once
#include <juce_audio_utils/juce_audio_utils.h>

class WaveformCanvas final : public juce::Component, public juce::FileDragAndDropTarget
{
public:
    WaveformCanvas();

    void paint (juce::Graphics& g) override;
    bool isInterestedInFileDrag (const juce::StringArray& files) override;
    void filesDropped (const juce::StringArray& files, int x, int y) override;
    void update (float peak, juce::Colour newAccent);

private:
    juce::AudioFormatManager formats;
    juce::AudioThumbnailCache cache { 4 };
    juce::AudioThumbnail thumbnail { 512, formats, cache };
    juce::Colour accent { 0xff00e5ff };
    float glow = 0.0f;
};
