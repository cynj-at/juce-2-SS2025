/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
ParamsAudioProcessor::ParamsAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#endif
apvts(*this, nullptr, "Parameters", createParameterLayout())
{
}

ParamsAudioProcessor::~ParamsAudioProcessor()
{
    MeterDisplay* inputMeter = nullptr;
    MeterDisplay* outputMeter = nullptr;

    juce::SpinLock inputMeterLock;
    juce::SpinLock outputMeterLock;
}

//==============================================================================
const juce::String ParamsAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool ParamsAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool ParamsAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool ParamsAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double ParamsAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int ParamsAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int ParamsAudioProcessor::getCurrentProgram()
{
    return 0;
}

void ParamsAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String ParamsAudioProcessor::getProgramName (int index)
{
    return {};
}

void ParamsAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void ParamsAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{


    //juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<uint32> (samplesPerBlock);
    spec.numChannels = static_cast<uint32> (juce::jmax (getTotalNumInputChannels(), getTotalNumOutputChannels()));

    delayLine.setMaximumDelayInSamples(static_cast<int> (sampleRate * 5.0));
    delayLine.prepare(spec);
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
    dryWetMixer.prepare(spec);
    dryWetMixer.setMixingRule(juce::dsp::DryWetMixingRule::linear);
    dryWetMixer.setWetMixProportion(0.5f);

    {
    juce::SpinLock::ScopedLockType sl{ inputMeterLock };

    if (inputMeter != nullptr)
        inputMeter->prepare(spec);
    }
    {
    juce::SpinLock::ScopedLockType sl{ outputMeterLock };
        if (outputMeter != nullptr)
            outputMeter->prepare(spec);
    }

    waveshaperProcessor.prepare(spec);
    int waveshapingIndex = (int)apvts.getRawParameterValue(Params::waveshapingID.getParamID())->load();
    auto waveshapingNames = waveshaperProcessor.getFunctionNames();
    if (waveshapingIndex < waveshapingNames.size())
        waveshaperProcessor.setFunction(waveshapingNames[waveshapingIndex]);
    waveshaperProcessor.reset();
}

void ParamsAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool ParamsAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void ParamsAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    

    juce::dsp::AudioBlock<float> audioBlock (buffer);
    juce::dsp::ProcessContextReplacing<float>context(audioBlock);

    float inputGainDb = apvts.getRawParameterValue(Params::inputGainID.getParamID())->load();
    float inputGain = juce::Decibels::decibelsToGain(inputGainDb);
    audioBlock.multiplyBy(inputGain);

    // Input-Meter
    {
        if (juce::SpinLock::ScopedTryLockType sl { inputMeterLock }; sl.isLocked())
        if (inputMeter != nullptr)
            inputMeter->process(context);
    }

    dryWetMixer.pushDrySamples(audioBlock);

    float delayTimeInSeconds = 0.0f;

    bool isSyncEnabled = apvts.getRawParameterValue(Params::toggleBoxId.getParamID())->load() > 0.5f;

    if (isSyncEnabled)
    {
        int index = static_cast<int>(apvts.getRawParameterValue(Params::comboBoxId.getParamID())->load());

        if (juce::isPositiveAndBelow(index, Params::delayTimeSignatures.size()))
        {
            const auto& sig = Params::delayTimeSignatures[index];

            if (auto playHead = getPlayHead())
            {
                if (auto posInfo = playHead->getPosition())
                {
                    if (auto bpm = posInfo->getBpm())
                    {
                        float quarterNoteTime = 60.0f / *bpm;
                        delayTimeInSeconds = quarterNoteTime * (sig.asFraction() / 0.25f);
                    }
                }
            }
        }
    }
    else
    {
        auto* delayParamAtomicPointer = apvts.getRawParameterValue(Params::delayTimeId.getParamID());
        delayTimeInSeconds = delayParamAtomicPointer->load() / 1000.0f;
    }

    float delayTimeInSamples = delayTimeInSeconds * spec.sampleRate;
    delayLine.setDelay(delayTimeInSamples);
    delayLine.process(context);

    float dryWet = apvts.getRawParameterValue(Params::dryWetId.getParamID())->load();
    dryWetMixer.setWetMixProportion(dryWet);


    dryWetMixer.mixWetSamples(audioBlock);
    int index = static_cast<int>(apvts.getRawParameterValue(Params::comboBoxId.getParamID())->load());


    if (juce::isPositiveAndBelow(index, Params::delayTimeSignatures.size()))
    {
        const auto& sig = Params::delayTimeSignatures[index];

        if (auto playHead = getPlayHead())
        {
            if (auto posInfo = playHead->getPosition())
            {
                if (auto bpm = posInfo->getBpm())
                {
                    float quarterNoteTime = 60.0f / *bpm;
                    float delayTime = quarterNoteTime * (sig.asFraction() / 0.25f);
                    
                }
            }
        }
    }

    static int lastWaveshapingIndex = -1;
    int waveshapingIndex = (int)apvts.getRawParameterValue(Params::waveshapingID.getParamID())->load();
    const auto& waveshapingNames = Params::waveshapeFunctionNames;

    if (waveshapingIndex != lastWaveshapingIndex && waveshapingIndex < waveshapingNames.size())
    {
        waveshaperProcessor.setFunction(waveshapingNames[waveshapingIndex]);
        lastWaveshapingIndex = waveshapingIndex;
    }
    if (apvts.getRawParameterValue(Params::enableWaveshapingID.getParamID())->load() > 0.5f)
        waveshaperProcessor.process(audioBlock);
    
    float outputGainDb = apvts.getRawParameterValue(Params::outputGainID.getParamID())->load();
    float outputGain = juce::Decibels::decibelsToGain(outputGainDb);
    audioBlock.multiplyBy(outputGain);

    // Output-Meter
    {
        if (juce::SpinLock::ScopedTryLockType sl { outputMeterLock }; sl.isLocked())
        if (outputMeter != nullptr)
            outputMeter->process(context);
    }
}

