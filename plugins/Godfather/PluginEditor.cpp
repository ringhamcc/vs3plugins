#include "PluginEditor.h"

GodfatherEditor::GodfatherEditor(GodfatherProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    // Type selector
    typeSelector.addItem("Tape", 1);
    typeSelector.addItem("Tube", 2);
    typeSelector.addItem("Hard", 3);
    typeSelector.addItem("Soft", 4);
    addAndMakeVisible(typeSelector);

    typeLabel.setText("Type", juce::dontSendNotification);
    typeLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(typeLabel);

    // Drive knob
    driveSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    driveSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 18);
    addAndMakeVisible(driveSlider);

    driveLabel.setText("Drive", juce::dontSendNotification);
    driveLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(driveLabel);

    // Mix knob
    mixSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    mixSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 18);
    addAndMakeVisible(mixSlider);

    mixLabel.setText("Mix", juce::dontSendNotification);
    mixLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(mixLabel);

    // Tone knob
    toneSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    toneSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 18);
    addAndMakeVisible(toneSlider);

    toneLabel.setText("Tone", juce::dontSendNotification);
    toneLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(toneLabel);

    // Output knob
    outputSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    outputSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 18);
    addAndMakeVisible(outputSlider);

    outputLabel.setText("Output", juce::dontSendNotification);
    outputLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(outputLabel);

    // Attachments
    typeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        processorRef.getParameters(), "type", typeSelector);
    driveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processorRef.getParameters(), "drive", driveSlider);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processorRef.getParameters(), "mix", mixSlider);
    toneAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processorRef.getParameters(), "tone", toneSlider);
    outputAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processorRef.getParameters(), "output", outputSlider);

    setSize(300, 320);
}

GodfatherEditor::~GodfatherEditor()
{
}

void GodfatherEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff2a2a2a));

    // Title
    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(24.0f).withStyle("Bold"));
    g.drawText("GODFATHER", getLocalBounds().removeFromTop(50), juce::Justification::centred);
}

void GodfatherEditor::resized()
{
    auto bounds = getLocalBounds();

    // Title area
    bounds.removeFromTop(50);

    // Type selector row
    auto typeRow = bounds.removeFromTop(50);
    typeLabel.setBounds(typeRow.removeFromTop(20));
    typeSelector.setBounds(typeRow.reduced(40, 5));

    bounds.removeFromTop(10);

    // Knobs row (Drive, Mix, Tone)
    auto knobRow = bounds.removeFromTop(120);
    int knobWidth = knobRow.getWidth() / 3;

    auto driveArea = knobRow.removeFromLeft(knobWidth);
    driveLabel.setBounds(driveArea.removeFromTop(20));
    driveSlider.setBounds(driveArea);

    auto mixArea = knobRow.removeFromLeft(knobWidth);
    mixLabel.setBounds(mixArea.removeFromTop(20));
    mixSlider.setBounds(mixArea);

    auto toneArea = knobRow;
    toneLabel.setBounds(toneArea.removeFromTop(20));
    toneSlider.setBounds(toneArea);

    bounds.removeFromTop(10);

    // Output row
    auto outputRow = bounds.removeFromTop(80);
    int outputWidth = 100;
    auto outputArea = outputRow.withSizeKeepingCentre(outputWidth, outputRow.getHeight());
    outputLabel.setBounds(outputArea.removeFromTop(20));
    outputSlider.setBounds(outputArea);
}
