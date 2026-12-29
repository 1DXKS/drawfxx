#include "PluginProcessor.h"
#include "PluginEditor.h"

DrawFxProcessor::DrawFxProcessor()
    : AudioProcessor (BusesProperties()
          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      state (*this, nullptr, "DRAWFX", createLayout())
{
    phoneAmount = state.getRawParameterValue ("phone");
}

juce::AudioProcessorValueTreeState::ParameterLayout DrawFxProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "phone", 1 }, "Phone", 0.0f, 1.0f, 0.0f));
    return layout;
}

void DrawFxProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    phone.prepare ({ sampleRate,
                     static_cast<juce::uint32> (samplesPerBlock),
                     static_cast<juce::uint32> (getTotalNumOutputChannels()) });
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
    juce::ScopedNoDenormals noDenormals;

    if (auto* hostPlayHead = getPlayHead())
        if (const auto position = hostPlayHead->getPosition())
            if (const auto bpm = position->getBpm())
                hostBpm.store (*bpm);

    phone.process (buffer, phoneAmount->load());
    outputPeak.store (buffer.getMagnitude (0, buffer.getNumSamples()));
}

void DrawFxProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (const auto xml = state.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void DrawFxProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (const auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (state.state.getType()))
            state.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* DrawFxProcessor::createEditor() { return new DrawFxEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new DrawFxProcessor(); }
