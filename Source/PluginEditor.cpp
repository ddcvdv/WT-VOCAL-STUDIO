#include "PluginEditor.h"
WTVocalStudioAudioProcessorEditor::WTVocalStudioAudioProcessorEditor(WTVocalStudioAudioProcessor& proc):AudioProcessorEditor(&proc),p(proc){
 setSize(720,410); heading.setText("WT VOCAL STUDIO",juce::dontSendNotification); heading.setFont(juce::Font(juce::FontOptions(26,juce::Font::bold))); heading.setColour(juce::Label::textColourId,juce::Colours::white); addAndMakeVisible(heading);
 automatic.setButtonText("AUTO"); addAndMakeVisible(automatic); autoAtt=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.apvts,"AUTO",automatic);
 const char* ids[]={"INPUT","COMP","PRES","AIR","DEESS","SAT","REVERB","OUTPUT"};
 const char* labels[]={"INPUT","COMP","PRESENCE","AIR","DE-ESSER","SATURATION","REVERB","OUTPUT"};
 for(int i=0;i<8;++i){auto k=std::make_unique<juce::Slider>();k->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k->setTextBoxStyle(juce::Slider::TextBoxBelow,false,65,20);k->setColour(juce::Slider::rotarySliderFillColourId,juce::Colour(0xff16c6d8));addAndMakeVisible(*k);
 auto l=std::make_unique<juce::Label>();l->setText(labels[i],juce::dontSendNotification);l->setJustificationType(juce::Justification::centred);l->setColour(juce::Label::textColourId,juce::Colours::white);addAndMakeVisible(*l);
 atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.apvts,ids[i],*k));knobs.push_back(std::move(k));names.push_back(std::move(l));}
}
void WTVocalStudioAudioProcessorEditor::paint(juce::Graphics& g){g.fillAll(juce::Colour(0xff101720));g.setColour(juce::Colour(0xff1b2733));g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(10),14);g.setColour(juce::Colour(0xff16c6d8));g.fillRect(18,20,4,42);}
void WTVocalStudioAudioProcessorEditor::resized(){heading.setBounds(34,20,400,42);automatic.setBounds(570,25,110,30);for(int i=0;i<8;++i){int x=25+(i%4)*170,y=95+(i/4)*150;names[i]->setBounds(x,y,145,22);knobs[i]->setBounds(x+8,y+20,130,120);}}
