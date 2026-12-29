#pragma once
#include <array>
#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include "WaveformCanvas.h"

class DrawFxEditor final : public juce::AudioProcessorEditor,
                           public juce::FileDragAndDropContainer,
                           private juce::Timer
{
public:
    explicit DrawFxEditor (DrawFxProcessor& owner);
    ~DrawFxEditor() override;

    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    void timerCallback() override;

    DrawFxProcessor& processor_;
    DrawFxLookAndFeel lookAndFeel;
    WaveformCanvas canvas;
    std::array<juce::TextButton, 8> pills;
    juce::Slider phoneSlider { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight };
    juce::AudioProcessorValueTreeState::SliderAttachment phoneAttachment;
    juce::Colour accent { 0xff00e5ff };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DrawFxEditor)
};
