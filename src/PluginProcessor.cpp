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
    // TEMPORARY hardcoded test values — replace with APVTS-driven parameters
    // once the parameter layout is in place.

    // Compress: -18dB threshold, 4:1 ratio, fairly fast attack/release,
    // no makeup gain yet so the effect is audible as gain reduction rather
    // than being masked by makeup.
    testBand.setCompressParameters (-18.0f, 4.0f, 10.0f, 100.0f, 0.0f);

    // Boost: -40dB threshold, 3:1 ratio, slower attack/release than the
    // compress stage (boost reacting to quiet/sustained content benefits
    // from smoother ballistics than fast transient-catching compression).
    // No makeup gain here either, so the audible effect is purely the boost.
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

    // TEMPORARY: split -> sum, no compression yet. This validates the
    // crossover itself: with all 3 bands passed straight through unmodified,
    // the summed output should be indistinguishable from the dry input
    // (flat magnitude, no phase artifacts at the crossover points) if the
    // Linkwitz-Riley filters are configured correctly.
    juce::dsp::AudioBlock<float> inputBlock (buffer);

    auto lowBlock  = juce::dsp::AudioBlock<float> (lowBuffer).getSubBlock (0, (size_t) buffer.getNumSamples());
    auto midBlock  = juce::dsp::AudioBlock<float> (midBuffer).getSubBlock (0, (size_t) buffer.getNumSamples());
    auto highBlock = juce::dsp::AudioBlock<float> (highBuffer).getSubBlock (0, (size_t) buffer.getNumSamples());

    splitter.process (inputBlock, lowBlock, midBlock, highBlock);

    // No per-band processing yet — next step replaces this straight sum
    // with 3 real BandCompressors sitting between split and sum.
    buffer.clear();
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        buffer.addFrom (ch, 0, lowBuffer,  ch, 0, buffer.getNumSamples());
        buffer.addFrom (ch, 0, midBuffer,  ch, 0, buffer.getNumSamples());
        buffer.addFrom (ch, 0, highBuffer, ch, 0, buffer.getNumSamples());
    }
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