#pragma once

#include <JuceHeader.h>

class myLookAndFeel_V1 : public LookAndFeel_V4
{
    public:
    void drawLinearSlider (juce::Graphics&, int x, int y, int width, int height, float sliderPos, float minSliderPos, float maxSliderPos, juce::Slider::SliderStyle, juce::Slider&) override;
};


void myLookAndFeel_V1::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height, float sliderPos, float minSliderPos, float maxSliderPos, juce::Slider::SliderStyle, juce::Slider&)
{
    g.fillAll(juce::Colours::black);
    g.setColour(juce::Colours::white);
};

