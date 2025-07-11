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
            currentFunctionName = name;
            waveshaper.functionToUse = functions[name];
        DBG("Waveshaper function set to: " + name);
        } else {
            DBG("Function not found: " + name);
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
            return x - (1.0f / 3.0f) * x * x * x;

        });
        functions.set("softclip", [](float x) {
            // Sanftes Clipping, ähnlich wie analoge Sättigung
            if (x > 1.0f) return (2.0f / 3.0f);
            if (x < -1.0f) return (-2.0f / 3.0f);
            return x - (x * x * x) / 3.0f;
        });

        functions.set("fullwave rectifier", [](float x) {
            // Absolute value, macht aus jedem Signal ein positives
            return std::abs(x);
        });

        functions.set("halfwave rectifier", [](float x) {
            // Nur positive Halbwelle, negative wird zu 0
            return x > 0.0f ? x : 0.0f;
        });

        functions.set("exponential", [](float x) {
            // Exponentielle Verzerrung, klingt sehr "spitz"
            return std::copysign(1.0f - std::exp(-std::abs(x)), x);
        });

        functions.set("arctan", [](float x) {
            // Weiche Sättigung, ähnlich wie tanh aber etwas anders
            return std::atan(x);
        });

        functions.set("sigmoid", [](float x) {
            // Sigmoid-Kurve, sehr sanfte Sättigung
            return x / (1.0f + std::abs(x));
        });

        functions.set("bitcrush", [](float x) {
            // Primitive Bitcrusher-Emulation (8 Stufen)
            float steps = 8.0f;
            return std::round(x * steps) / steps;
        });
        functions.set("zero", [](float x) {
            return 0.0f;
        });


        // Default-Funktion
        setFunction("zero");
    }

    juce::dsp::WaveShaper<float> waveshaper;
    juce::HashMap<juce::String, ShapingFunction> functions;
    juce::String currentFunctionName = "zero";


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WaveshaperProcessor);
};
