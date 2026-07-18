#include "PluginProcessor.h"
#include "PluginEditor.h"

BanquiseAudioProcessor::BanquiseAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    for (int band = 0; band < 3; ++band)
    {
        auto &p = bandParamPointers[(size_t)band];

        p.compressThreshold = apvts.getRawParameterValue(ParamIDs::bandParam(band, "compress", "threshold"));
        p.compressRatio = apvts.getRawParameterValue(ParamIDs::bandParam(band, "compress", "ratio"));
        p.compressAttack = apvts.getRawParameterValue(ParamIDs::bandParam(band, "compress", "attack"));
        p.compressRelease = apvts.getRawParameterValue(ParamIDs::bandParam(band, "compress", "release"));
        p.compressGain = apvts.getRawParameterValue(ParamIDs::bandParam(band, "compress", "gain"));

        p.boostThreshold = apvts.getRawParameterValue(ParamIDs::bandParam(band, "boost", "threshold"));
        p.boostRatio = apvts.getRawParameterValue(ParamIDs::bandParam(band, "boost", "ratio"));
        p.boostAttack = apvts.getRawParameterValue(ParamIDs::bandParam(band, "boost", "attack"));
        p.boostRelease = apvts.getRawParameterValue(ParamIDs::bandParam(band, "boost", "release"));
        p.boostGain = apvts.getRawParameterValue(ParamIDs::bandParam(band, "boost", "gain"));
    }

    masterParamPointers.compressThreshold = apvts.getRawParameterValue(ParamIDs::masterParam("compress", "threshold"));
    masterParamPointers.compressRatio = apvts.getRawParameterValue(ParamIDs::masterParam("compress", "ratio"));
    masterParamPointers.compressAttack = apvts.getRawParameterValue(ParamIDs::masterParam("compress", "attack"));
    masterParamPointers.compressRelease = apvts.getRawParameterValue(ParamIDs::masterParam("compress", "release"));
    masterParamPointers.compressGain = apvts.getRawParameterValue(ParamIDs::masterParam("compress", "gain"));

    masterParamPointers.boostThreshold = apvts.getRawParameterValue(ParamIDs::masterParam("boost", "threshold"));
    masterParamPointers.boostRatio = apvts.getRawParameterValue(ParamIDs::masterParam("boost", "ratio"));
    masterParamPointers.boostAttack = apvts.getRawParameterValue(ParamIDs::masterParam("boost", "attack"));
    masterParamPointers.boostRelease = apvts.getRawParameterValue(ParamIDs::masterParam("boost", "release"));
    masterParamPointers.boostGain = apvts.getRawParameterValue(ParamIDs::masterParam("boost", "gain"));

    soloParam = apvts.getRawParameterValue(ParamIDs::solo);
    masterPrePostParam = apvts.getRawParameterValue(ParamIDs::masterPrePost);
    crossoverLowMidParam = apvts.getRawParameterValue(ParamIDs::crossoverLowMid);
    crossoverMidHighParam = apvts.getRawParameterValue(ParamIDs::crossoverMidHigh);

    updateParametersFromState(); // push the parameter defaults into the DSP right away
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

void BanquiseAudioProcessor::setCurrentProgram(int)
{
}

const juce::String BanquiseAudioProcessor::getProgramName(int)
{
    return {};
}

void BanquiseAudioProcessor::changeProgramName(int, const juce::String &)
{
}

void BanquiseAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32)samplesPerBlock;
    spec.numChannels = (juce::uint32)getTotalNumOutputChannels();

    for (auto &band : bands)
        band.prepare(spec);

    masterComp.prepare(spec);

    splitter.prepare(spec);

    const auto numChannels = getTotalNumOutputChannels();
    lowBuffer.setSize(numChannels, samplesPerBlock);
    midBuffer.setSize(numChannels, samplesPerBlock);
    highBuffer.setSize(numChannels, samplesPerBlock);
}

void BanquiseAudioProcessor::releaseResources()
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool BanquiseAudioProcessor::isBusesLayoutSupported(const BusesLayout &layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono() && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}
#endif

