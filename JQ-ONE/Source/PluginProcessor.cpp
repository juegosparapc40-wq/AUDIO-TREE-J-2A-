#include "PluginProcessor.h"
#include "PluginEditor.h"

JQOneAudioProcessor::JQOneAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "JQONE_STATE", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout JQOneAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (int i = 0; i < bandCount; ++i)
    {
        const auto n = juce::String (i + 1);
        layout.add (std::make_unique<juce::AudioParameterBool> ("B" + n + "_ON", "Band " + n + " On", i == 0));
        layout.add (std::make_unique<juce::AudioParameterFloat> ("B" + n + "_FREQ", "Band " + n + " Frequency",
            juce::NormalisableRange<float> (20.0f, 20000.0f, 0.01f, 0.25f), 100.0f * std::pow (4.0f, static_cast<float> (i))));
        layout.add (std::make_unique<juce::AudioParameterFloat> ("B" + n + "_GAIN", "Band " + n + " Gain",
            juce::NormalisableRange<float> (-18.0f, 18.0f, 0.01f), 0.0f));
        layout.add (std::make_unique<juce::AudioParameterFloat> ("B" + n + "_Q", "Band " + n + " Q",
            juce::NormalisableRange<float> (0.1f, 10.0f, 0.001f, 0.5f), 0.707f));
    }
    return layout;
}

void JQOneAudioProcessor::prepareToPlay (double sampleRate, int)
{
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, 512, static_cast<juce::uint32> (getTotalNumOutputChannels()) };
    for (auto& band : filters)
        for (auto& filter : band)
        {
            filter.reset();
            filter.prepare (spec);
        }
    updateFilters();
}

void JQOneAudioProcessor::releaseResources()
{
    for (auto& band : filters)
        for (auto& filter : band)
            filter.reset();
}

bool JQOneAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto output = layouts.getMainOutputChannelSet();
    if (output != juce::AudioChannelSet::mono() && output != juce::AudioChannelSet::stereo())
        return false;
    return output == layouts.getMainInputChannelSet();
}

void JQOneAudioProcessor::updateFilters()
{
    for (int i = 0; i < bandCount; ++i)
    {
        const auto n = juce::String (i + 1);
        const auto frequency = parameters.getRawParameterValue ("B" + n + "_FREQ")->load();
        const auto gain = parameters.getRawParameterValue ("B" + n + "_GAIN")->load();
        const auto q = parameters.getRawParameterValue ("B" + n + "_Q")->load();
        const auto coefficients = juce::dsp::IIR::Coefficients<float>::makePeakFilter (
            currentSampleRate, frequency, q, juce::Decibels::decibelsToGain (gain));
        for (auto& filter : filters[static_cast<size_t> (i)])
            filter.coefficients = coefficients;
    }
}

void JQOneAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const auto channels = juce::jmin (buffer.getNumChannels(), 2);
    updateFilters();

    for (int band = 0; band < bandCount; ++band)
    {
        const auto id = "B" + juce::String (band + 1) + "_ON";
        if (parameters.getRawParameterValue (id)->load() < 0.5f)
            continue;

        for (int channel = 0; channel < channels; ++channel)
            filters[static_cast<size_t> (band)][static_cast<size_t> (channel)]
                .processSamples (buffer.getWritePointer (channel), buffer.getNumSamples());
    }
}

juce::AudioProcessorEditor* JQOneAudioProcessor::createEditor()
{
    return new JQOneAudioProcessorEditor (*this);
}

void JQOneAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void JQOneAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new JQOneAudioProcessor();
}
