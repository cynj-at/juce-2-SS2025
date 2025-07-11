#pragma once
#include "JuceHeader.h"

class MyGainProcessor{
public:
    MyGainProcessor() = default;

    void prepare(const juce::dsp::ProcessSpec& spec){
        gain.prepare(spec);
        gain.setGainLinear(1.0f);
    }

    void setGainDecibels(float gainDB){
        gain.setGainDecibels(gainDB);
    }

    void setGainLinear(float linear){
        gain.setGainLinear(linear);
    }

    void process(juce::dsp::AudioBlock<float>& block){
        juce::dsp::ProcessContextReplacing<float> context(block);
        gain.process(context);
    }

    void reset(){
        gain.reset();
    }

private:
    juce::dsp::Gain<float> gain;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MyGainProcessor);
};