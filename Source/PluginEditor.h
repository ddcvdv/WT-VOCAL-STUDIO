#pragma once
#include "PluginProcessor.h"
class WTVocalStudioAudioProcessorEditor:public juce::AudioProcessorEditor{
public: explicit WTVocalStudioAudioProcessorEditor(WTVocalStudioAudioProcessor&);
 void paint(juce::Graphics&)override; void resized()override;
private: WTVocalStudioAudioProcessor& p; juce::Label heading; juce::ToggleButton automatic;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> autoAtt;
 std::vector<std::unique_ptr<juce::Slider>> knobs;
 std::vector<std::unique_ptr<juce::Label>> names;
 std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> atts;
};