//==============================================================================
bool ParamsAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* ParamsAudioProcessor::createEditor()
{
    return new ParamsAudioProcessorEditor (*this);
}

void ParamsAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    juce::MemoryOutputStream mos(destData,false);
    state.writeToStream(mos);
    //std::unique_ptr<juce::XmlElement> xml(state.createXml());
    //copyXmlToBinary(*xml, destData);
}

void ParamsAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    apvts.replaceState(juce::ValueTree::readFromData(data, sizeInBytes));
    // std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    // if (xmlState && xmlState->hasTagName(apvts.state.getType()))
    // {
    //     apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
    // }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ParamsAudioProcessor();
}

ParamsAudioProcessor::APVTS::ParameterLayout ParamsAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        Params::delayTimeId,
        "Delay Time",
        juce::NormalisableRange<float>(10.0f, 5000.0f, 0.01f), // Auflösung: 0.01
        100.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) {
            if (value >= 1000.0f)
                return juce::String(value / 1000.0f, 2) + " s";
            else
                return juce::String(static_cast<int>(value)) + " ms";
        },
        nullptr
    ));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        Params::toggleBoxId,
        "Toggle",
        false));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        Params::comboBoxId,
        "Combo Box",
        juce::StringArray{
            "1/1", "1/1.", "1/2", "1/2.", "1/3", "1/4", "1/4.", "1/6", "1/8", "1/8.", "1/12", "1/16", "1/16.", "1/32", "1/64"
        },
        0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        Params::filmSliderId,
        "Film Slider",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.5f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) {
            return juce::String(value, 2);
        },
        nullptr
    ));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        Params::dryWetId,
        "Dry/Wet",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.5f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) {
            return juce::String(static_cast<int>(value * 100.0f)) + " %";
        },
        nullptr
    ));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        Params::inputGainID,
        "Input Gain",
        juce::NormalisableRange<float>(-60.0f, 12.0f, 0.1f),
        0.0f, // Default in dB
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + " dB"; },
        nullptr
    ));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        Params::outputGainID,
        "Output Gain",
        juce::NormalisableRange<float>(-60.0f, 12.0f, 0.1f),
        0.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + " dB"; },
        nullptr
    ));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        Params::enableWaveshapingID,
        "Enable Waveshaping",
        false
    ));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        Params::waveshapingID,
        "Waveshape Function",
        Params::waveshapeFunctionNames,
        0
    ));

    return { params.begin(), params.end() };
}

void ParamsAudioProcessor::setInputMeterDisplay(MeterDisplay* meter)
{
    juce::SpinLock::ScopedLockType sl (inputMeterLock);
    inputMeter = meter;
    if (inputMeter != nullptr)
        inputMeter->prepare(spec);
}

void ParamsAudioProcessor::setOutputMeterDisplay(MeterDisplay* meter)
{
    juce::SpinLock::ScopedLockType sl (outputMeterLock);
    outputMeter = meter;
    if (outputMeter != nullptr)
        outputMeter->prepare(spec);
}

void ParamsAudioProcessor::updateGainFromParameter(){

    float gain = apvts.getRawParameterValue(Params::filmSliderId.getParamID())->load();
}
