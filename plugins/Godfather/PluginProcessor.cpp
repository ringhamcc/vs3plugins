#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

GodfatherProcessor::GodfatherProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, juce::Identifier("Godfather"),
                 {
                     std::make_unique<juce::AudioParameterChoice>(
                         juce::ParameterID{"type", 1},
                         "Type",
                         juce::StringArray{"Tape", "Tube", "Hard", "Soft"},
                         0),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"drive", 1},
                         "Drive",
                         juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                         0.5f),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"mix", 1},
                         "Mix",
                         juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                         1.0f),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"tone", 1},
                         "Tone",
                         juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                         0.5f),
                     std::make_unique<juce::AudioParameterFloat>(
                         juce::ParameterID{"output", 1},
                         "Output",
                         juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                         0.5f)
                 })
{
    typeParameter = parameters.getRawParameterValue("type");
    driveParameter = parameters.getRawParameterValue("drive");
    mixParameter = parameters.getRawParameterValue("mix");
    toneParameter = parameters.getRawParameterValue("tone");
    outputParameter = parameters.getRawParameterValue("output");
}

GodfatherProcessor::~GodfatherProcessor()
{
}

const juce::String GodfatherProcessor::getName() const
{
    return JucePlugin_Name;
}

bool GodfatherProcessor::acceptsMidi() const
{
    return false;
}

bool GodfatherProcessor::producesMidi() const
{
    return false;
}

bool GodfatherProcessor::isMidiEffect() const
{
    return false;
}

double GodfatherProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int GodfatherProcessor::getNumPrograms()
{
    return 1;
}

int GodfatherProcessor::getCurrentProgram()
{
    return 0;
}

void GodfatherProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String GodfatherProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void GodfatherProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void GodfatherProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);
    currentSampleRate = sampleRate;
    toneFilterState[0] = 0.0f;
    toneFilterState[1] = 0.0f;
}

void GodfatherProcessor::releaseResources()
{
}

bool GodfatherProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono() &&
        layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

float GodfatherProcessor::processSaturation(float sample, float drive, SaturationType type)
{
    // Scale drive to useful range (1.0 to 10.0)
    float scaledDrive = 1.0f + drive * 9.0f;
    float driven = sample * scaledDrive;

    switch (type)
    {
        case SaturationType::Tape:
            // Tape warmth: soft saturation with slight compression character
            return std::tanh(driven) * (1.0f + 0.2f * std::abs(sample));

        case SaturationType::Tube:
            // Tube: asymmetric clipping with even harmonics
            if (driven >= 0.0f)
                return 1.0f - std::exp(-driven);
            else
                return -1.0f + std::exp(driven);

        case SaturationType::Hard:
            // Hard clipper: aggressive digital clipping
            return std::clamp(driven, -1.0f, 1.0f);

        case SaturationType::Soft:
        default:
            // Soft clip: clean tanh saturation
            return std::tanh(driven);
    }
}

float GodfatherProcessor::processToneFilter(float sample, float tone, int channel)
{
    // Simple tilt EQ using one-pole lowpass
    // tone = 0.0 -> dark (lowpass), tone = 1.0 -> bright (highpass blend)
    float cutoffHz = 800.0f + tone * 4000.0f;
    float rc = 1.0f / (2.0f * juce::MathConstants<float>::pi * cutoffHz);
    float dt = 1.0f / static_cast<float>(currentSampleRate);
    float alpha = dt / (rc + dt);

    // Lowpass filter
    toneFilterState[channel] = toneFilterState[channel] + alpha * (sample - toneFilterState[channel]);
    float lowpass = toneFilterState[channel];
    float highpass = sample - lowpass;

    // Blend based on tone (0.5 = neutral, <0.5 = more lows, >0.5 = more highs)
    float lowGain = 1.0f - tone;
    float highGain = tone;

    return lowpass * lowGain + highpass * highGain + sample * 0.5f;
}

void GodfatherProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                        juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);

    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    auto type = static_cast<SaturationType>(static_cast<int>(typeParameter->load()));
    float drive = driveParameter->load();
    float mix = mixParameter->load();
    float tone = toneParameter->load();
    float output = outputParameter->load() * 2.0f; // 0-2 range for output

    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer(channel);

        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            float dry = channelData[sample];

            // Apply saturation
            float saturated = processSaturation(dry, drive, type);

            // Apply tone control
            float toned = processToneFilter(saturated, tone, channel);

            // Mix dry/wet
            float mixed = dry * (1.0f - mix) + toned * mix;

            // Apply output level
            channelData[sample] = mixed * output;
        }
    }
}

bool GodfatherProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* GodfatherProcessor::createEditor()
{
    return new GodfatherEditor(*this);
}

void GodfatherProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void GodfatherProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GodfatherProcessor();
}
