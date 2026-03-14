/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
ClippingAudioProcessor::ClippingAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
    UserParams[clipping] = 1.0f; // implicit castigul este 1
    UIUpdateFlag = true;
}

ClippingAudioProcessor::~ClippingAudioProcessor()
{
}

//==============================================================================
const juce::String ClippingAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool ClippingAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool ClippingAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool ClippingAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double ClippingAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int ClippingAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int ClippingAudioProcessor::getCurrentProgram()
{
    return 0;
}

void ClippingAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String ClippingAudioProcessor::getProgramName (int index)
{
    return {};
}

void ClippingAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void ClippingAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
}

void ClippingAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool ClippingAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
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

void ClippingAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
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

    // This is the place where you'd normally do the guts of your plugin's
    // audio processing...
    // Make sure to reset the state if your inner loop is processing
    // the samples and the outer loop is handling the channels.
    // Alternatively, you can process the samples with the channels
    // interleaved by keeping the same state.
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);

        // ..do something to the data...
        
        //---------------------------------------------------------------------------------------------------
        
        // 1. getting "Drive" value send by slider. 
        // conversion done already in Editor (powf).
        float drive = UserParams[clipping];

        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float inputSample = channelData[i];

            // 2.Soft Clipping formula
            // channelData[i] modified sample 
            channelData[i] = (2.0f / juce::MathConstants<float>::pi) * std::atan(inputSample * drive);
        }
        //---------------------------------------------------------------------------------------------------
    }
}

//==============================================================================
bool ClippingAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* ClippingAudioProcessor::createEditor()
{
    return new ClippingAudioProcessorEditor (this);
}

//==============================================================================
void ClippingAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    XmlElement root("Root");
    XmlElement* el;
    el = root.createNewChildElement("Clipping");
    el->addTextElement(String(UserParams[clipping]));
    copyXmlToBinary(root, destData);
}

void ClippingAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
    static std::unique_ptr< XmlElement > pRoot = getXmlFromBinary(data, sizeInBytes);
    if (pRoot != NULL)
    {
        forEachXmlChildElement((*pRoot), pChild)
        {
            if (pChild->hasTagName("Clipping"))
            {
                String text = pChild->getAllSubText();
                setParameter(clipping, text.getFloatValue());
            }
        }
        UIUpdateFlag = true; // cere update de la interfata grafica
    }
}

int ClippingAudioProcessor::getNumParameters()
{
    return totalNumParam;
}

float ClippingAudioProcessor::getParameter(int index)
{
    switch (index)
    {
    case clipping: // exemplu
        return UserParams[clipping];
    default: return 0.0f; // index invalid
    }
}

void ClippingAudioProcessor::setParameter(int index, float newValue)
{
    switch (index)
    {
    case clipping:
        UserParams[clipping] = newValue;
        break;
    default: return;
    }
    UIUpdateFlag = true; //Request UI update -- Some OSX hosts use alternate editors, this updates ours
}


const String ClippingAudioProcessor::getParameterName(int index)
{
    switch (index)
    {
    case clipping: return "Clipping";
        break;
    default:return String();
    }
}

const String ClippingAudioProcessor::getParameterText(int index)
{
    if (index >= 0 && index < totalNumParam)
        return String(UserParams[index]);
    else return String();
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ClippingAudioProcessor();
}
