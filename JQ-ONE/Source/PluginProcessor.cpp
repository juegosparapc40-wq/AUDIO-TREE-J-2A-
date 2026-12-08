#include "PluginProcessor.h"
#include "PluginEditor.h"
namespace { juce::String pid(int b,const juce::String& s){return "B"+juce::String(b+1)+"_"+s;} }
JQOneAudioProcessor::JQOneAudioProcessor():AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)),parameters(*this,nullptr,"JQONE_STATE",createParameterLayout()){}
juce::AudioProcessorValueTreeState::ParameterLayout JQOneAudioProcessor::createParameterLayout(){
 juce::AudioProcessorValueTreeState::ParameterLayout l; juce::StringArray shapes{"Bell","Low Cut","High Cut","Low Shelf","High Shelf","Notch","Band Pass"};
 for(int i=0;i<bandCount;++i){auto n=juce::String(i+1);
 l.add(std::make_unique<juce::AudioParameterBool>(pid(i,"ON"),"Band "+n+" On",i<4));
 l.add(std::make_unique<juce::AudioParameterChoice>(pid(i,"TYPE"),"Band "+n+" Shape",shapes,0));
 l.add(std::make_unique<juce::AudioParameterFloat>(pid(i,"FREQ"),"Band "+n+" Frequency",juce::NormalisableRange<float>(20,20000,0.01f,0.25f),100.0f*std::pow(4.0f,(float)i)));
 l.add(std::make_unique<juce::AudioParameterFloat>(pid(i,"GAIN"),"Band "+n+" Gain",juce::NormalisableRange<float>(-18,18,0.01f),0));
 l.add(std::make_unique<juce::AudioParameterFloat>(pid(i,"Q"),"Band "+n+" Q",juce::NormalisableRange<float>(0.1f,10,0.001f,0.5f),0.707f));}
 l.add(std::make_unique<juce::AudioParameterBool>("BYPASS","Global Bypass",false));
 l.add(std::make_unique<juce::AudioParameterFloat>("OUTPUT","Output",juce::NormalisableRange<float>(-24,12,0.01f),0));
 return l;
}
void JQOneAudioProcessor::prepareToPlay(double sr,int block){sampleRate=sr;juce::dsp::ProcessSpec s{sr,(juce::uint32)juce::jmax(1,block),(juce::uint32)getTotalNumOutputChannels()};for(auto& p:filters)for(auto& f:p){f.reset();f.prepare(s);}for(auto& c:cache)c=BandCache{};fifoIndex=0;fifo.fill(0.0f);fftData.fill(0.0f);updateFilters();}
void JQOneAudioProcessor::releaseResources(){for(auto& p:filters)for(auto& f:p)f.reset();}
bool JQOneAudioProcessor::isBusesLayoutSupported(const BusesLayout& b)const{auto o=b.getMainOutputChannelSet();return(o==juce::AudioChannelSet::mono()||o==juce::AudioChannelSet::stereo())&&o==b.getMainInputChannelSet();}
void JQOneAudioProcessor::updateFilters(){
 for(int i=0;i<bandCount;++i){
  float f=juce::jlimit(20.0f,(float)(sampleRate*0.49),parameters.getRawParameterValue(pid(i,"FREQ"))->load());
  float g=parameters.getRawParameterValue(pid(i,"GAIN"))->load();
  float q=parameters.getRawParameterValue(pid(i,"Q"))->load();
  int t=(int)parameters.getRawParameterValue(pid(i,"TYPE"))->load();
  auto& last=cache[(size_t)i];
  if(f==last.frequency&&g==last.gain&&q==last.q&&t==last.type) continue;
  auto gf=juce::Decibels::decibelsToGain(g);
  juce::dsp::IIR::Coefficients<float>::Ptr c;
  switch(t){
   case LowCut:c=juce::dsp::IIR::Coefficients<float>::makeHighPass(sampleRate,f,q);break;
   case HighCut:c=juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate,f,q);break;
   case LowShelf:c=juce::dsp::IIR::Coefficients<float>::makeLowShelf(sampleRate,f,q,gf);break;
   case HighShelf:c=juce::dsp::IIR::Coefficients<float>::makeHighShelf(sampleRate,f,q,gf);break;
   case Notch:c=juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate,f,q,juce::Decibels::decibelsToGain(-24.0f));break;
   case BandPass:c=juce::dsp::IIR::Coefficients<float>::makeBandPass(sampleRate,f,q);break;
   default:c=juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate,f,q,gf);break;
  }
  for(auto& filter:filters[(size_t)i]) filter.coefficients=c;
  last.frequency=f;last.gain=g;last.q=q;last.type=t;
 }
}
void JQOneAudioProcessor::pushSample(float x){if(fifoIndex==2048){analyse();fifoIndex=0;}fifo[(size_t)fifoIndex++]=x;}
void JQOneAudioProcessor::analyse(){fftData.fill(0);std::copy(fifo.begin(),fifo.end(),fftData.begin());window.multiplyWithWindowingTable(fftData.data(),2048);fft.performFrequencyOnlyForwardTransform(fftData.data());for(int i=0;i<512;++i){float db=juce::Decibels::gainToDecibels(fftData[(size_t)i]/1024.0f,-90.0f);spectrum[(size_t)i].store(juce::jlimit(0.0f,1.0f,(db+90.0f)/90.0f));}}
void JQOneAudioProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&){juce::ScopedNoDenormals nd;int ch=juce::jmin(2,b.getNumChannels());
 if(parameters.getRawParameterValue("BYPASS")->load()<0.5f){updateFilters();for(int i=0;i<bandCount;++i)if(parameters.getRawParameterValue(pid(i,"ON"))->load()>0.5f)for(int c=0;c<ch;++c)for(int n=0;n<b.getNumSamples();++n)b.setSample(c,n,filters[(size_t)i][(size_t)c].processSample(b.getSample(c,n)));b.applyGain(juce::Decibels::decibelsToGain(parameters.getRawParameterValue("OUTPUT")->load()));}
 for(int n=0;n<b.getNumSamples();++n){float x=0;for(int c=0;c<ch;++c)x+=b.getReadPointer(c)[n];pushSample(x/(float)juce::jmax(1,ch));}}
juce::AudioProcessorEditor* JQOneAudioProcessor::createEditor(){return new JQOneAudioProcessorEditor(*this);}
void JQOneAudioProcessor::getStateInformation(juce::MemoryBlock& d){auto s=parameters.copyState();std::unique_ptr<juce::XmlElement>x(s.createXml());copyXmlToBinary(*x,d);}
void JQOneAudioProcessor::setStateInformation(const void* d,int n){std::unique_ptr<juce::XmlElement>x(getXmlFromBinary(d,n));if(x&&x->hasTagName(parameters.state.getType()))parameters.replaceState(juce::ValueTree::fromXml(*x));}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new JQOneAudioProcessor();}