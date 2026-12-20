#include "PluginEditor.h"
#include <cmath>

namespace
{
    const juce::Colour black       (0xff080909);
    const juce::Colour panel       (0xff17191a);
    const juce::Colour steelDark   (0xff25292a);
    const juce::Colour steelLight  (0xff858b8c);
    const juce::Colour white       (0xfff2f3f1);
    const juce::Colour mutedWhite  (0xffbfc3c2);
}

void AbyssalMetalLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h,
                                                float sliderPos, float start, float end, juce::Slider&)
{
    const float size = juce::jmin ((float)w, (float)h) * 0.78f;
    const float cx = x + w * 0.5f;
    const float cy = y + h * 0.49f;
    const float r = size * 0.5f;
    const float angle = start + sliderPos * (end - start);

    // Soft cast shadow and machined outer bezel.
    g.setColour (juce::Colours::black.withAlpha (0.85f));
    g.fillEllipse (cx - r - 2.0f, cy - r + 3.0f, (r + 2.0f) * 2.0f, (r + 2.0f) * 2.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xffaeb3b2), cx-r, cy-r,
                                             juce::Colour (0xff242829), cx+r, cy+r, false));
    g.fillEllipse (cx-r, cy-r, r*2.0f, r*2.0f);
    g.setColour (juce::Colour (0xff050606));
    g.drawEllipse (cx-r+2.0f, cy-r+2.0f, (r-2.0f)*2.0f, (r-2.0f)*2.0f, 2.0f);

    // Knurled rim: fine radial machining marks.
    for (int i = 0; i < 48; ++i)
    {
        const float a = juce::MathConstants<float>::twoPi * (float)i / 48.0f;
        const float inner = r * 0.87f, outer = r * 0.96f;
        g.setColour ((i % 2 == 0 ? juce::Colour (0xffc1c5c4) : juce::Colour (0xff303536)).withAlpha (0.8f));
        g.drawLine (cx + std::cos(a)*inner, cy + std::sin(a)*inner,
                    cx + std::cos(a)*outer, cy + std::sin(a)*outer, 1.15f);
    }

    // Recessed black dial face with a subtle metallic radial gradient.
    const float faceR = r * 0.82f;
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff555b5b), cx-faceR*0.55f, cy-faceR,
                                             juce::Colour (0xff101313), cx+faceR, cy+faceR, true));
    g.fillEllipse (cx-faceR, cy-faceR, faceR*2.0f, faceR*2.0f);
    g.setColour (juce::Colour (0xff080a0a));
    g.drawEllipse (cx-faceR, cy-faceR, faceR*2.0f, faceR*2.0f, 1.5f);

    // White position arc and crisp pointer.
    juce::Path arc;
    arc.addCentredArc (cx, cy, r*0.73f, r*0.73f, 0.0f, start, end, true);
    g.setColour (juce::Colour (0xff555b5c));
    g.strokePath (arc, juce::PathStrokeType (2.0f));
    juce::Path active;
    active.addCentredArc (cx, cy, r*0.73f, r*0.73f, 0.0f, start, angle, true);
    g.setColour (white);
    g.strokePath (active, juce::PathStrokeType (2.5f));

    const float pointerR = faceR * 0.70f;
    g.setColour (white);
    g.drawLine (cx + std::cos(angle) * faceR*0.18f, cy + std::sin(angle) * faceR*0.18f,
                cx + std::cos(angle) * pointerR, cy + std::sin(angle) * pointerR, 3.0f);
    g.setColour (juce::Colour (0xffd9dddc));
    g.fillEllipse (cx-2.0f, cy-2.0f, 4.0f, 4.0f);
}

AbyssalAudioProcessorEditor::AbyssalAudioProcessorEditor (AbyssalAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p), freezeAttach (p.parameters, "freeze", freeze)
{
    setSize (1000, 650);
    setResizable (true, true);
    setResizeLimits (850, 560, 1300, 850);

    title.setText ("ABYSSAL", juce::dontSendNotification);
    title.setJustificationType (juce::Justification::centred);
    title.setFont (juce::Font (juce::FontOptions (38.0f, juce::Font::bold)));
    title.setColour (juce::Label::textColourId, white);
    addAndMakeVisible (title);

    subtitle.setText ("DARK AMBIENT   //   DEGRADATION & SPACE", juce::dontSendNotification);
    subtitle.setJustificationType (juce::Justification::centred);
    subtitle.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    subtitle.setColour (juce::Label::textColourId, mutedWhite);
    addAndMakeVisible (subtitle);

    const juce::String names[] = { "DRIVE", "MIX", "CRUSH", "HIGH-PASS", "LOW-PASS", "DELAY", "FEEDBACK", "SPACE", "DRIFT" };
    juce::Slider* sliders[] = { &drive, &mix, &crush, &hp, &lp, &delay, &feedback, &space, &mod };
    for (int i=0; i<9; ++i) setupSlider (*sliders[i], knobLabels[(size_t)i], names[i]);

    driveAttach = std::make_unique<Attachment> (p.parameters, "drive", drive);
    mixAttach = std::make_unique<Attachment> (p.parameters, "mix", mix);
    crushAttach = std::make_unique<Attachment> (p.parameters, "crush", crush);
    hpAttach = std::make_unique<Attachment> (p.parameters, "hp", hp);
    lpAttach = std::make_unique<Attachment> (p.parameters, "lp", lp);
    delayAttach = std::make_unique<Attachment> (p.parameters, "delay", delay);
    feedbackAttach = std::make_unique<Attachment> (p.parameters, "feedback", feedback);
    spaceAttach = std::make_unique<Attachment> (p.parameters, "space", space);
    modAttach = std::make_unique<Attachment> (p.parameters, "mod", mod);

    freeze.setColour (juce::ToggleButton::textColourId, white);
    freeze.setColour (juce::ToggleButton::tickColourId, white);
    freeze.setColour (juce::ToggleButton::tickDisabledColourId, mutedWhite);
    freeze.setLookAndFeel (&metalLook);
    addAndMakeVisible (freeze);

    footer.setText ("F O R G E   F R E Q U E N C Y   S T U D I O S", juce::dontSendNotification);
    footer.setJustificationType (juce::Justification::centred);
    footer.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    footer.setColour (juce::Label::textColourId, white);
    addAndMakeVisible (footer);
}

