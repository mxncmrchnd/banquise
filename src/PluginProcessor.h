#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "DSP/BandCompressor.h"
#include "DSP/ThreeBandSplitter.h"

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

    // TEMPORARY: exposed for quick manual testing before APVTS/GUI exist.
    // Index via the Band enum below. 0=Low, 1=Mid, 2=High.
    enum Band { Low = 0, Mid = 1, High = 2 };
    std::array<BandCompressor, 3> bands;

    // -1 = no solo (all bands audible); 0/1/2 = only that band audible.
    int soloedBand = -1;

private:
    ThreeBandSplitter splitter;
    juce::AudioBuffer<float> lowBuffer, midBuffer, highBuffer;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BanquiseAudioProcessor)
};