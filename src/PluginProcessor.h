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

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts { *this, nullptr, "PARAMETERS", ParameterLayout::create() };

    enum Band { Low = 0, Mid = 1, High = 2 };
    std::array<BandCompressor, 3> bands;
    MasterCompressor masterComp;

private:
    ThreeBandSplitter splitter;
    juce::AudioBuffer<float> lowBuffer, midBuffer, highBuffer;

    // -1 : no solo
    // 0 : low
    // 1 : mid
    // 2 : high
    int soloedBand = -1;

    // Pulls the current value of every raw parameter out of apvts and pushes
    // it into the DSP objects. Called once at the top of every processBlock.
    // Simple and always-correct approach: some redundant recomputation when
    // a parameter hasn't actually changed since last block, but avoids any
    // thread-safety subtlety around callback-based parameter updates, which
    // is a reasonable trade for a project this size.
    void updateParametersFromState();

    // Cached raw parameter pointers, fetched once in the constructor rather than via string lookup every block.
    struct BandParamPointers
    {
        std::atomic<float>* compressThreshold = nullptr;
        std::atomic<float>* compressRatio = nullptr;
        std::atomic<float>* compressAttack = nullptr;
        std::atomic<float>* compressRelease = nullptr;
        std::atomic<float>* compressGain = nullptr;

        std::atomic<float>* boostThreshold = nullptr;
        std::atomic<float>* boostRatio = nullptr;
        std::atomic<float>* boostAttack = nullptr;
        std::atomic<float>* boostRelease = nullptr;
        std::atomic<float>* boostGain = nullptr;
    };

    std::array<BandParamPointers, 3> bandParamPointers;
    BandParamPointers masterParamPointers;

    std::atomic<float>* soloParam = nullptr;
    std::atomic<float>* masterPrePostParam = nullptr;
    std::atomic<float>* crossoverLowMidParam = nullptr;
    std::atomic<float>* crossoverMidHighParam = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BanquiseAudioProcessor)
};