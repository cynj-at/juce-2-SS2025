/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "Slider_2.h"
#include "MeterDisplay.h"
using APVTS = juce::AudioProcessorValueTreeState;

//==============================================================================
/**
*/
class ParamsAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    ParamsAudioProcessorEditor (ParamsAudioProcessor&);
    ~ParamsAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    ParamsAudioProcessor& audioProcessor;

    // Components
    juce::ToggleButton delayToggle;
    FilmSlider delaySlider;
    juce::ToggleButton theToggleButton;
    juce::ComboBox theComboBox;
    FilmSlider dryWetSlider;
    MeterDisplay inputMeterDisplay;
    MeterDisplay outputMeterDisplay;
    FilmSlider inputGainSlider;
    FilmSlider outputGainSlider;
    juce::ToggleButton enableWaveshaping;
    juce::ComboBox waveshapeBox;

  // Attachments
    std::unique_ptr<APVTS::ButtonAttachment> delayToggleAttachment;
    std::unique_ptr<APVTS::SliderAttachment> delayAttachment;
    std::unique_ptr<APVTS::ButtonAttachment> toggleAttachment;
    std::unique_ptr<APVTS::ComboBoxAttachment> comboBoxAttachment;
    std::unique_ptr<APVTS::SliderAttachment> dryWetAttachment;
    std::unique_ptr<APVTS::SliderAttachment> inputGainAttachment;
    std::unique_ptr<APVTS::SliderAttachment> outputGainAttachment;
    std::unique_ptr<APVTS::ComboBoxAttachment> waveshapingAttachment;
    std::unique_ptr<APVTS::ButtonAttachment> enableWaveAttachment;

    // Labels
    juce::Label delayToggleLabel;
    juce::Label delaySliderLabel;
    juce::Label theToggleButtonLabel;
    juce::Label theComboBoxLabel;
    juce::Label dryWetSliderLabel;
    juce::Label inputMeterDisplayLabel;
    juce::Label outputMeterDisplayLabel;
    juce::Label inputGainLabel;
    juce::Label outputGainLabel;
    juce::Label waveshapingLabel;
    juce::Label enableWaveLabel;
    //
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ParamsAudioProcessorEditor)
};
