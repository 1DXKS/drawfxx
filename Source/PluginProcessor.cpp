#include "PluginProcessor.h"
#include "PluginEditor.h"

DrawFxProcessor::DrawFxProcessor()
    : AudioProcessor (BusesProperties()
          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)) {}

void DrawFxProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (samplesPerBlock);
    hostRate = sampleRate;
}

bool DrawFxProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return out == layouts.getMainInputChannelSet()
        && (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo());
}

void DrawFxProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ignoreUnused (midi);

    if (auto* hostPlayHead = getPlayHead())
        if (const auto info = hostPlayHead->getPosition())
            if (const auto bpm = info->getBpm())
                hostBpm.store (*bpm);

    const juce::SpinLock::ScopedTryLockType lock (playbackLock);

    if (! playing.load() || ! lock.isLocked())
        return;

    double pos = position.load();
    const double step = clipRate / hostRate;

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        const int a = static_cast<int> (pos);

        if (a + 1 >= playback.getNumSamples())
        {
            playing = false;
            pos = 0.0;
            break;
        }

        const float frac = static_cast<float> (pos - a);

        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        {
            const float s0 = playback.getSample (ch, a);
            buffer.setSample (ch, i, s0 + frac * (playback.getSample (ch, a + 1) - s0));
        }

        pos += step;
    }

    position.store (pos);
}

bool DrawFxProcessor::loadClip (const juce::File& file)
{
    juce::AudioFormatManager formats;
    formats.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));

    if (reader == nullptr || reader->lengthInSamples < curveSize || reader->lengthInSamples > reader->sampleRate * 120.0)
        return false;

    playing = false;
    position = 0.0;
    clipRate = reader->sampleRate;
    clip.setSize (2, static_cast<int> (reader->lengthInSamples));
    reader->read (&clip, 0, clip.getNumSamples(), 0, true, true);
    curves = {};
    render();
    return true;
}

void DrawFxProcessor::render()
{
    if (clip.getNumSamples() == 0)
        return;

    rendered = renderClip (clip, clipRate, hostBpm.load(), curves);
    juce::AudioBuffer<float> copy;
    copy.makeCopyOf (rendered);

    const juce::SpinLock::ScopedLockType lock (playbackLock);
    std::swap (playback, copy);
}

void DrawFxProcessor::togglePlay()
{
    if (playing.load())
    {
        playing = false;
        position = 0.0;
    }
    else if (rendered.getNumSamples() > 0)
    {
        position = 0.0;
        playing = true;
    }
}

juce::AudioProcessorEditor* DrawFxProcessor::createEditor() { return new DrawFxEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new DrawFxProcessor(); }
