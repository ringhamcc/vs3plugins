#include "PluginProcessor.h"
#include "PluginEditor.h"

ExampleGainProcessor::ExampleGainProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, juce::Identifier("ExampleGain"),
                 {std::make_unique<juce::AudioParameterFloat>(
                     juce::ParameterID{"gain", 1},
                     "Gain",
                     juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
                     0.5f)})
{
    gainParameter = parameters.getRawParameterValue("gain");
}

ExampleGainProcessor::~ExampleGainProcessor()
{
}

const juce::String ExampleGainProcessor::getName() const
{
    return JucePlugin_Name;
}

bool ExampleGainProcessor::acceptsMidi() const
{
    return false;
}

bool ExampleGainProcessor::producesMidi() const
{
    return false;
}

bool ExampleGainProcessor::isMidiEffect() const
{
    return false;
}

double ExampleGainProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int ExampleGainProcessor::getNumPrograms()
{
    return 1;
}

int ExampleGainProcessor::getCurrentProgram()
{
    return 0;
}

void ExampleGainProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String ExampleGainProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void ExampleGainProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void ExampleGainProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(sampleRate, samplesPerBlock);
}

void ExampleGainProcessor::releaseResources()
{
}

bool ExampleGainProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono() &&
        layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

void ExampleGainProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                         juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);

    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    float gain = gainParameter->load();

    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer(channel);

        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            channelData[sample] *= gain;
        }
    }
}

bool ExampleGainProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* ExampleGainProcessor::createEditor()
{
    return new ExampleGainEditor(*this);
}

void ExampleGainProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void ExampleGainProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ExampleGainProcessor();
}
