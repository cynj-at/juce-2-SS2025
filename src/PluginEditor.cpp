/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/
#include "PluginProcessor.h"
#include "PluginEditor.h"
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

    addAndMakeVisible(delayToggle);
    addAndMakeVisible(delayToggleLabel);
    delayToggleLabel.setText("Toggle On/Off", juce::dontSendNotification);
    delayToggleLabel.attachToComponent(&delayToggle, false);
    delayToggleLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));

    //delaySlider
    addAndMakeVisible(delaySlider);
    addAndMakeVisible(delaySliderLabel);
    delaySliderLabel.setText("Delay", juce::dontSendNotification);
    delaySliderLabel.attachToComponent(&delaySlider, false);
    delaySliderLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));
    delaySlider.setNumDecimalPlacesToDisplay(2);
    delaySlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    delaySlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
    delaySliderLabel.setJustificationType(juce::Justification::centred);

    //toggleBox
    addAndMakeVisible(theToggleButton);
    addAndMakeVisible(theToggleButtonLabel);
    theToggleButtonLabel.setText("Beat Sync On/Off", juce::dontSendNotification);
    theToggleButtonLabel.attachToComponent(&theToggleButton, false);
    theToggleButtonLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));

    //comboBox
    theComboBox.addItemList({"1/1", "1/1.", "1/2", "1/2.", "1/3", "1/4", "1/4.", "1/6", "1/8", "1/8.", "1/12", "1/16", "1/16.", "1/32", "1/64"}, 1);
    addAndMakeVisible(theComboBox);
    addAndMakeVisible(theComboBoxLabel);
    theComboBoxLabel.setText("Sync Times", juce::dontSendNotification);
    theComboBoxLabel.attachToComponent(&theComboBox, false);
    theComboBoxLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));

    // dry/wet slider
    addAndMakeVisible(dryWetSlider);
    addAndMakeVisible(dryWetSliderLabel);
    dryWetSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    dryWetSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    dryWetSliderLabel.setText("Dry/Wet", juce::dontSendNotification);
    dryWetSliderLabel.attachToComponent(&dryWetSlider, false);
    dryWetSliderLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));
    dryWetSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    dryWetSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
    dryWetSliderLabel.setJustificationType(juce::Justification::centred);

    // inputMeter
    addAndMakeVisible (inputMeterDisplay);
    addAndMakeVisible(inputMeterDisplayLabel);
    inputMeterDisplayLabel.setText("Input Meter", juce::dontSendNotification);
    inputMeterDisplayLabel.attachToComponent(&inputMeterDisplay, false);
    inputMeterDisplayLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));
    inputMeterDisplayLabel.setJustificationType(juce::Justification::centred);

    // outputMeter
    addAndMakeVisible (outputMeterDisplay);
    addAndMakeVisible(outputMeterDisplayLabel);
    outputMeterDisplayLabel.setText("Output Meter", juce::dontSendNotification);
    outputMeterDisplayLabel.attachToComponent(&outputMeterDisplay, false);
    outputMeterDisplayLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));
    outputMeterDisplayLabel.setJustificationType(juce::Justification::centred);

    // inputGain
    addAndMakeVisible(inputGainSlider);
    addAndMakeVisible(inputGainLabel);
    inputGainLabel.setText("Input Gain", juce::dontSendNotification);
    inputGainLabel.attachToComponent(&inputGainSlider, false);
    inputGainLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));
    inputGainSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);

    // outputGain
    addAndMakeVisible(outputGainSlider);
    addAndMakeVisible(outputGainLabel);
    outputGainLabel.setText("Output Gain", juce::dontSendNotification);
    outputGainLabel.attachToComponent(&outputGainSlider, false);
    outputGainLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));
    outputGainSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);

    // enable Waveshaping Toggle
    addAndMakeVisible(enableWaveshaping);
    addAndMakeVisible(enableWaveLabel);
    enableWaveLabel.setText("Waveshaper On/Off", juce::dontSendNotification);
    enableWaveLabel.attachToComponent(&enableWaveshaping, false);
    enableWaveLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));

    // waveshaping
    waveshapeBox.addItemList(Params::waveshapeFunctionNames, 1);
    addAndMakeVisible(waveshapeBox);
    addAndMakeVisible(waveshapingLabel);
    waveshapingLabel.setText("Waveshape Function Selector", juce::dontSendNotification);
    waveshapingLabel.attachToComponent(&waveshapeBox, false);
    waveshapingLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f)));



    auto& processor = static_cast<ParamsAudioProcessor&>(audioProcessor);
    processor.setInputMeterDisplay(&inputMeterDisplay);
    processor.setOutputMeterDisplay(&outputMeterDisplay);

    // get apvts
    auto& apvts = audioProcessor.getApvts();

    delayToggle.onClick = [this]()
    {
        const bool isDelayToggleOn = delayToggle.getToggleState();
        delaySlider.setEnabled(isDelayToggleOn);
        theComboBox.setEnabled(isDelayToggleOn);
        theToggleButton.setEnabled(isDelayToggleOn);
        dryWetSlider.setEnabled(isDelayToggleOn);
    };

    delayToggleAttachment = std::make_unique<APVTS::ButtonAttachment>(apvts, Params::delayToggleId.getParamID(), delayToggle);
    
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

    enableWaveshaping.onClick = [this]()
    {
        const bool isWaveEnabled = enableWaveshaping.getToggleState();
        waveshapeBox.setEnabled(isWaveEnabled);
    };

    enableWaveAttachment = std::make_unique<APVTS::ButtonAttachment>(apvts, Params::enableWaveshapingID.getParamID(), enableWaveshaping);

    waveshapingAttachment = std::make_unique<APVTS::ComboBoxAttachment>(apvts, Params::waveshapingID.getParamID(), waveshapeBox);


    setSize(800, 600);
    setResizable(true, true);
    setResizeLimits(300, 200, 1000, 800);
    theToggleButton.onClick();
    enableWaveshaping.onClick();
    delayToggle.onClick();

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

    // input
    input.removeFromTop(labelHeight);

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

    // control ebene
    auto controlArea = controls;
    controlArea.removeFromTop(labelHeight);

    delayToggle.setBounds(controlArea.removeFromTop(50).withTrimmedTop(labelHeight));
    controlArea.removeFromTop(spacing);
    // delaySlider
    int delayAreaHeight = 80;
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

    //dryWetSlider
    int dryWetAreaHeight = 80;
    auto dryWetArea = controlArea.removeFromTop(dryWetAreaHeight);
    int dryWetSize = std::min(dryWetArea.getWidth(), dryWetAreaHeight);
    juce::Rectangle<int> dryWetBounds(
        dryWetArea.getX() + (dryWetArea.getWidth() - dryWetSize) / 2,
        dryWetArea.getY() + (dryWetAreaHeight - dryWetSize) / 2,
        dryWetSize,
        dryWetSize
    );
    dryWetSlider.setBounds(dryWetBounds);

    controlArea.removeFromTop(spacing);
    enableWaveshaping.setBounds(controlArea.removeFromTop(50).withTrimmedTop(labelHeight));
    controlArea.removeFromTop(spacing);
    waveshapeBox.setBounds(controlArea.removeFromTop(40).withTrimmedTop(labelHeight));

    // output
    output.removeFromTop(labelHeight);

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
