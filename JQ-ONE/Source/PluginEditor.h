#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class JQOneAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit JQOneAudioProcessorEditor (JQOneAudioProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    JQOneAudioProcessor& audioProcessor;
    std::unique_ptr<juce::GenericAudioProcessorEditor> controls;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (JQOneAudioProcessorEditor)
};
