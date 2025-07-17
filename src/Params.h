#pragma once

#include <JuceHeader.h>

// a file to list all ParameterIDs
namespace Params
{
	const static inline juce::ParameterID delayToggleId
	{
		"delayToggle", 1
	};
	const static inline juce::ParameterID delayTimeId
	{
		"delayTime", 1
	};
	const static inline juce::ParameterID toggleBoxId
	{
		"toggleBox", 1
	};
	const static inline juce::ParameterID comboBoxId
	{
		"comboBox", 1
	};
	const static inline juce::ParameterID filmSliderId
	{
		"filmSlider", 1
	};
	const static inline juce::ParameterID dryWetId 
	{
		"dryWet", 1
	};
	const static inline juce::ParameterID inputGainID
	{
		"inputGain", 1
	};
	const static inline juce::ParameterID outputGainID
	{
		"outputGain", 1
	};
	const static inline juce::ParameterID enableWaveshapingID
	{
		"enableWaveshaping", 1
	};
	const static inline juce::ParameterID waveshapingID
	{
		"waveshaping", 1
	};
	const static inline juce::StringArray waveshapeFunctionNames
	{
		 "tanh", "hardclip", "cubic", "fullwave rectifier", "halfwave rectifier", "exponential", "arctan", "sigmoid", "bitcrush", "zero"
	};

	struct TimeSignature
	{
		juce::String asString;
		int numerator = 1;
		int denominator = 4;
		bool isDotted = false;

		TimeSignature(const juce::String& timeSignature)
			: asString(timeSignature)
		{
			juce::String ts = timeSignature.trim();

			// Punktierung erkennen (z. B. "1/4.")
			if (ts.endsWithChar('.'))
			{
				isDotted = true;
				ts = ts.dropLastCharacters(1); // "." entfernen
			}

			auto parts = juce::StringArray::fromTokens(ts, "/", "");
			if (parts.size() == 2)
			{
				numerator = parts[0].getIntValue();
				denominator = parts[1].getIntValue();
			}

			jassert(numerator > 0 && denominator > 0);
		}

		float asFraction() const
		{
			float base = static_cast<float>(numerator) / static_cast<float>(denominator);
			if (isDotted)
				return base * 1.5f; // punktierte Noten = +50 %

			return base;
		}
	};

	const static inline std::vector<TimeSignature> delayTimeSignatures
	{
		TimeSignature("1/1"),
		TimeSignature("1/1."),
		TimeSignature("1/2"),
		TimeSignature("1/2."),
		TimeSignature("1/3"),
		TimeSignature("1/4"),
		TimeSignature("1/4."),
		TimeSignature("1/6"),
		TimeSignature("1/8"),
		TimeSignature("1/8."),
		TimeSignature("1/12"),
		TimeSignature("1/16"),
		TimeSignature("1/16."),
		TimeSignature("1/24"),
		TimeSignature("1/32"),
		TimeSignature("1/64")
	};

}