#include "FXEngines.h"

juce::AudioBuffer<float> renderClip (const juce::AudioBuffer<float>& clip, double sampleRate,
                                     double bpm, const Curves& curves)
{
    const int length = clip.getNumSamples();
    const int total = length + static_cast<int> (sampleRate * 2.0);
    const double beat = sampleRate * 60.0 / juce::jlimit (40.0, 300.0, bpm);

    juce::AudioBuffer<float> out (2, total);
    out.clear();

    auto amount = [&] (int fx, int i)
    {
        if (i >= length)
            return 0.0f;
        const auto index = static_cast<size_t> (static_cast<juce::int64> (i) * curveSize / length);
        return curves[static_cast<size_t> (fx)][index];
    };

    // STUTTER (1/16), TAPE (frenado) y PHONE sobre la senal principal
    const int slice = juce::jmax (1, static_cast<int> (beat / 4.0));
    const int fade = juce::jmax (1, static_cast<int> (sampleRate * 0.003));

    for (int ch = 0; ch < 2; ++ch)
    {
        juce::dsp::IIR::Filter<float> highPass, lowPass;
        highPass.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighPass (sampleRate, 300.0f);
        lowPass.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass (sampleRate, 3400.0f);
        int stutterStart = -1, tapeStart = -1;
        double tapePos = 0.0;

        for (int i = 0; i < length; ++i)
        {
            float x = clip.getSample (ch, i);
            const float stutter = amount (fxStutter, i);
            const float tape = amount (fxTape, i);

            if (stutter > 0.01f)
            {
                if (stutterStart < 0)
                    stutterStart = i;
                const int phase = (i - stutterStart) % slice;
                const float env = juce::jmin (1.0f, static_cast<float> (juce::jmin (phase, slice - phase)) / static_cast<float> (fade));
                x += stutter * (clip.getSample (ch, stutterStart + phase) * env - x);
            }
            else
                stutterStart = -1;

            if (tape > 0.01f)
            {
                if (tapeStart < 0)
                {
                    tapeStart = i;
                    tapePos = i;
                }
                const int a = static_cast<int> (tapePos);
                const float frac = static_cast<float> (tapePos - a);
                const float s0 = clip.getSample (ch, a);
                const float s1 = clip.getSample (ch, juce::jmin (a + 1, length - 1));
                x = s0 + frac * (s1 - s0);
                tapePos += 1.0 - static_cast<double> (tape);   // mas alto = mas lento
            }
            else
                tapeStart = -1;

            const float band = lowPass.processSample (highPass.processSample (x));
            x += amount (fxPhone, i) * (std::tanh (2.5f * band) * 0.6f - x);
            out.setSample (ch, i, x);
        }
    }

    // THROW: delay ping-pong 1/8 con punto
    const int delay = juce::jmax (1, static_cast<int> (beat * 0.75));
    juce::AudioBuffer<float> echo (2, total);
    echo.clear();

    for (int i = delay; i < total; ++i)
        for (int ch = 0; ch < 2; ++ch)
        {
            const int j = i - delay;
            const float send = j < length ? clip.getSample (ch, j) * amount (fxThrow, j) : 0.0f;
            echo.setSample (ch, i, send * 0.7f + echo.getSample (1 - ch, j) * 0.45f);
        }

    // REVERSE: reverb inversa que entra un tiempo antes de cada zona dibujada
    juce::AudioBuffer<float> swell (2, total);
    swell.clear();
    const int swellLength = static_cast<int> (beat * 2.0);

    for (int start = 0; start < length; ++start)
    {
        if (amount (fxReverse, start) <= 0.01f || (start > 0 && amount (fxReverse, start - 1) > 0.01f))
            continue;

        juce::AudioBuffer<float> tail (2, swellLength);
        tail.clear();
        const int grab = juce::jmin (swellLength / 2, length - start);

        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < grab; ++i)
                tail.setSample (ch, i, clip.getSample (ch, start + grab - 1 - i));

        juce::Reverb reverb;
        reverb.setSampleRate (sampleRate);
        reverb.setParameters ({ 0.85f, 0.4f, 0.8f, 0.0f, 1.0f, 0.0f });
        reverb.processStereo (tail.getWritePointer (0), tail.getWritePointer (1), swellLength);
        tail.reverse (0, swellLength);
        tail.applyGainRamp (swellLength - fade, fade, 1.0f, 0.0f);

        const int first = juce::jmax (0, swellLength - start);
        for (int ch = 0; ch < 2; ++ch)
            swell.addFrom (ch, start - swellLength + first, tail, ch, first, swellLength - first);
    }

    for (int ch = 0; ch < 2; ++ch)
    {
        out.addFrom (ch, 0, echo, ch, 0, total);
        out.addFrom (ch, 0, swell, ch, 0, total);
    }

    return out;
}