AbyssalAudioProcessorEditor::~AbyssalAudioProcessorEditor()
{
    freeze.setLookAndFeel (nullptr);
    drive.setLookAndFeel (nullptr); mix.setLookAndFeel (nullptr); crush.setLookAndFeel (nullptr);
    hp.setLookAndFeel (nullptr); lp.setLookAndFeel (nullptr); delay.setLookAndFeel (nullptr);
    feedback.setLookAndFeel (nullptr); space.setLookAndFeel (nullptr); mod.setLookAndFeel (nullptr);
}

void AbyssalAudioProcessorEditor::setupSlider (juce::Slider& s, juce::Label& label, const juce::String& name)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 88, 22);
    s.setLookAndFeel (&metalLook);
    s.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff0a0c0c));
    s.setColour (juce::Slider::textBoxTextColourId, white);
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff626969));
    s.setName (name);
    addAndMakeVisible (s);
    label.setText (name, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    label.setColour (juce::Label::textColourId, white);
    addAndMakeVisible (label);
}

void AbyssalAudioProcessorEditor::paint (juce::Graphics& g)
{
    auto b = getLocalBounds().toFloat();
    g.fillAll (black);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff303536), 0.0f, 0.0f,
                                             juce::Colour (0xff090b0b), 0.0f, b.getHeight(), false));
    g.fillRect (b);

    // Fine brushed-metal grain, neutral monochrome only.
    for (int y=0; y<getHeight(); y+=2)
    {
        const float a = (y % 14 == 0) ? 0.035f : 0.010f;
        g.setColour (juce::Colours::white.withAlpha (a));
        g.drawHorizontalLine (y, 0.0f, (float)getWidth());
    }
    g.setColour (juce::Colour (0xff050606));
    g.fillRoundedRectangle (13.0f, 13.0f, b.getWidth()-26.0f, b.getHeight()-26.0f, 18.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff333839), 0.0f, 16.0f,
                                             juce::Colour (0xff111515), 0.0f, b.getHeight()-16.0f, false));
    g.fillRoundedRectangle (16.0f, 16.0f, b.getWidth()-32.0f, b.getHeight()-32.0f, 15.0f);
    g.setColour (juce::Colour (0xff8b9291));
    g.drawRoundedRectangle (16.5f, 16.5f, b.getWidth()-33.0f, b.getHeight()-33.0f, 15.0f, 1.2f);
    g.setColour (juce::Colour (0xff070909));
    g.drawLine (48.0f, 112.0f, b.getWidth()-48.0f, 112.0f, 1.5f);
    g.setColour (juce::Colour (0xff737a79));
    g.drawLine (48.0f, 113.5f, b.getWidth()-48.0f, 113.5f, 0.7f);

    // Four recessed stainless fasteners.
    const juce::Point<float> screws[] = { {34,34}, {b.getWidth()-34,34}, {34,b.getHeight()-34}, {b.getWidth()-34,b.getHeight()-34} };
    for (auto p : screws)
    {
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xffc1c6c5), p.x-5, p.y-5,
                                                 juce::Colour (0xff252a2a), p.x+5, p.y+5, false));
        g.fillEllipse (p.x-6, p.y-6, 12, 12);
        g.setColour (juce::Colour (0xff080a0a));
        g.drawLine (p.x-3.0f, p.y+3.0f, p.x+3.0f, p.y-3.0f, 1.2f);
    }
}

void AbyssalAudioProcessorEditor::resized()
{
    const int w=getWidth(), h=getHeight();
    title.setBounds (45, 28, w-90, 48);
    subtitle.setBounds (45, 76, w-90, 22);
    const int margin=42, gap=12;
    const int cellW=(w-2*margin-4*gap)/5;
    const int knobH=155;
    juce::Slider* sliders[] = { &drive, &mix, &crush, &hp, &lp, &delay, &feedback, &space, &mod };
    for (int i=0; i<9; ++i)
    {
        const int row=i<5 ? 0 : 1;
        const int col=i<5 ? i : i-5;
        const int rowCount=row==0 ? 5 : 4;
        const int rowWidth=rowCount*cellW+(rowCount-1)*gap;
        const int left=(w-rowWidth)/2;
        const int x=left+col*(cellW+gap);
        const int y=row==0 ? 130 : 365;
        knobLabels[(size_t)i].setBounds (x, y, cellW, 24);
        sliders[i]->setBounds (x+3, y+23, cellW-6, knobH);
    }
    freeze.setBounds (margin+8, h-86, 190, 28);
    footer.setBounds (220, h-84, w-440, 26);
}
