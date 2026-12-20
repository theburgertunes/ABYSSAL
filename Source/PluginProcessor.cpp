#include "PluginProcessor.h"
#include "PluginEditor.h"

AbyssalAudioProcessor::AbyssalAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "ABYSSAL_STATE", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout AbyssalAudioProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    p.push_back (std::make_unique<AudioParameterFloat> ("drive", "Drive", NormalisableRange<float> (0.0f, 30.0f, 0.01f), 12.0f));
    p.push_back (std::make_unique<AudioParameterFloat> ("mix", "Mix", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 65.0f));
    p.push_back (std::make_unique<AudioParameterFloat> ("crush", "Crush", NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.15f));
    p.push_back (std::make_unique<AudioParameterFloat> ("hp", "High-pass", NormalisableRange<float> (20.0f, 1200.0f, 1.0f, 0.35f), 35.0f));
    p.push_back (std::make_unique<AudioParameterFloat> ("lp", "Low-pass", NormalisableRange<float> (500.0f, 18000.0f, 1.0f, 0.35f), 6500.0f));
    p.push_back (std::make_unique<AudioParameterFloat> ("delay", "Delay", NormalisableRange<float> (0.0f, 1200.0f, 1.0f), 420.0f));
    p.push_back (std::make_unique<AudioParameterFloat> ("feedback", "Feedback", NormalisableRange<float> (0.0f, 0.92f, 0.001f), 0.48f));
    p.push_back (std::make_unique<AudioParameterFloat> ("space", "Space", NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.72f));
    p.push_back (std::make_unique<AudioParameterFloat> ("mod", "Drift", NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.25f));
    p.push_back (std::make_unique<AudioParameterBool> ("freeze", "Freeze", false));
    return { p.begin(), p.end() };
}

void AbyssalAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock, 1 };
    for (auto* f : { &highPassL, &highPassR, &lowPassL, &lowPassR })
        f->prepare (spec);

    highPassL.setType (juce::dsp::StateVariableTPTFilterType::highpass);
    highPassR.setType (juce::dsp::StateVariableTPTFilterType::highpass);
    lowPassL.setType (juce::dsp::StateVariableTPTFilterType::lowpass);
    lowPassR.setType (juce::dsp::StateVariableTPTFilterType::lowpass);

    const int maxDelay = (int) (sampleRate * 1.5) + samplesPerBlock + 1;
    delayBuffer.setSize (2, maxDelay);
    delayBuffer.clear();
    delayWritePosition = 0;

    reverb.reset();
    reverbParams.roomSize = 0.92f;
    reverbParams.damping = 0.78f;
    reverbParams.wetLevel = 0.35f;
    reverbParams.dryLevel = 0.0f;
    reverbParams.width = 1.0f;
    reverb.setParameters (reverbParams);
}

void AbyssalAudioProcessor::releaseResources()
{
    delayBuffer.setSize (0, 0);
}

bool AbyssalAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& in = layouts.getMainInputChannelSet();
    const auto& out = layouts.getMainOutputChannelSet();
    return in == out && (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo());
}

void AbyssalAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = juce::jmin (2, getTotalNumInputChannels());
    const int n = buffer.getNumSamples();

    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, n);

    const float drive = parameters.getRawParameterValue ("drive")->load();
    const float wet = parameters.getRawParameterValue ("mix")->load() * 0.01f;
    const float crush = parameters.getRawParameterValue ("crush")->load();
    const float hp = parameters.getRawParameterValue ("hp")->load();
    const float lp = parameters.getRawParameterValue ("lp")->load();
    const float delayMs = parameters.getRawParameterValue ("delay")->load();
    const float feedback = parameters.getRawParameterValue ("feedback")->load();
    const float space = parameters.getRawParameterValue ("space")->load();
    const float drift = parameters.getRawParameterValue ("mod")->load();
    const bool freeze = parameters.getRawParameterValue ("freeze")->load() > 0.5f;

    highPassL.setCutoffFrequency (hp); highPassR.setCutoffFrequency (hp);
    lowPassL.setCutoffFrequency (lp); lowPassR.setCutoffFrequency (lp);

    reverbParams.wetLevel = 0.08f + space * 0.72f;
    reverbParams.roomSize = 0.35f + space * 0.64f;
    reverbParams.damping = 0.35f + (1.0f - space) * 0.55f;
    reverb.setParameters (reverbParams);

    const int delaySamples = juce::jlimit (1, delayBuffer.getNumSamples() - 1,
        (int) (currentSampleRate * (delayMs / 1000.0f)));
    const float gain = juce::Decibels::decibelsToGain (drive);
    const float crushStep = 1.0f + crush * 95.0f;
    const float driftRate = 0.0007f + drift * 0.006f;

    for (int i = 0; i < n; ++i)
    {
        const float slowWobble = std::sin ((float) (juce::Time::getMillisecondCounterHiRes() * driftRate) + (float)i * 0.00015f) * drift * 0.012f;
        for (int ch = 0; ch < channels; ++ch)
        {
            float* data = buffer.getWritePointer (ch);
            const float dry = data[i];
            float x = dry * gain;

            // Asymmetric soft clipping for a dense, aggressive harmonic edge.
            x = std::tanh (x * (1.0f + drive * 0.11f) + slowWobble);
            // Optional sample-rate/bit-depth style degradation.
            if (crush > 0.0001f)
                x = std::round (x * (1.0f + (1.0f - crush) * 1800.0f)) /
                    (1.0f + (1.0f - crush) * 1800.0f);

            auto& hpFilter = (ch == 0 ? highPassL : highPassR);
            auto& lpFilter = (ch == 0 ? lowPassL : lowPassR);
            x = hpFilter.processSample (0, x);
            x = lpFilter.processSample (0, x);

            const int readPosition = (delayWritePosition - delaySamples + delayBuffer.getNumSamples()) % delayBuffer.getNumSamples();
            const float delayed = delayBuffer.getSample (ch, readPosition);
            const float inputToDelay = freeze ? 0.0f : x;
            delayBuffer.setSample (ch, delayWritePosition, inputToDelay + delayed * feedback);
            x += delayed * (0.15f + space * 0.45f);
            data[i] = dry * (1.0f - wet) + x * wet;
        }

        delayWritePosition = (delayWritePosition + 1) % delayBuffer.getNumSamples();
    }

    if (channels == 2)
    {
        juce::dsp::AudioBlock<float> block (buffer);
        juce::dsp::ProcessContextReplacing<float> context (block);
        reverb.process (context);
    }
    else if (channels == 1)
    {
        // JUCE's reverb supports stereo buffers; mono still receives the distortion, filters and delay.
    }
}

juce::AudioProcessorEditor* AbyssalAudioProcessor::createEditor()
{
    return new AbyssalAudioProcessorEditor (*this);
}

void AbyssalAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void AbyssalAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AbyssalAudioProcessor();
}
