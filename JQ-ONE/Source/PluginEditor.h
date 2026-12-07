#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
class JQOneAudioProcessorEditor final:public juce::AudioProcessorEditor,private juce::Timer{
public:explicit JQOneAudioProcessorEditor(JQOneAudioProcessor&);void paint(juce::Graphics&)override;void resized()override;
private:class Graph;void timerCallback()override;void selectBand(int);
 JQOneAudioProcessor& proc;std::unique_ptr<Graph> graph;juce::ComboBox type;
 juce::Slider freq,gain,q,out;juce::ToggleButton on{"Band On"},bypass{"Bypass"};
 juce::Label title,fl,gl,ql,ol;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> ta;
 std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>,3> sa;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> ba,bya;
 std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> oa;int selected=0;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(JQOneAudioProcessorEditor)
};