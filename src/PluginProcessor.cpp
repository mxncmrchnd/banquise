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

        p.compress.threshold = apvts.getRawParameterValue(ParamIDs::bandParam(band, "compress", "threshold"));
        p.compress.ratio = apvts.getRawParameterValue(ParamIDs::bandParam(band, "compress", "ratio"));
        p.compress.attack = apvts.getRawParameterValue(ParamIDs::bandParam(band, "compress", "attack"));
        p.compress.release = apvts.getRawParameterValue(ParamIDs::bandParam(band, "compress", "release"));

        p.boost.threshold = apvts.getRawParameterValue(ParamIDs::bandParam(band, "boost", "threshold"));
        p.boost.ratio = apvts.getRawParameterValue(ParamIDs::bandParam(band, "boost", "ratio"));
        p.boost.attack = apvts.getRawParameterValue(ParamIDs::bandParam(band, "boost", "attack"));
        p.boost.release = apvts.getRawParameterValue(ParamIDs::bandParam(band, "boost", "release"));

        p.boostRange = apvts.getRawParameterValue(ParamIDs::bandBoostRangeParam(band));
        p.gain = apvts.getRawParameterValue(ParamIDs::bandGainParam(band));
    }

    masterParamPointers.compress.threshold = apvts.getRawParameterValue(ParamIDs::masterParam("compress", "threshold"));
    masterParamPointers.compress.ratio = apvts.getRawParameterValue(ParamIDs::masterParam("compress", "ratio"));
    masterParamPointers.compress.attack = apvts.getRawParameterValue(ParamIDs::masterParam("compress", "attack"));
    masterParamPointers.compress.release = apvts.getRawParameterValue(ParamIDs::masterParam("compress", "release"));

    masterParamPointers.boost.threshold = apvts.getRawParameterValue(ParamIDs::masterParam("boost", "threshold"));
    masterParamPointers.boost.ratio = apvts.getRawParameterValue(ParamIDs::masterParam("boost", "ratio"));
    masterParamPointers.boost.attack = apvts.getRawParameterValue(ParamIDs::masterParam("boost", "attack"));
    masterParamPointers.boost.release = apvts.getRawParameterValue(ParamIDs::masterParam("boost", "release"));

    masterParamPointers.boostRange = apvts.getRawParameterValue(ParamIDs::masterBoostRange);
    masterParamPointers.gain = apvts.getRawParameterValue(ParamIDs::masterGain);

    mixParam = apvts.getRawParameterValue(ParamIDs::mix);
    soloParam = apvts.getRawParameterValue(ParamIDs::solo);
    masterPrePostParam = apvts.getRawParameterValue(ParamIDs::masterPrePost);
    crossoverLowMidParam = apvts.getRawParameterValue(ParamIDs::crossoverLowMid);
    crossoverMidHighParam = apvts.getRawParameterValue(ParamIDs::crossoverMidHigh);

    updateParametersFromState();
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
    updateParametersFromState();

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
    dryBuffer.setSize(numChannels, samplesPerBlock);

    for (int band = 0; band < 3; ++band)
    {
        auto &gain = bandMixGains[(size_t)band];
        gain.reset(sampleRate, switchFadeSeconds);
        gain.setCurrentAndTargetValue(isBandAudible(band) ? 1.0f : 0.0f);
    }

    masterComp.setPrePost(requestedPrePost);
    prePostFade.reset(sampleRate, switchFadeSeconds);
    prePostFade.setCurrentAndTargetValue(1.0f);

    wetAmount.reset(sampleRate, switchFadeSeconds);
    wetAmount.setCurrentAndTargetValue(getTargetWetAmount());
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

        bands[(size_t)band].setParameters(p.compress.load(), p.boost.load(), p.boostRange->load());
        bands[(size_t)band].setGainDb(p.gain->load());
    }

    masterComp.setParameters(masterParamPointers.compress.load(), masterParamPointers.boost.load(),
                             masterParamPointers.boostRange->load());
    masterComp.setGainDb(masterParamPointers.gain->load());

    // Choice params: index 0 = "Pre", 1 = "Post".
    const int prePostIndex = (int)masterPrePostParam->load();
    requestedPrePost = prePostIndex == 0 ? MasterCompressor::PrePost::Pre : MasterCompressor::PrePost::Post;

    // Choice params: index 0 = "None", 1/2/3 = Low/Mid/High -> map to -1/0/1/2.
    const int soloIndex = (int)soloParam->load();
    soloedBand = soloIndex - 1;

    splitter.setFrequencies(crossoverLowMidParam->load(), crossoverMidHighParam->load());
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

    auto dryBlock = juce::dsp::AudioBlock<float>(dryBuffer).getSubBlock(0, (size_t)buffer.getNumSamples());
    dryBlock.copyFrom(inputBlock);

    // Pre/post: fade out, switch once silent, fade back in
    if (requestedPrePost != masterComp.getPrePost() && prePostFade.getCurrentValue() <= 0.0f)
        masterComp.setPrePost(requestedPrePost);
    prePostFade.setTargetValue(requestedPrePost == masterComp.getPrePost() ? 1.0f : 0.0f);

    if (masterComp.getPrePost() == MasterCompressor::PrePost::Pre)
        masterComp.process(inputBlock);

    auto lowBlock = juce::dsp::AudioBlock<float>(lowBuffer).getSubBlock(0, (size_t)buffer.getNumSamples());
    auto midBlock = juce::dsp::AudioBlock<float>(midBuffer).getSubBlock(0, (size_t)buffer.getNumSamples());
    auto highBlock = juce::dsp::AudioBlock<float>(highBuffer).getSubBlock(0, (size_t)buffer.getNumSamples());

    splitter.process(inputBlock, lowBlock, midBlock, highBlock, dryBlock);

    bands[Low].process(lowBlock);
    bands[Mid].process(midBlock);
    bands[High].process(highBlock);

    buffer.clear();

    // Sum the bands (exclusive solo)
    const std::array<juce::AudioBuffer<float> *, 3> bandBuffers{&lowBuffer, &midBuffer, &highBuffer};

    for (int band = 0; band < 3; ++band)
    {
        auto &gain = bandMixGains[(size_t)band];
        gain.setTargetValue(isBandAudible(band) ? 1.0f : 0.0f);
        gain.applyGain(*bandBuffers[(size_t)band], buffer.getNumSamples());

        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.addFrom(ch, 0, *bandBuffers[(size_t)band], ch, 0, buffer.getNumSamples());
    }

    if (masterComp.getPrePost() == MasterCompressor::PrePost::Post)
        masterComp.process(inputBlock);

    prePostFade.applyGain(buffer, buffer.getNumSamples());

    // Dry/wet mix
    wetAmount.setTargetValue(getTargetWetAmount());
    if (wetAmount.isSmoothing() || wetAmount.getCurrentValue() < 1.0f)
    {
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            const float wet = wetAmount.getNextValue();
            for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
                buffer.setSample(ch, i, wet * buffer.getSample(ch, i) + (1.0f - wet) * dryBuffer.getSample(ch, i));
        }
    }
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