void BanquiseAudioProcessor::updateParametersFromState()
{
    for (int band = 0; band < 3; ++band)
    {
        auto &p = bandParamPointers[(size_t)band];

        bands[(size_t)band].setCompressParameters(p.compressThreshold->load(), p.compressRatio->load(),
                                                  p.compressAttack->load(), p.compressRelease->load(),
                                                  p.compressGain->load());

        bands[(size_t)band].setBoostParameters(p.boostThreshold->load(), p.boostRatio->load(),
                                               p.boostAttack->load(), p.boostRelease->load(),
                                               p.boostGain->load());
    }

    masterComp.setCompressParameters(masterParamPointers.compressThreshold->load(), masterParamPointers.compressRatio->load(),
                                     masterParamPointers.compressAttack->load(), masterParamPointers.compressRelease->load(),
                                     masterParamPointers.compressGain->load());

    masterComp.setBoostParameters(masterParamPointers.boostThreshold->load(), masterParamPointers.boostRatio->load(),
                                  masterParamPointers.boostAttack->load(), masterParamPointers.boostRelease->load(),
                                  masterParamPointers.boostGain->load());

    // Choice params: index 0 = "Pre", 1 = "Post".
    const int prePostIndex = (int)masterPrePostParam->load();
    masterComp.setPrePost(prePostIndex == 0 ? MasterCompressor::PrePost::Pre : MasterCompressor::PrePost::Post);

    // Choice params: index 0 = "None", 1/2/3 = Low/Mid/High -> map to -1/0/1/2.
    const int soloIndex = (int)soloParam->load();
    soloedBand = soloIndex - 1;

    splitter.setCrossoverFrequencies(crossoverLowMidParam->load(), crossoverMidHighParam->load());
}

void BanquiseAudioProcessor::processBlock(juce::AudioBuffer<float> &buffer, juce::MidiBuffer &)
{
    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    updateParametersFromState();

    juce::dsp::AudioBlock<float> inputBlock(buffer);

    if (masterComp.getPrePost() == MasterCompressor::PrePost::Pre)
        masterComp.process(inputBlock);

    auto lowBlock = juce::dsp::AudioBlock<float>(lowBuffer).getSubBlock(0, (size_t)buffer.getNumSamples());
    auto midBlock = juce::dsp::AudioBlock<float>(midBuffer).getSubBlock(0, (size_t)buffer.getNumSamples());
    auto highBlock = juce::dsp::AudioBlock<float>(highBuffer).getSubBlock(0, (size_t)buffer.getNumSamples());

    splitter.process(inputBlock, lowBlock, midBlock, highBlock);

    bands[Low].process(lowBlock);
    bands[Mid].process(midBlock);
    bands[High].process(highBlock);

    buffer.clear();

    // Exclusive solo: if a band is soloed, only its signal reaches the sum.
    // Otherwise all 3 bands contribute normally.
    if (soloedBand == -1)
    {
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        {
            buffer.addFrom(ch, 0, lowBuffer, ch, 0, buffer.getNumSamples());
            buffer.addFrom(ch, 0, midBuffer, ch, 0, buffer.getNumSamples());
            buffer.addFrom(ch, 0, highBuffer, ch, 0, buffer.getNumSamples());
        }
    }
    else
    {
        auto &soloSource = (soloedBand == Low) ? lowBuffer : (soloedBand == Mid) ? midBuffer
                                                                                 : highBuffer;

        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.addFrom(ch, 0, soloSource, ch, 0, buffer.getNumSamples());
    }

    if (masterComp.getPrePost() == MasterCompressor::PrePost::Post)
        masterComp.process(inputBlock); // inputBlock aliases buffer, now holds the summed result
}

bool BanquiseAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor *BanquiseAudioProcessor::createEditor()
{
    return new BanquiseAudioProcessorEditor(*this);
}

void BanquiseAudioProcessor::getStateInformation(juce::MemoryBlock &destData)
{
    if (auto state = apvts.copyState(); auto xml = state.createXml())
        copyXmlToBinary(*xml, destData);
}

void BanquiseAudioProcessor::setStateInformation(const void *data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter()
{
    return new BanquiseAudioProcessor();
}