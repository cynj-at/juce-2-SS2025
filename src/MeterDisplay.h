#pragma once

#include <JuceHeader.h>


class MeterDisplay : public juce::Component, juce::Timer
{
public:

	MeterDisplay ()
	{
		setMeterRange (-64.f, 12.f);
		startTimerHz (24);
	}

    ~MeterDisplay() noexcept override = default; 

	void process(const juce::dsp::ProcessContextReplacing<float>& context)
	{
		auto inputBlock = context.getInputBlock(); // mit auto&?
		auto numChannels = inputBlock.getNumChannels();
		auto numSamples = inputBlock.getNumSamples();

		for (size_t ch = 0; ch < numChannels && ch < static_cast<size_t>(values.size()); ++ch)
		{
			auto channelBlock = inputBlock.getSingleChannelBlock(ch);
			
			auto chBlockMinMax = channelBlock.findMinAndMax();
			//auto* data = inputBlock.getChannelPointer(ch);
			auto cBabsMax = juce::jmax(abs(chBlockMinMax.getStart()), abs(chBlockMinMax.getEnd()));
			float maxLevel = 0.0f;

			auto &sv = values.getReference(ch);
			if (cBabsMax > sv.getCurrentValue()){
				sv.setCurrentAndTargetValue(cBabsMax);
				sv.setTargetValue(0);
			}
		}
	}

	void prepare(const juce::dsp::ProcessSpec& specs)
	{
		// create smoothed value for each channel and resize values
		// reset each smoothed value to framerate
		values.clear();
		for (size_t ch = 0; ch < specs.numChannels; ++ch)
		{
			auto sv = juce::SmoothedValue<float>();
			sv.reset(24);
			values.add(sv);
		}
	}

	void paint (juce::Graphics& g) override
	{
		g.fillAll(juce::Colours::black);
    
		const int numChannels = values.size();
		const int widthPerChannel = getWidth() / std::max(1, numChannels);

		for (int ch = 0; ch < numChannels; ++ch)
		{
			juce::SmoothedValue<float> &chSv = values.getReference(ch);
			float gain = chSv.getCurrentValue();
			float db = juce::Decibels::gainToDecibels(gain, meterRange.start);
			db = juce::jlimit(meterRange.start, meterRange.end, db);
			float norm = meterRange.convertTo0to1(db);
			float height = (1.f - norm) * getHeight();

			if (norm > 0.8f)
				g.setColour(juce::Colours::red);
			else if (norm > 0.5f)
				g.setColour(juce::Colours::yellow);
			else
				g.setColour(juce::Colours::green);

			g.fillRect(static_cast<float>(ch * widthPerChannel), height, static_cast<float>(widthPerChannel - 2), getHeight() - height
			);
		}
	}

	void setMeterRange (float minDb, float maxDb, float skew = 1.f)
	{
		// skew erstmal 1
		meterRange.start = minDb;
		meterRange.end = maxDb;
		meterRange.skew = skew;
	}

	void timerCallback () override
	{
		// for each channel call SmoothedValue::getNextValue ()
		for (int ch=0; ch<values.size(); ch++)
		{
			juce::SmoothedValue<float> &chSv = values.getReference(ch);
			chSv.getNextValue();
		}

		repaint();
	}

private:
	juce::Array<juce::SmoothedValue<float>> values; 
	// juce::ValueSmoothingTypes::Linear>> values;
	juce::NormalisableRange<float> meterRange;
    std::atomic<float> currentLevel { 0.0f };

	 
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MeterDisplay)
};