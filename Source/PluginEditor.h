#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <array>

class AbyssalAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit AbyssalAudioProcessorEditor (AbyssalAudioProcessor&);
    ~AbyssalAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    AbyssalAudioProcessor& audioProcessor;
    juce::Label title, subtitle;
    juce::Slider drive, mix, crush, hp, lp, delay, feedback, space, mod;
    std::array<juce::Label, 9> knobLabels;
    juce::ToggleButton freeze { "TAPE FREEZE" };

    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> driveAttach, mixAttach, crushAttach, hpAttach, lpAttach,
        delayAttach, feedbackAttach, spaceAttach, modAttach;
    juce::AudioProcessorValueTreeState::ButtonAttachment freezeAttach;

    void setupSlider (juce::Slider&, juce::Label&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AbyssalAudioProcessorEditor)
};
