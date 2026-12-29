#include "FXEngines.h"

void PhoneEngine::prepare (const juce::dsp::ProcessSpec& spec)
{
    using Type = juce::dsp::StateVariableTPTFilterType;
    highPass.prepare (spec);
    lowPass.prepare (spec);
    highPass.setType (Type::highpass);
    lowPass.setType (Type::lowpass);
    highPass.setCutoffFrequency (300.0f);
    lowPass.setCutoffFrequency (juce::jmin (3400.0f, static_cast<float> (spec.sampleRate * 0.45)));
    mix.reset (spec.sampleRate, 0.02);
    reset();
}

void PhoneEngine::reset()
{
    highPass.reset();
    lowPass.reset();
}

void PhoneEngine::process (juce::AudioBuffer<float>& buffer, float amount)
{
    mix.setTargetValue (amount);

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        const float wetGain = mix.getNextValue();

        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        {
            const float dry = buffer.getSample (ch, i);
            const float band = lowPass.processSample (ch, highPass.processSample (ch, dry));
            const float wet = std::tanh (2.5f * band) * 0.6f;
            buffer.setSample (ch, i, dry + wetGain * (wet - dry));
        }
    }
}
