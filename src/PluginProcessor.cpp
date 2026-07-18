#include "PluginProcessor.h"
#include "PluginEditor.h"

BanquiseAudioProcessor::BanquiseAudioProcessor()
     : AudioProcessor (BusesProperties()
                       #if ! JucePlugin_IsMidiEffect
                        #if ! JucePlugin_IsSynth
                         .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        #endif
                         .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                       #endif
                         )
{
    // TEMPORARY hardcoded test values — replace with APVTS-driven parameters once the parameter layout is in place.

    // Compress: -18dB threshold, 4:1 ratio, fairly fast attack/release
    testBand.setCompressParameters (-18.0f, 4.0f, 10.0f, 100.0f, 0.0f);

    // Boost: -40dB threshold, 3:1 ratio, slower attack/release
    testBand.setBoostParameters (-40.0f, 3.0f, 30.0f, 200.0f, 0.0f);
}

BanquiseAudioProcessor::~BanquiseAudioProcessor()
{
}

const juce::String BanquiseAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool BanquiseAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool BanquiseAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool BanquiseAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double BanquiseAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int BanquiseAudioProcessor::getNumPrograms()
{
    return 1;
}

int BanquiseAudioProcessor::getCurrentProgram()
{
    return 0;
}

void BanquiseAudioProcessor::setCurrentProgram (int)
{
}

const juce::String BanquiseAudioProcessor::getProgramName (int)
{
    return {};
}

void BanquiseAudioProcessor::changeProgramName (int, const juce::String&)
{
}

void BanquiseAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32) samplesPerBlock;
    spec.numChannels = (juce::uint32) getTotalNumOutputChannels();

    testBand.prepare (spec);
}

void BanquiseAudioProcessor::releaseResources()
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool BanquiseAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif
   #endif

    return true;
}
#endif

void BanquiseAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // TEMPORARY: full-range, no crossover split yet. Runs Compress then
    // Boost (BandCompressor's internal order) on the whole signal, to
    // verify both directions behave correctly before wiring the band
    // split / master stage / solo logic.
    juce::dsp::AudioBlock<float> block (buffer);
    testBand.process (block);
}

bool BanquiseAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* BanquiseAudioProcessor::createEditor()
{
    return new BanquiseAudioProcessorEditor (*this);
}

void BanquiseAudioProcessor::getStateInformation (juce::MemoryBlock&)
{
    // TODO: serialize APVTS state once parameters exist.
}

void BanquiseAudioProcessor::setStateInformation (const void*, int)
{
    // TODO: restore APVTS state once parameters exist.
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BanquiseAudioProcessor();
}