#pragma once
#include <juce_dsp/juce_dsp.h>

// Efecto PHONE: banda 300 Hz - 3.4 kHz + soft clipping
class PhoneEngine
{
public:
    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();
    void process (juce::AudioBuffer<float>& buffer, float amount);

private:
    juce::dsp::StateVariableTPTFilter<float> highPass, lowPass;
    juce::SmoothedValue<float> mix;
};
