/*
  ==============================================================================

  This is an automatically generated GUI class created by the Projucer!

  Be careful when adding custom code to these files, as only the code within
  the "//[xyz]" and "//[/xyz]" sections will be retained when the file is loaded
  and re-saved.

  Created with Projucer version: 7.0.12

  ------------------------------------------------------------------------------

  The Projucer is part of the JUCE library.
  Copyright (c) 2020 - Raw Material Software Limited.

  ==============================================================================
*/

//[Headers] You can add your own extra header files here...
//[/Headers]

#include "PluginEditor.h"


//[MiscUserDefs] You can add your own user definitions and misc code here...
//[/MiscUserDefs]

//==============================================================================
ClippingAudioProcessorEditor::ClippingAudioProcessorEditor (ClippingAudioProcessor* ownerFilter)
    : AudioProcessorEditor(ownerFilter)
{
    //[Constructor_pre] You can add your own custom stuff here..
    //[/Constructor_pre]

    clippingLabel.reset (new juce::Label ("Clipping Label",
                                          TRANS ("Drive [dB]\n")));
    addAndMakeVisible (clippingLabel.get());
    clippingLabel->setFont (juce::Font (15.00f, juce::Font::plain).withTypefaceStyle ("Regular"));
    clippingLabel->setJustificationType (juce::Justification::centredLeft);
    clippingLabel->setEditable (false, false, false);
    clippingLabel->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    clippingLabel->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    clippingLabel->setBounds (8, 40, 87, 24);

    clippingSlider.reset (new juce::Slider ("Clipping Slider"));
    addAndMakeVisible (clippingSlider.get());
    clippingSlider->setRange (0, 40, 0.1);
    clippingSlider->setSliderStyle (juce::Slider::RotaryVerticalDrag);
    clippingSlider->setTextBoxStyle (juce::Slider::TextBoxLeft, false, 60, 20);
    clippingSlider->addListener (this);
    clippingSlider->setSkewFactor (0.5);

    clippingSlider->setBounds (136, -8, 168, 120);


    //[UserPreSize]
    //[/UserPreSize]

    setSize (300, 100);


    //[Constructor] You can add your own custom stuff here..
    getProcessor()->RequestUIUpdate();
    startTimer(200);
    //[/Constructor]
}

ClippingAudioProcessorEditor::~ClippingAudioProcessorEditor()
{
    //[Destructor_pre]. You can add your own custom destruction code here..
    //[/Destructor_pre]

    clippingLabel = nullptr;
    clippingSlider = nullptr;


    //[Destructor]. You can add your own custom destruction code here..
    //[/Destructor]
}

//==============================================================================
void ClippingAudioProcessorEditor::paint (juce::Graphics& g)
{
    //[UserPrePaint] Add your own custom painting code here..
    //[/UserPrePaint]

    g.fillAll (juce::Colour (0xff03a6f8));

    //[UserPaint] Add your own custom painting code here..
    //[/UserPaint]
}

void ClippingAudioProcessorEditor::resized()
{
    //[UserPreResize] Add your own custom resize code here..
    //[/UserPreResize]

    //[UserResized] Add your own custom resize handling here..
    //[/UserResized]
}

void ClippingAudioProcessorEditor::sliderValueChanged (juce::Slider* sliderThatWasMoved)
{
    //[UsersliderValueChanged_Pre]
    ClippingAudioProcessor* ourProcessor = getProcessor();
    //[/UsersliderValueChanged_Pre]

    if (sliderThatWasMoved == clippingSlider.get())
    {
        //[UserSliderCode_clippingSlider] -- add your slider handling code here..
        float normValue = powf(10.f, (float)clippingSlider->getValue() / 20.f);
        ourProcessor->setParameterNotifyingHost(ClippingAudioProcessor::clipping, normValue);
        // nu e bine - ourProcessor->setParameter(ClippingAudioProcessor::clipping, normValue);
        //[/UserSliderCode_clippingSlider]
    }

    //[UsersliderValueChanged_Post]
    //[/UsersliderValueChanged_Post]
}



//[MiscUserCode] You can add your own definitions of your custom methods or any other code here...
    void ClippingAudioProcessorEditor::timerCallback()
    {
    ClippingAudioProcessor* ourProcessor = getProcessor();
    //se schimba datele dorite intre elementele interfetei grafice si modulul “ourProcessor”
    // extra gmn
    // clippingSlider->setValue(ourProcessor->getParameter(ClippingAudioProcessor::clipping), juce::dontSendNotification);
    if (ourProcessor->NeedsUIUpdate())
        {
            float dbValue = 20.f * log10(ourProcessor->getParameter(ClippingAudioProcessor::clipping));
            clippingSlider->setValue(dbValue, juce::dontSendNotification);
            ourProcessor->ClearUIUpdateFlag();
        }
    }
//[/MiscUserCode]


//==============================================================================
#if 0
/*  -- Projucer information section --

    This is where the Projucer stores the metadata that describe this GUI layout, so
    make changes in here at your peril!

BEGIN_JUCER_METADATA

<JUCER_COMPONENT documentType="Component" className="ClippingAudioProcessorEditor"
                 componentName="" parentClasses="public AudioProcessorEditor, public Timer"
                 constructorParams="ClippingAudioProcessor* ownerFilter" variableInitialisers="AudioProcessorEditor(ownerFilter)"
                 snapPixels="8" snapActive="1" snapShown="1" overlayOpacity="0.330"
                 fixedSize="1" initialWidth="300" initialHeight="100">
  <BACKGROUND backgroundColour="ff03a6f8"/>
  <LABEL name="Clipping Label" id="b10574fece4f2e57" memberName="clippingLabel"
         virtualName="" explicitFocusOrder="0" pos="8 40 87 24" edTextCol="ff000000"
         edBkgCol="0" labelText="Drive [dB]&#10;" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="33"/>
  <SLIDER name="Clipping Slider" id="7875238029529b2c" memberName="clippingSlider"
          virtualName="" explicitFocusOrder="0" pos="136 -8 168 120" min="0.0"
          max="40.0" int="0.1" style="RotaryVerticalDrag" textBoxPos="TextBoxLeft"
          textBoxEditable="1" textBoxWidth="60" textBoxHeight="20" skewFactor="0.5"
          needsCallback="1"/>
</JUCER_COMPONENT>

END_JUCER_METADATA
*/
#endif


//[EndFile] You can add extra defines here...
//[/EndFile]

