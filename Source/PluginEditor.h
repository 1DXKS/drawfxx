#pragma once
#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include "WaveformCanvas.h"

class DrawFxEditor final : public juce::AudioProcessorEditor,
                           public juce::DragAndDropContainer,
                           private juce::Timer
{
public:
    explicit DrawFxEditor (DrawFxProcessor& owner);
    ~DrawFxEditor() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void mouseDrag (const juce::MouseEvent& e) override;

private:
    void timerCallback() override;

    DrawFxProcessor& processor_;
    DrawFxLookAndFeel lookAndFeel;
    WaveformCanvas canvas;
    std::array<juce::TextButton, numFx> pills;
    juce::TextButton playButton { "PLAY" }, clearButton { "BORRAR" }, dragButton { "ARRASTRAR A REAPER" };
    bool dragging = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DrawFxEditor)
};
