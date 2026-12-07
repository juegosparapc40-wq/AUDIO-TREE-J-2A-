#include "PluginEditor.h"

JQOneAudioProcessorEditor::JQOneAudioProcessorEditor (JQOneAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    controls = std::make_unique<juce::GenericAudioProcessorEditor> (p);
    addAndMakeVisible (*controls);
    setSize (760, 560);
}

void JQOneAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour::fromRGB (18, 19, 23));
    g.setColour (juce::Colour::fromRGB (238, 185, 67));
    g.setFont (juce::Font (25.0f, juce::Font::bold));
    g.drawText ("JQ ONE", 22, 12, 180, 34, juce::Justification::centredLeft);
    g.setColour (juce::Colours::lightgrey);
    g.setFont (11.0f);
    g.drawText ("AUDIO TREE  |  PARAMETRIC EQUALIZER", 24, 44, 300, 18, juce::Justification::centredLeft);
}

void JQOneAudioProcessorEditor::resized()
{
    if (controls != nullptr)
        controls->setBounds (12, 76, getWidth() - 24, getHeight() - 88);
}
