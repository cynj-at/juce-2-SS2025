#pragma once
#include "JuceHeader.h"
#include <map>
#include <functional>

class WaveshaperProcessor
{
public:
    using ShapingFunction = float (*)(float);

    WaveshaperProcessor() {
        initialiseFunctions();
    }

    void prepare(const juce::dsp::ProcessSpec& spec) {
        waveshaper.prepare(spec);
    }

    void reset() {
        waveshaper.reset();
    }

    void process(juce::dsp::AudioBlock<float>& block) {
        juce::dsp::ProcessContextReplacing<float> context(block);
        waveshaper.process(context);
    }

    void setFunction(const juce::String& name) {
        if (functions.contains(name)) {
            waveshaper.functionToUse = functions[name];
        }
    }

    juce::StringArray getFunctionNames() const {
        juce::StringArray keys;

        for (juce::HashMap<juce::String, ShapingFunction>::Iterator it(functions); it.next();)
            keys.add(it.getKey());

        return keys;
    }


private:
    void initialiseFunctions() {
        functions.set("tanh", [](float x) {
            return std::tanh(x);
        });

        functions.set("hardclip", [](float x) {
            return juce::jlimit(-0.8f, 0.8f, x);
        });

        functions.set("cubic", [](float x) {
            return x - (1.0f / 3.0f) * std::pow(x, 3.0f);
        });

        // Default-Funktion
        setFunction("tanh");
    }

    juce::dsp::WaveShaper<float> waveshaper;
    juce::HashMap<juce::String, ShapingFunction> functions;
};
