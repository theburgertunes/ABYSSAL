#include "PluginEditor.h"

AbyssalAudioProcessorEditor::AbyssalAudioProcessorEditor (AbyssalAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),
      freezeAttach (p.parameters, "freeze", freeze)
{
    setSize (760, 470);
    title.setText ("A B Y S S A L", juce::dontSendNotification);
    title.setJustificationType (juce::Justification::centred);
    title.setFont (juce::Font (juce::FontOptions (32.0f, juce::Font::bold)));
    title.setColour (juce::Label::textColourId, juce::Colour (0xffe0d9e8));
    addAndMakeVisible (title);

    subtitle.setText ("DARK AMBIENT // DEGRADATION & SPACE", juce::dontSendNotification);
    subtitle.setJustificationType (juce::Justification::centred);
    subtitle.setFont (juce::Font (juce::FontOptions (11.0f)));
    subtitle.setColour (juce::Label::textColourId, juce::Colour (0xff9d8cae));
    addAndMakeVisible (subtitle);

    setupSlider (drive, "DRIVE"); setupSlider (mix, "MIX"); setupSlider (crush, "CRUSH");
    setupSlider (hp, "HIGH-PASS"); setupSlider (lp, "LOW-PASS");
    setupSlider (delay, "DELAY"); setupSlider (feedback, "FEEDBACK");
    setupSlider (space, "SPACE"); setupSlider (mod, "DRIFT");

    driveAttach = std::make_unique<Attachment> (p.parameters, "drive", drive);
    mixAttach = std::make_unique<Attachment> (p.parameters, "mix", mix);
    crushAttach = std::make_unique<Attachment> (p.parameters, "crush", crush);
    hpAttach = std::make_unique<Attachment> (p.parameters, "hp", hp);
    lpAttach = std::make_unique<Attachment> (p.parameters, "lp", lp);
    delayAttach = std::make_unique<Attachment> (p.parameters, "delay", delay);
    feedbackAttach = std::make_unique<Attachment> (p.parameters, "feedback", feedback);
    spaceAttach = std::make_unique<Attachment> (p.parameters, "space", space);
    modAttach = std::make_unique<Attachment> (p.parameters, "mod", mod);

    freeze.setColour (juce::ToggleButton::textColourId, juce::Colour (0xffd5c9e2));
    addAndMakeVisible (freeze);
}

void AbyssalAudioProcessorEditor::setupSlider (juce::Slider& s, const juce::String& name)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 76, 20);
    s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xff9564b5));
    s.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff39313f));
    s.setColour (juce::Slider::thumbColourId, juce::Colour (0xffd5b9ec));
    s.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffe0d9e8));
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff39313f));
    s.setName (name);
    addAndMakeVisible (s);
}

void AbyssalAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff100d14));
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff21172a), 0, 0,
        juce::Colour (0xff100d14), 0, (float)getHeight(), false));
    g.fillRect (getLocalBounds());
    g.setColour (juce::Colour (0xff59436a));
    g.drawRoundedRectangle (12.0f, 12.0f, (float)getWidth()-24.0f, (float)getHeight()-24.0f, 9.0f, 1.0f);
    g.setColour (juce::Colour (0xff3d2c49));
    g.drawLine (28.0f, 88.0f, (float)getWidth()-28.0f, 88.0f, 1.0f);
}

void AbyssalAudioProcessorEditor::resized()
{
    title.setBounds (20, 20, getWidth()-40, 42);
    subtitle.setBounds (20, 61, getWidth()-40, 20);

    const int left = 35, top = 112, cellW = 138, cellH = 145, gap = 12;
    juce::Slider* sliders[] = { &drive, &mix, &crush, &hp, &lp, &delay, &feedback, &space, &mod };
    for (int i = 0; i < 9; ++i)
    {
        const int row = i / 5;
        const int col = i % 5;
        sliders[i]->setBounds (left + col * (cellW + gap), top + row * (cellH + 10), cellW, cellH);
    }
    freeze.setBounds (left, top + 2 * (cellH + 10) - 5, 180, 28);
}
