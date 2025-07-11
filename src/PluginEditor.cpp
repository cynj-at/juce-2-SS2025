/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/
#include "PluginProcessor.h"
#include "PluginEditor.h"
//#include "Slider_2.h"
//==============================================================================
ParamsAudioProcessorEditor::ParamsAudioProcessorEditor (ParamsAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    delaySlider.setSliderStyle(juce::Slider::LinearHorizontal);
    delaySlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    delaySlider.setColour(juce::Slider::thumbColourId, juce::Colours::red);

    delaySlider.textFromValueFunction = [](double value) { //getTextFromValueFunction
        if (value >= 1000.0)
            return juce::String(value / 1000.0, 1) + " s";
        else
            return juce::String(static_cast<int>(value)) + " ms";
    
    };

    //delaySlider
    addAndMakeVisible(delaySlider);
    addAndMakeVisible(delaySliderLabel);
    delaySliderLabel.setText("Delay", juce::dontSendNotification);
    delaySliderLabel.attachToComponent(&delaySlider, false);
    delaySliderLabel.setFont(juce::Font(14.0f, juce::Font::plain));
    delaySlider.setNumDecimalPlacesToDisplay(2);
    delaySlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    delaySlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
    delaySliderLabel.setJustificationType(juce::Justification::centred);

    //toggleBox
    addAndMakeVisible(theToggleButton);
    addAndMakeVisible(theToggleButtonLabel);
    theToggleButtonLabel.setText("Sync", juce::dontSendNotification);
    theToggleButtonLabel.attachToComponent(&theToggleButton, false);
    theToggleButtonLabel.setFont(juce::Font(14.0f, juce::Font::plain));

    theComboBox.addItemList({"1/1", "1/1.", "1/2", "1/2.", "1/3", "1/4", "1/4.", "1/6", "1/8", "1/8.", "1/12", "1/16", "1/16.", "1/32", "1/64"}, 1);
    addAndMakeVisible(theComboBox);
    addAndMakeVisible(theComboBoxLabel);
    theComboBoxLabel.setText("ComboBox", juce::dontSendNotification);
    theComboBoxLabel.attachToComponent(&theComboBox, false);
    theComboBoxLabel.setFont(juce::Font(14.0f, juce::Font::plain));

    addAndMakeVisible(dryWetSlider);
    addAndMakeVisible(dryWetSliderLabel);
    dryWetSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    dryWetSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    dryWetSliderLabel.setText("Dry/Wet", juce::dontSendNotification);
    dryWetSliderLabel.attachToComponent(&dryWetSlider, false);
    dryWetSliderLabel.setFont(juce::Font(14.0f, juce::Font::plain));
    dryWetSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    dryWetSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
    dryWetSliderLabel.setJustificationType(juce::Justification::centred);


    addAndMakeVisible (inputMeterDisplay);
    addAndMakeVisible(inputMeterDisplayLabel);
    inputMeterDisplayLabel.setText("InputMeter", juce::dontSendNotification);
    inputMeterDisplayLabel.attachToComponent(&inputMeterDisplay, false);
    inputMeterDisplayLabel.setFont(juce::Font(14.0f, juce::Font::plain));
    inputMeterDisplayLabel.setJustificationType(juce::Justification::centred);


    addAndMakeVisible (outputMeterDisplay);
    addAndMakeVisible(outputMeterDisplayLabel);
    outputMeterDisplayLabel.setText("Output Meter", juce::dontSendNotification);
    outputMeterDisplayLabel.attachToComponent(&outputMeterDisplay, false);
    outputMeterDisplayLabel.setFont(juce::Font(14.0f, juce::Font::plain));
    outputMeterDisplayLabel.setJustificationType(juce::Justification::centred);


    addAndMakeVisible(inputGainSlider);
    addAndMakeVisible(inputGainLabel);
    inputGainLabel.setText("Input Gain", juce::dontSendNotification);
    inputGainLabel.attachToComponent(&inputGainSlider, false);
    inputGainLabel.setFont(juce::Font(14.0f, juce::Font::plain));
    inputGainSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);

    addAndMakeVisible(outputGainSlider);
    addAndMakeVisible(outputGainLabel);
    outputGainLabel.setText("Output Gain", juce::dontSendNotification);
    outputGainLabel.attachToComponent(&outputGainSlider, false);
    outputGainLabel.setFont(juce::Font(14.0f, juce::Font::plain));
    outputGainSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);

    auto& processor = static_cast<ParamsAudioProcessor&>(audioProcessor);
    processor.setInputMeterDisplay(&inputMeterDisplay);
    processor.setOutputMeterDisplay(&outputMeterDisplay);
    
    auto& apvts = audioProcessor.getApvts();

    dryWetAttachment = std::make_unique<APVTS::SliderAttachment>(
        apvts, Params::dryWetId.getParamID(), dryWetSlider);
    delayAttachment = std::make_unique<APVTS::SliderAttachment>(
        apvts, Params::delayTimeId.getParamID(), delaySlider);

    toggleAttachment = std::make_unique<APVTS::ButtonAttachment>(
        apvts, Params::toggleBoxId.getParamID(), theToggleButton);

    theToggleButton.onClick = [this]()
    {
        const bool isSyncEnabled = theToggleButton.getToggleState();
        
        delaySlider.setEnabled(!isSyncEnabled);
        theComboBox.setEnabled(isSyncEnabled);
    };


    comboBoxAttachment = std::make_unique<APVTS::ComboBoxAttachment>(
        apvts, Params::comboBoxId.getParamID(), theComboBox);

    inputGainAttachment = std::make_unique<APVTS::SliderAttachment>(apvts, Params::inputGainID.getParamID(), inputGainSlider);
    outputGainAttachment = std::make_unique<APVTS::SliderAttachment>(apvts, Params::outputGainID.getParamID(), outputGainSlider);

    setSize(600, 400);
    setResizable(true, true);
    setResizeLimits(300, 200, 1000, 800);
    theToggleButton.onClick();

}

