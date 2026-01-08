#include "PluginEditor.h"

ExampleGainEditor::ExampleGainEditor(ExampleGainProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    gainSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    gainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(gainSlider);

    gainLabel.setText("Gain", juce::dontSendNotification);
    gainLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(gainLabel);

    gainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processorRef.getParameters(), "gain", gainSlider);

    setSize(200, 200);
}

ExampleGainEditor::~ExampleGainEditor()
{
}

void ExampleGainEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkgrey);
}

void ExampleGainEditor::resized()
{
    auto bounds = getLocalBounds().reduced(20);

    gainLabel.setBounds(bounds.removeFromTop(20));
    gainSlider.setBounds(bounds);
}
