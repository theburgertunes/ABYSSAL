
#include "PluginEditor.h"
#include <cmath>

class AbyssalMetalLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g, int x, int y,
                           int width, int height, float sliderPos,
                           float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider&) override
    {
        const float size = juce::jmin ((float) width, (float) height) * 0.72f;
        const float cx = x + width * 0.5f;
        const float cy = y + height * 0.48f;
        const float r = size * 0.5f;
        const float angle = rotaryStartAngle +
                            sliderPos * (rotaryEndAngle - rotaryStartAngle);

        // Shadow
        g.setColour (juce::Colours::black.withAlpha (0.8f));
        g.fillEllipse (cx - r + 2, cy - r + 5, size, size);

        // Outer metallic bezel
        g.setGradientFill (juce::ColourGradient (
            juce::Colour (0xff777777), cx, cy - r,
            juce::Colour (0xff171717), cx, cy + r, false));
        g.fillEllipse (cx - r, cy - r, size, size);

        // Machined outer ring
        g.setColour (juce::Colour (0xffaaaaaa));
        g.drawEllipse (cx - r + 2, cy - r + 2,
                       size - 4, size - 4, 1.2f);

        // Knurling / radial machining marks
        for (int i = 0; i < 48; ++i)
        {
            const float a = juce::MathConstants<float>::twoPi *
                            (float) i / 48.0f;

            const float r1 = r * 0.88f;
            const float r2 = r * 0.98f;

            g.setColour (juce::Colour (0xffc0c0c0).withAlpha (0.65f));

            g.drawLine (cx + std::cos (a) * r1,
                        cy + std::sin (a) * r1,
                        cx + std::cos (a) * r2,
                        cy + std::sin (a) * r2, 1.0f);
        }

        // Recessed dial face
        const float faceR = r * 0.82f;

        g.setGradientFill (juce::ColourGradient (
            juce::Colour (0xff444444), cx, cy - faceR,
            juce::Colour (0xff090909), cx, cy + faceR, false));

        g.fillEllipse (cx - faceR, cy - faceR,
                       faceR * 2, faceR * 2);

        g.setColour (juce::Colour (0xff888888));
        g.drawEllipse (cx - faceR, cy - faceR,
                       faceR * 2, faceR * 2, 1.0f);

        // White position indicator
        const float pointerLength = faceR * 0.72f;

        g.setColour (juce::Colours::white);
        g.drawLine (cx, cy,
                    cx + std::cos (angle) * pointerLength,
                    cy + std::sin (angle) * pointerLength, 3.0f);

        g.setColour (juce::Colour (0xffeeeeee));
        g.fillEllipse (cx - 3, cy - 3, 6, 6);
    }
};

AbyssalAudioProcessorEditor::AbyssalAudioProcessorEditor
    (AbyssalAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),
      freezeAttach (p.parameters, "freeze", freeze)
{
    setSize (1000, 650);

    setLookAndFeel (&metalLook);

    title.setText ("A B Y S S A L", juce::dontSendNotification);
    title.setJustificationType (juce::Justification::centred);
    title.setFont (juce::Font (juce::FontOptions (34.0f, juce::Font::bold)));
    title.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (title);

    subtitle.setText ("FORGE FREQUENCY  //  DARK AMBIENT : DEGRADATION & SPACE",
                      juce::dontSendNotification);
    subtitle.setJustificationType (juce::Justification::centred);
    subtitle.setFont (juce::Font (juce::FontOptions (10.5f)));
    subtitle.setColour (juce::Label::textColourId,
                        juce::Colour (0xffcccccc));
    addAndMakeVisible (subtitle);

    setupSlider (drive, knobLabels[0], "DRIVE");
    setupSlider (mix, knobLabels[1], "MIX");
    setupSlider (crush, knobLabels[2], "CRUSH");
    setupSlider (hp, knobLabels[3], "HIGH-PASS");
    setupSlider (lp, knobLabels[4], "LOW-PASS");
    setupSlider (delay, knobLabels[5], "DELAY");
    setupSlider (feedback, knobLabels[6], "FEEDBACK");
    setupSlider (space, knobLabels[7], "SPACE");
    setupSlider (mod, knobLabels[8], "DRIFT");

    driveAttach = std::make_unique<Attachment>(p.parameters, "drive", drive);
    mixAttach = std::make_unique<Attachment>(p.parameters, "mix", mix);
    crushAttach = std::make_unique<Attachment>(p.parameters, "crush", crush);
    hpAttach = std::make_unique<Attachment>(p.parameters, "hp", hp);
    lpAttach = std::make_unique<Attachment>(p.parameters, "lp", lp);
    delayAttach = std::make_unique<Attachment>(p.parameters, "delay", delay);
    feedbackAttach = std::make_unique<Attachment>(p.parameters, "feedback", feedback);
    spaceAttach = std::make_unique<Attachment>(p.parameters, "space", space);
    modAttach = std::make_unique<Attachment>(p.parameters, "mod", mod);

    freeze.setColour (juce::ToggleButton::textColourId,
                      juce::Colours::white);
    freeze.setColour (juce::ToggleButton::tickColourId,
                      juce::Colours::white);
    freeze.setColour (juce::ToggleButton::tickDisabledColourId,
                      juce::Colour (0xff555555));

    addAndMakeVisible (freeze);
}

