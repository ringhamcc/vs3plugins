#pragma once

#include "PluginProcessor.h"

class ExampleGainEditor : public juce::AudioProcessorEditor
{
public:
    explicit ExampleGainEditor(ExampleGainProcessor&);
    ~ExampleGainEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    ExampleGainProcessor& processorRef;

    juce::Slider gainSlider;
    juce::Label gainLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ExampleGainEditor)
};
