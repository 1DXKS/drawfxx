#pragma once
#include "PluginProcessor.h"

class WaveformCanvas final : public juce::Component, public juce::FileDragAndDropTarget
{
public:
    explicit WaveformCanvas (DrawFxProcessor& owner);

    void paint (juce::Graphics& g) override;
    void mouseDown (const juce::MouseEvent& e) override;
    void mouseDrag (const juce::MouseEvent& e) override;
    void mouseUp (const juce::MouseEvent& e) override;
    bool isInterestedInFileDrag (const juce::StringArray& files) override;
    void filesDropped (const juce::StringArray& files, int x, int y) override;

    int activeFx = fxThrow;

private:
    void draw (const juce::MouseEvent& e);

    DrawFxProcessor& processor;
    int lastIndex = -1;
};
