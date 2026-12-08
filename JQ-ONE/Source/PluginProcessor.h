#pragma once
#include <JuceHeader.h>
#include <array>
#include <atomic>
class JQOneAudioProcessor final : public juce::AudioProcessor {
public:
 static constexpr int bandCount=8;
 enum FilterType { Bell=0, LowCut, HighCut, LowShelf, HighShelf, Notch, BandPass };
 JQOneAudioProcessor(); ~JQOneAudioProcessor() override=default;
 void prepareToPlay(double,int) override; void releaseResources() override;
 bool isBusesLayoutSupported(const BusesLayout&) const override;
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
 juce::AudioProcessorEditor* createEditor() override; bool hasEditor() const override{return true;}
 const juce::String getName() const override{return "JQ ONE";}
 bool acceptsMidi() const override{return false;} bool producesMidi() const override{return false;}
 bool isMidiEffect() const override{return false;} double getTailLengthSeconds() const override{return 0.0;}
 int getNumPrograms() override{return 1;} int getCurrentProgram() override{return 0;}
 void setCurrentProgram(int) override{} const juce::String getProgramName(int) override{return {};}
 void changeProgramName(int,const juce::String&) override{}
 void getStateInformation(juce::MemoryBlock&) override; void setStateInformation(const void*,int) override;
 juce::AudioProcessorValueTreeState parameters;
 float getSpectrumValue(int i) const noexcept{return spectrum[(size_t)juce::jlimit(0,511,i)].load();}
private:
 using Pair=std::array<juce::dsp::IIR::Filter<float>,2>;
 struct BandCache { float frequency=-1.0f, gain=999.0f, q=-1.0f; int type=-1; };\n std::array<Pair,bandCount> filters; std::array<BandCache,bandCount> cache{}; std::array<std::atomic<float>,512> spectrum{};
 juce::dsp::FFT fft{11}; juce::dsp::WindowingFunction<float> window{2048,juce::dsp::WindowingFunction<float>::hann};
 std::array<float,2048> fifo{}; std::array<float,4096> fftData{}; int fifoIndex=0; double sampleRate=44100.0;
 void updateFilters(); void pushSample(float); void analyse();
 static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(JQOneAudioProcessor)
};