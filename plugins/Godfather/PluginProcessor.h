#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class GodfatherProcessor : public juce::AudioProcessor
{
public:
    GodfatherProcessor();
    ~GodfatherProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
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
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getParameters() { return parameters; }

    enum class SaturationType
    {
        Tape = 0,
        Tube,
        Hard,
        Soft
    };

private:
    float processSaturation(float sample, float drive, SaturationType type);
    float processToneFilter(float sample, float tone, int channel);

    juce::AudioProcessorValueTreeState parameters;

    std::atomic<float>* typeParameter = nullptr;
    std::atomic<float>* driveParameter = nullptr;
    std::atomic<float>* mixParameter = nullptr;
    std::atomic<float>* toneParameter = nullptr;
    std::atomic<float>* outputParameter = nullptr;

    // Simple one-pole filter state for tone control
    float toneFilterState[2] = {0.0f, 0.0f};
    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GodfatherProcessor)
};
