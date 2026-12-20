#include "PluginEditor.h"

void AbyssalLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                            float sliderPos, float startAngle, float endAngle,
                                            juce::Slider&)
{
    const float size = juce::jmin ((float) width, (float) height) * 0.78f;
    const float cx = x + width * 0.5f;
    const float cy = y + height * 0.48f;
    const float r = size * 0.5f;
    const float angle = startAngle + sliderPos * (endAngle - startAngle);

    // Machined outer rim and recessed gunmetal knob.
    g.setColour (juce::Colour (0xff050506));
    g.fillEllipse (cx-r-4, cy-r-4, (r+4)*2, (r+4)*2);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff777777), cx-r, cy-r,
                                             juce::Colour (0xff090909), cx+r, cy+r, false));
    g.fillEllipse (cx-r, cy-r, r*2, r*2);
    g.setColour (juce::Colour (0xffa0a0a0));
    g.drawEllipse (cx-r+1, cy-r+1, (r-2)*2, (r-2)*2, 1.2f);
    g.setColour (juce::Colour (0xff080808));
    g.fillEllipse (cx-r*0.83f, cy-r*0.83f, r*1.66f, r*1.66f);

    juce::ColourGradient face (juce::Colour (0xff424242), cx-r*0.5f, cy-r*0.8f,
                               juce::Colour (0xff111111), cx+r*0.7f, cy+r*0.8f, true);
    g.setGradientFill (face);
    g.fillEllipse (cx-r*0.78f, cy-r*0.78f, r*1.56f, r*1.56f);

    // Fine brushed-metal highlight.
    g.setColour (juce::Colours::white.withAlpha (0.055f));
    for (int i = -5; i <= 5; ++i)
        g.drawLine (cx-r*0.55f+i*2.0f, cy-r*0.38f, cx+r*0.48f+i*2.0f, cy+r*0.38f, 0.45f);

    // White position marker, with no coloured accent.
    const float pointerLength = r * 0.76f;
    juce::Path pointer;
    pointer.addRoundedRectangle (-2.0f, -pointerLength, 4.0f, r*0.23f, 1.5f);
    g.setColour (juce::Colour (0xfff0f0f0));
    g.fillPath (pointer, juce::AffineTransform::rotation (angle).translated (cx, cy));
}

AbyssalAudioProcessorEditor::AbyssalAudioProcessorEditor (AbyssalAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),
      freezeAttach (p.parameters, "freeze", freeze)
{
    setSize (1000, 570);
    setLookAndFeel (&abyssalLook);

    title.setText ("A B Y S S A L", juce::dontSendNotification);
    title.setJustificationType (juce::Justification::centred);
    title.setFont (juce::Font (juce::FontOptions (43.0f, juce::Font::bold)));
    title.setColour (juce::Label::textColourId, juce::Colour (0xfff4f4f4));
    addAndMakeVisible (title);

    subtitle.setText ("D A R K   A M B I E N T     //     D E G R A D A T I O N   &   S P A C E", juce::dontSendNotification);
    subtitle.setJustificationType (juce::Justification::centred);
    subtitle.setFont (juce::Font (juce::FontOptions (12.0f)));
    subtitle.setColour (juce::Label::textColourId, juce::Colour (0xffeeeeee));
    addAndMakeVisible (subtitle);

    footer.setText ("F O R G E   F R E Q U E N C Y   S T U D I O S", juce::dontSendNotification);
    footer.setJustificationType (juce::Justification::centred);
    footer.setFont (juce::Font (juce::FontOptions (13.0f)));
    footer.setColour (juce::Label::textColourId, juce::Colour (0xfff0f0f0));
    addAndMakeVisible (footer);

    setupSlider (drive, knobLabels[0], "DRIVE");
    setupSlider (mix, knobLabels[1], "MIX");
    setupSlider (crush, knobLabels[2], "CRUSH");
    setupSlider (hp, knobLabels[3], "HIGH-PASS");
    setupSlider (lp, knobLabels[4], "LOW-PASS");
    setupSlider (delay, knobLabels[5], "DELAY");
    setupSlider (feedback, knobLabels[6], "FEEDBACK");
    setupSlider (space, knobLabels[7], "SPACE");
    setupSlider (mod, knobLabels[8], "DRIFT");

    driveAttach = std::make_unique<Attachment> (p.parameters, "drive", drive);
    mixAttach = std::make_unique<Attachment> (p.parameters, "mix", mix);
    crushAttach = std::make_unique<Attachment> (p.parameters, "crush", crush);
    hpAttach = std::make_unique<Attachment> (p.parameters, "hp", hp);
    lpAttach = std::make_unique<Attachment> (p.parameters, "lp", lp);
    delayAttach = std::make_unique<Attachment> (p.parameters, "delay", delay);
    feedbackAttach = std::make_unique<Attachment> (p.parameters, "feedback", feedback);
    spaceAttach = std::make_unique<Attachment> (p.parameters, "space", space);
    modAttach = std::make_unique<Attachment> (p.parameters, "mod", mod);

    freeze.setColour (juce::ToggleButton::textColourId, juce::Colour (0xfff2f2f2));
    freeze.setColour (juce::ToggleButton::tickColourId, juce::Colour (0xfff2f2f2));
    freeze.setColour (juce::ToggleButton::tickDisabledColourId, juce::Colour (0xff777777));
    addAndMakeVisible (freeze);
}

