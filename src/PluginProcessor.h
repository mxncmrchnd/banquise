#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "DSP/BandCompressor.h"
#include "DSP/ThreeBandSplitter.h"
#include "DSP/MasterCompressor.h"
#include "ParameterLayout.h"
#include "Parameters.h"

class BanquiseAudioProcessor : public juce::AudioProcessor
{
public:
    BanquiseAudioProcessor();
    ~BanquiseAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

#ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported(const BusesLayout &layouts) const override;
#endif

    void processBlock(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;

    juce::AudioProcessorEditor *createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String &newName) override;

    void getStateInformation(juce::MemoryBlock &destData) override;
    void setStateInformation(const void *data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts{*this, nullptr, "PARAMETERS", ParameterLayout::create()};

    enum Band
    {
        Low = 0,
        Mid = 1,
        High = 2
    };
    std::array<BandCompressor, 3> bands;
    MasterCompressor masterComp;

private:
    ThreeBandSplitter splitter;
    juce::AudioBuffer<float> lowBuffer, midBuffer, highBuffer, dryBuffer;

    int soloedBand = -1;

    // Solo and pre/post changes are faded so they don't click: solo through
    // the band mix gains, pre/post by dipping the output around the switch.
    std::array<juce::SmoothedValue<float>, 3> bandMixGains;
    juce::SmoothedValue<float> prePostFade;
    MasterCompressor::PrePost requestedPrePost = MasterCompressor::PrePost::Post;
    juce::SmoothedValue<float> wetAmount;
    static constexpr double switchFadeSeconds = 0.01;

    // Solo is for listening to one processed band, so it leaves the dry signal out.
    float getTargetWetAmount() const { return soloedBand == -1 ? mixParam->load() * 0.01f : 1.0f; }

    bool isBandAudible(int band) const { return soloedBand == -1 || soloedBand == band; }

    void updateParametersFromState();

    struct StageParamPointers
    {
        std::atomic<float> *threshold = nullptr;
        std::atomic<float> *ratio = nullptr;
        std::atomic<float> *attack = nullptr;
        std::atomic<float> *release = nullptr;

        DynamicsStage::Params load() const
        {
            return {threshold->load(), ratio->load(), attack->load(), release->load()};
        }
    };

    struct BandParamPointers
    {
        StageParamPointers compress;
        StageParamPointers boost;
        std::atomic<float> *boostRange = nullptr;
        std::atomic<float> *gain = nullptr;
    };

    std::array<BandParamPointers, 3> bandParamPointers;
    BandParamPointers masterParamPointers;

    std::atomic<float> *mixParam = nullptr;
    std::atomic<float> *soloParam = nullptr;
    std::atomic<float> *masterPrePostParam = nullptr;
    std::atomic<float> *crossoverLowMidParam = nullptr;
    std::atomic<float> *crossoverMidHighParam = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BanquiseAudioProcessor)
};