AbyssalAudioProcessorEditor::~AbyssalAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

void AbyssalAudioProcessorEditor::setupSlider
    (juce::Slider& s, juce::Label& label, const juce::String& name)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 82, 21);

    s.setColour (juce::Slider::rotarySliderFillColourId,
                 juce::Colour (0xffeeeeee));
    s.setColour (juce::Slider::rotarySliderOutlineColourId,
                 juce::Colour (0xff555555));
    s.setColour (juce::Slider::thumbColourId,
                 juce::Colours::white);

    s.setColour (juce::Slider::textBoxBackgroundColourId,
                 juce::Colour (0xff111111));
    s.setColour (juce::Slider::textBoxTextColourId,
                 juce::Colours::white);
    s.setColour (juce::Slider::textBoxOutlineColourId,
                 juce::Colour (0xff777777));

    s.setName (name);
    addAndMakeVisible (s);

    label.setText (name, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::Font (juce::FontOptions (11.5f,
                                                  juce::Font::bold)));
    label.setColour (juce::Label::textColourId,
                     juce::Colours::white);
    addAndMakeVisible (label);
}

void AbyssalAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff101010));

    auto bounds = getLocalBounds().toFloat();

    g.setGradientFill (juce::ColourGradient (
        juce::Colour (0xff383838), 0.0f, 0.0f,
        juce::Colour (0xff141414), 0.0f, (float)getHeight(), false));

    g.fillRoundedRectangle (bounds.reduced (12.0f), 12.0f);

    // Brushed metal texture
    for (int y = 15; y < getHeight() - 15; y += 3)
    {
        g.setColour (juce::Colours::white.withAlpha (
            y % 12 == 0 ? 0.035f : 0.012f));

        g.drawHorizontalLine (y, 15.0f, (float)getWidth() - 15.0f);
    }

    // Machined panel border
    g.setColour (juce::Colour (0xff777777));
    g.drawRoundedRectangle (14.0f, 14.0f,
                            (float)getWidth() - 28.0f,
                            (float)getHeight() - 28.0f,
                            11.0f, 1.2f);

    // Header divider
    g.setColour (juce::Colour (0xff777777));
    g.drawLine (35.0f, 105.0f,
                (float)getWidth() - 35.0f, 105.0f, 1.0f);

    // Four metal screws
    const float screwPositions[4][2] = {
        {27.0f, 27.0f},
        {(float)getWidth() - 27.0f, 27.0f},
        {27.0f, (float)getHeight() - 27.0f},
        {(float)getWidth() - 27.0f,
         (float)getHeight() - 27.0f}
    };

    for (auto& pos : screwPositions)
    {
        g.setColour (juce::Colour (0xff090909));
        g.fillEllipse (pos[0] - 5, pos[1] - 5, 10, 10);

        g.setColour (juce::Colour (0xffaaaaaa));
        g.drawEllipse (pos[0] - 5, pos[1] - 5, 10, 10, 1.0f);

        g.drawLine (pos[0] - 3, pos[1] + 3,
                    pos[0] + 3, pos[1] - 3, 1.0f);
    }

    // Studio branding
    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (juce::FontOptions (10.0f,
                                              juce::Font::bold)));

    g.drawFittedText ("F O R G E   F R E Q U E N C Y   S T U D I O S",
                      20, getHeight() - 35, getWidth() - 40, 20,
                      juce::Justification::centred, 1);
}

void AbyssalAudioProcessorEditor::resized()
{
    title.setBounds (25, 25, getWidth() - 50, 42);
    subtitle.setBounds (25, 67, getWidth() - 50, 20);

    const int left = 34;
    const int top = 120;
    const int cellW = 170;
    const int cellH = 190;
    const int gap = 18;

    juce::Slider* sliders[] = {
        &drive, &mix, &crush, &hp, &lp,
        &delay, &feedback, &space, &mod
    };

    for (int i = 0; i < 9; ++i)
    {
        const int row = i / 5;
        const int col = i % 5;

        const int x = left + col * (cellW + gap);
        const int y = top + row * (cellH + 10);

        knobLabels[(size_t)i].setBounds (x, y, cellW, 22);
        sliders[i]->setBounds (x, y + 23, cellW, 155);
    }

    freeze.setBounds (left + 2, getHeight() - 65, 190, 27);
}