ParamsAudioProcessorEditor::~ParamsAudioProcessorEditor()
{
    auto& processor = static_cast<ParamsAudioProcessor&>(audioProcessor);
    processor.setInputMeterDisplay(nullptr);
    processor.setOutputMeterDisplay(nullptr);
}

//==============================================================================
void ParamsAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll(getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void ParamsAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(10);

    auto thirdWidth = area.getWidth() / 3;

    auto input = area.removeFromLeft(thirdWidth);
    auto controls = area.removeFromLeft(thirdWidth);
    auto output = area;

    constexpr int labelHeight = 20;
    constexpr int spacing = 10;

    // ==================== INPUT ====================
    input.removeFromTop(labelHeight);  // Label für Meter

    auto inputHeight = input.getHeight();
    auto inputMeterHeight = static_cast<int>(inputHeight * 0.8);
    auto inputSliderHeight = inputHeight - inputMeterHeight;

    auto inputMeterArea = input.removeFromTop(inputMeterHeight);
    inputMeterDisplay.setBounds(inputMeterArea.reduced(10));

    input.removeFromTop(spacing);

    int inputSliderSize = std::min(input.getWidth(), inputSliderHeight);
    juce::Rectangle<int> inputSliderBounds(
        input.getX() + (input.getWidth() - inputSliderSize) / 2,
        input.getY(),
        inputSliderSize,
        inputSliderSize
    );
    inputGainSlider.setBounds(inputSliderBounds);

    // ==================== CONTROL-BEREICH ====================
    auto controlArea = controls;
    controlArea.removeFromTop(labelHeight);

    // Quadrat für delaySlider
    int delayAreaHeight = 100;
    auto delayArea = controlArea.removeFromTop(delayAreaHeight);
    int delaySize = std::min(delayArea.getWidth(), delayAreaHeight);
    juce::Rectangle<int> delayBounds(
        delayArea.getX() + (delayArea.getWidth() - delaySize) / 2,
        delayArea.getY() + (delayAreaHeight - delaySize) / 2,
        delaySize,
        delaySize
    );
    delaySlider.setBounds(delayBounds);

    controlArea.removeFromTop(spacing);

    theToggleButton.setBounds(controlArea.removeFromTop(50).withTrimmedTop(labelHeight));
    controlArea.removeFromTop(spacing);

    theComboBox.setBounds(controlArea.removeFromTop(40).withTrimmedTop(labelHeight));
    controlArea.removeFromTop(spacing+spacing);

    // Quadrat für dryWetSlider
    int dryWetAreaHeight = 100;
    auto dryWetArea = controlArea.removeFromTop(dryWetAreaHeight);
    int dryWetSize = std::min(dryWetArea.getWidth(), dryWetAreaHeight);
    juce::Rectangle<int> dryWetBounds(
        dryWetArea.getX() + (dryWetArea.getWidth() - dryWetSize) / 2,
        dryWetArea.getY() + (dryWetAreaHeight - dryWetSize) / 2,
        dryWetSize,
        dryWetSize
    );
    dryWetSlider.setBounds(dryWetBounds);

    // ==================== OUTPUT ====================
    output.removeFromTop(labelHeight);  // Label für Meter

    auto outputHeight = output.getHeight();
    auto outputMeterHeight = static_cast<int>(outputHeight * 0.8);
    auto outputSliderHeight = outputHeight - outputMeterHeight;

    auto outputMeterArea = output.removeFromTop(outputMeterHeight);
    outputMeterDisplay.setBounds(outputMeterArea.reduced(10));

    output.removeFromTop(spacing);

    int outputSliderSize = std::min(output.getWidth(), outputSliderHeight);
    juce::Rectangle<int> outputSliderBounds(
        output.getX() + (output.getWidth() - outputSliderSize) / 2,
        output.getY(),
        outputSliderSize,
        outputSliderSize
    );
    outputGainSlider.setBounds(outputSliderBounds);
}