AbyssalAudioProcessorEditor::~AbyssalAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

void AbyssalAudioProcessorEditor::setupSlider (juce::Slider& s, juce::Label& label, const juce::String& name)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 94, 24);
    s.setLookAndFeel (&abyssalLook);
    s.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff080808));
    s.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xfff2f2f2));
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff777777));
    s.setName (name);
    addAndMakeVisible (s);

    label.setText (name, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::Font (juce::FontOptions (14.0f, juce::Font::bold)));
    label.setColour (juce::Label::textColourId, juce::Colour (0xfff3f3f3));
    addAndMakeVisible (label);
}

void AbyssalAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff050505));
    auto b = getLocalBounds().toFloat();

    // Layered matte-black brushed-metal plate.
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff292929), 0, 0,
                                             juce::Colour (0xff090909), 0, (float)getHeight(), false));
    g.fillRoundedRectangle (b.reduced (5.0f), 18.0f);
    for (int y = 8; y < getHeight()-8; y += 2)
    {
        g.setColour (juce::Colours::white.withAlpha ((y % 10 == 0) ? 0.025f : 0.009f));
        g.drawHorizontalLine (y, 10.0f, (float)getWidth()-10.0f);
    }

    auto panel = b.reduced (22.0f);
    g.setColour (juce::Colour (0xff777777));
    g.drawRoundedRectangle (panel, 13.0f, 1.2f);
    g.setColour (juce::Colour (0xff090909));
    g.drawRoundedRectangle (panel.reduced (3.0f), 11.0f, 1.0f);

    // Angular inset frame, monochrome machined edge.
    juce::Path frame;
    frame.startNewSubPath (88, 30); frame.lineTo (getWidth()-88, 30);
    frame.lineTo (getWidth()-28, 88); frame.lineTo (getWidth()-28, getHeight()-88);
    frame.lineTo (getWidth()-88, getHeight()-28); frame.lineTo (88, getHeight()-28);
    frame.lineTo (28, getHeight()-88); frame.lineTo (28, 88); frame.closeSubPath();
    g.setColour (juce::Colour (0xffa0a0a0).withAlpha (0.72f));
    g.strokePath (frame, juce::PathStrokeType (1.1f));

    // Four understated screw heads.
    for (auto pt : { juce::Point<float>(28,28), juce::Point<float>((float)getWidth()-28,28),
                     juce::Point<float>(28,(float)getHeight()-28),
                     juce::Point<float>((float)getWidth()-28,(float)getHeight()-28) })
    {
        g.setColour (juce::Colour (0xff080808)); g.fillEllipse (pt.x-12, pt.y-12, 24, 24);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xffaaaaaa), pt.x-7, pt.y-8,
                                                 juce::Colour (0xff333333), pt.x+8, pt.y+9, false));
        g.fillEllipse (pt.x-9, pt.y-9, 18, 18);
        g.setColour (juce::Colour (0xff111111)); g.drawLine (pt.x-4, pt.y-4, pt.x+4, pt.y+4, 2.0f);
        g.drawLine (pt.x+4, pt.y-4, pt.x-4, pt.y+4, 2.0f);
    }

    g.setColour (juce::Colour (0xffc7c7c7));
    g.drawLine (55, 116, getWidth()-55, 116, 1.0f);
    g.drawLine (55, getHeight()-43, getWidth()-55, getHeight()-43, 1.0f);
}

void AbyssalAudioProcessorEditor::resized()
{
    title.setBounds (70, 24, getWidth()-140, 55);
    subtitle.setBounds (90, 78, getWidth()-180, 24);

    const int cellW = 166, cellH = 178, gap = 22;
    const int left = 43, top = 128;
    juce::Slider* sliders[] = { &drive, &mix, &crush, &hp, &lp, &delay, &feedback, &space, &mod };
    for (int i = 0; i < 9; ++i)
    {
        const int row = i / 5;
        const int col = i % 5;
        const int x = left + col * (cellW + gap);
        const int y = top + row * (cellH + 10);
        knobLabels[(size_t)i].setBounds (x, y, cellW, 24);
        sliders[i]->setBounds (x, y + 22, cellW, 145);
    }
    freeze.setBounds (82, getHeight()-66, 220, 30);
    footer.setBounds (getWidth()/2-230, getHeight()-42, 460, 24);
}
