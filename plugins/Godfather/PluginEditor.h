#pragma once

#include "PluginProcessor.h"

class GodfatherEditor : public juce::AudioProcessorEditor
{
public:
    explicit GodfatherEditor(GodfatherProcessor&);
    ~GodfatherEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    GodfatherProcessor& processorRef;

    juce::ComboBox typeSelector;
    juce::Label typeLabel;

    juce::Slider driveSlider;
    juce::Label driveLabel;

    juce::Slider mixSlider;
    juce::Label mixLabel;

    juce::Slider toneSlider;
    juce::Label toneLabel;

    juce::Slider outputSlider;
    juce::Label outputLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> typeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> driveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> toneAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outputAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GodfatherEditor)
};
