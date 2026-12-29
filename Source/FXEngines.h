#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include <array>

enum Fx { fxThrow, fxReverse, fxStutter, fxTape, fxDemon, fxDoubler, fxPhone, fxHarmony, numFx };
constexpr int curveSize = 1000;
using Curves = std::array<std::array<float, curveSize>, numFx>;

// Aplica las curvas dibujadas sobre el clip (estereo) y devuelve el resultado
juce::AudioBuffer<float> renderClip (const juce::AudioBuffer<float>& clip, double sampleRate,
                                     double bpm, const Curves& curves);
