#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <atomic>
#include "FXEngines.h"

class DrawFxProcessor final : public juce::AudioProcessor
{
public:
    DrawFxProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override { phone.reset(); }
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int index) override { juce::ignoreUnused (index); }
    const juce::String getProgramName (int index) override { juce::ignoreUnused (index); return "Default"; }
    void changeProgramName (int index, const juce::String& name) override { juce::ignoreUnused (index, name); }
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState state;
    std::atomic<float> outputPeak { 0.0f };
    std::atomic<double> hostBpm { 120.0 };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    std::atomic<float>* phoneAmount = nullptr;
    PhoneEngine phone;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DrawFxProcessor)
};
