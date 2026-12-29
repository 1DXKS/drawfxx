#pragma once
#include <atomic>
#include "FXEngines.h"

class DrawFxProcessor final : public juce::AudioProcessor
{
public:
    DrawFxProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override { playing = false; }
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
    void getStateInformation (juce::MemoryBlock& destData) override { juce::ignoreUnused (destData); destData.reset(); }
    void setStateInformation (const void* data, int sizeInBytes) override { juce::ignoreUnused (data, sizeInBytes); playing = false; }

    bool loadClip (const juce::File& file);
    void render();
    void togglePlay();

    // Solo se usan desde la interfaz
    juce::AudioBuffer<float> clip, rendered;
    Curves curves {};
    double clipRate = 44100.0;

    std::atomic<bool> playing { false };
    std::atomic<double> position { 0.0 };
    std::atomic<double> hostBpm { 120.0 };

private:
    juce::AudioBuffer<float> playback;   // copia que lee el hilo de audio
    juce::SpinLock playbackLock;
    double hostRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DrawFxProcessor)
};
