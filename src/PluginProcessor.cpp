#include "PluginProcessor.h"
#include "PluginEditor.h"

BanquiseAudioProcessor::BanquiseAudioProcessor()
     : AudioProcessor (BusesProperties()
                         .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                         .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    // TEMPORARY HARDCODED VALUES FOR TESTING (no gain, only compress/boost)
    for (auto& band : bands)
    {
        // Compress: -18dB threshold, 4:1 ratio, fairly fast attack/release
        band.setCompressParameters (-18.0f, 4.0f, 10.0f, 100.0f, 0.0f);

        // Boost: -40dB threshold, 3:1 ratio, slower attack/release
        band.setBoostParameters (-40.0f, 3.0f, 30.0f, 200.0f, 0.0f);
    }

    // Master: gentler compression, in Post mode
    masterComp.setCompressParameters (-6.0f, 2.0f, 15.0f, 150.0f, 0.0f);
    masterComp.setBoostParameters (-50.0f, 2.0f, 30.0f, 250.0f, 0.0f);
    masterComp.setPrePost (MasterCompressor::PrePost::Post);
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
    return false;
}

bool BanquiseAudioProcessor::producesMidi() const
{
    return false;
}

bool BanquiseAudioProcessor::isMidiEffect() const
{
    return false;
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

    for (auto& band : bands)
        band.prepare (spec);

    masterComp.prepare (spec);

    splitter.prepare (spec);

    const auto numChannels = getTotalNumOutputChannels();
    lowBuffer.setSize (numChannels, samplesPerBlock);
    midBuffer.setSize (numChannels, samplesPerBlock);
    highBuffer.setSize (numChannels, samplesPerBlock);
}

void BanquiseAudioProcessor::releaseResources()
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool BanquiseAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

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

    // TEMPORARY : crossover split -> per-band Compress+Boost -> sum,
    // with MasterCompressor applied either before the split or after the
    // sum depending on its PrePost mode.
    juce::dsp::AudioBlock<float> inputBlock (buffer);

    // if Master is on pre-mode : apply compression BEFORE the band splitting
    if (masterComp.getPrePost() == MasterCompressor::PrePost::Pre)
        masterComp.process (inputBlock);

    // Band splitting
    auto lowBlock  = juce::dsp::AudioBlock<float> (lowBuffer).getSubBlock (0, (size_t) buffer.getNumSamples());
    auto midBlock  = juce::dsp::AudioBlock<float> (midBuffer).getSubBlock (0, (size_t) buffer.getNumSamples());
    auto highBlock = juce::dsp::AudioBlock<float> (highBuffer).getSubBlock (0, (size_t) buffer.getNumSamples());

    splitter.process (inputBlock, lowBlock, midBlock, highBlock);

    // Processing the bands
    bands[Low].process (lowBlock);
    bands[Mid].process (midBlock);
    bands[High].process (highBlock);

    buffer.clear();

    // Solo block
    // -1 : no bands soloed
    // 0 : low
    // 1 : mid
    // 2 : high
    if (soloedBand == -1)
    {
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        {
            buffer.addFrom (ch, 0, lowBuffer,  ch, 0, buffer.getNumSamples());
            buffer.addFrom (ch, 0, midBuffer,  ch, 0, buffer.getNumSamples());
            buffer.addFrom (ch, 0, highBuffer, ch, 0, buffer.getNumSamples());
        }
    }
    else
    {
        auto& soloSource = (soloedBand == Low) ? lowBuffer : (soloedBand == Mid) ? midBuffer : highBuffer;

        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.addFrom (ch, 0, soloSource, ch, 0, buffer.getNumSamples());
    }

    // If Master is on post mode : apply compression AFTER the bands are summed back
    if (masterComp.getPrePost() == MasterCompressor::PrePost::Post)
        masterComp.process (inputBlock);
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