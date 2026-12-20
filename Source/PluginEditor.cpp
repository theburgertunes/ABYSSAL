#include "PluginEditor.h"

AbyssalAudioProcessorEditor::AbyssalAudioProcessorEditor (AbyssalAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),
      freezeAttach (p.parameters, "freeze", freeze)
{
    setSize (900, 560);

    title.setText ("A B Y S S A L", juce::dontSendNotification);
    title.setJustificationType (juce::Justification::centred);
    title.setFont (juce::Font (juce::FontOptions (34.0f, juce::Font::bold)));
    title.setColour (juce::Label::textColourId, juce::Colour (0xffe7e5eb));
    addAndMakeVisible (title);

    subtitle.setText ("FORGE FREQUENCY     //     DARK AMBIENT : DEGRADATION & SPACE", juce::dontSendNotification);
    subtitle.setJustificationType (juce::Justification::centred);
    subtitle.setFont (juce::Font (juce::FontOptions (10.5f)));
    subtitle.setColour (juce::Label::textColourId, juce::Colour (0xffaaa5b2));
    addAndMakeVisible (subtitle);

    setupSlider (drive,    knobLabels[0], "DRIVE");
    setupSlider (mix,      knobLabels[1], "MIX");
    setupSlider (crush,    knobLabels[2], "CRUSH");
    setupSlider (hp,       knobLabels[3], "HIGH-PASS");
    setupSlider (lp,       knobLabels[4], "LOW-PASS");
    setupSlider (delay,    knobLabels[5], "DELAY");
    setupSlider (feedback, knobLabels[6], "FEEDBACK");
    setupSlider (space,    knobLabels[7], "SPACE");
    setupSlider (mod,      knobLabels[8], "DRIFT");

    driveAttach = std::make_unique<Attachment> (p.parameters, "drive", drive);
    mixAttach = std::make_unique<Attachment> (p.parameters, "mix", mix);
    crushAttach = std::make_unique<Attachment> (p.parameters, "crush", crush);
    hpAttach = std::make_unique<Attachment> (p.parameters, "hp", hp);
    lpAttach = std::make_unique<Attachment> (p.parameters, "lp", lp);
    delayAttach = std::make_unique<Attachment> (p.parameters, "delay", delay);
    feedbackAttach = std::make_unique<Attachment> (p.parameters, "feedback", feedback);
    spaceAttach = std::make_unique<Attachment> (p.parameters, "space", space);
    modAttach = std::make_unique<Attachment> (p.parameters, "mod", mod);

    freeze.setColour (juce::ToggleButton::textColourId, juce::Colour (0xffe5dce9));
    freeze.setColour (juce::ToggleButton::tickColourId, juce::Colour (0xffb77be0));
    freeze.setColour (juce::ToggleButton::tickDisabledColourId, juce::Colour (0xff655b6c));
    freeze.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    addAndMakeVisible (freeze);
}

void AbyssalAudioProcessorEditor::setupSlider (juce::Slider& s, juce::Label& label, const juce::String& name)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 82, 21);
    s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffa879d0));
    s.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff514b58));
    s.setColour (juce::Slider::thumbColourId, juce::Colour (0xffe5c9f5));
    s.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff17171b));
    s.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffe8e4ed));
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff4a4650));
    s.setName (name);
    addAndMakeVisible (s);

    label.setText (name, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    label.setColour (juce::Label::textColourId, juce::Colour (0xffd9d4df));
    addAndMakeVisible (label);
}

void AbyssalAudioProcessorEditor::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();
    g.fillAll (juce::Colour (0xff111115));

    // Matte-black metal base with restrained vertical brushed-metal variation.
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff29292d), 0.0f, 0.0f,
        juce::Colour (0xff111115), 0.0f, (float)getHeight(), false));
    g.fillRect (bounds);
    for (int y = 0; y < getHeight(); y += 3)
    {
        const float alpha = (y % 12 == 0) ? 0.035f : 0.012f;
        g.setColour (juce::Colours::white.withAlpha (alpha));
        g.drawHorizontalLine (y, 0.0f, (float)getWidth());
    }

    // Recessed panel and fine machined edge.
    g.setColour (juce::Colour (0xff08080a));
    g.fillRoundedRectangle (12.0f, 12.0f, (float)getWidth() - 24.0f, (float)getHeight() - 24.0f, 13.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff303036), 0.0f, 15.0f,
        juce::Colour (0xff17171c), 0.0f, (float)getHeight() - 15.0f, false));
    g.fillRoundedRectangle (14.0f, 14.0f, (float)getWidth() - 28.0f, (float)getHeight() - 28.0f, 11.0f);
    g.setColour (juce::Colour (0xff57535d));
    g.drawRoundedRectangle (14.5f, 14.5f, (float)getWidth() - 29.0f, (float)getHeight() - 29.0f, 11.0f, 1.0f);
    g.setColour (juce::Colour (0xff09090c));
    g.drawLine (35.0f, 105.0f, (float)getWidth() - 35.0f, 105.0f, 1.0f);
    g.setColour (juce::Colour (0xff51445c));
    g.drawLine (35.0f, 106.0f, (float)getWidth() - 35.0f, 106.0f, 0.6f);
}

void AbyssalAudioProcessorEditor::resized()
{
    title.setBounds (25, 25, getWidth() - 50, 42);
    subtitle.setBounds (25, 67, getWidth() - 50, 20);

    const int left = 34, top = 124, cellW = 150, cellH = 174, gap = 18;
    juce::Slider* sliders[] = { &drive, &mix, &crush, &hp, &lp, &delay, &feedback, &space, &mod };
    for (int i = 0; i < 9; ++i)
    {
        const int row = i / 5;
        const int col = i % 5;
        const int x = left + col * (cellW + gap);
        const int y = top + row * (cellH + 22);
        knobLabels[(size_t)i].setBounds (x, y, cellW, 22);
        sliders[i]->setBounds (x, y + 23, cellW, 143);
    }
    freeze.setBounds (left + 2, getHeight() - 55, 190, 27);
}
