#include "PluginProcessor.h"
#include "PluginEditor.h"

using APF = juce::AudioParameterFloat;

static juce::AudioProcessorValueTreeState::ParameterLayout makeParams()
{
    juce::AudioProcessorValueTreeState::ParameterLayout p;

    p.add(std::make_unique<juce::AudioParameterBool>(
        "AUTO", "Auto", true));

    p.add(std::make_unique<APF>(
        "INPUT", "Input",
        juce::NormalisableRange<float>(-18, 18, .1f), 0));

    p.add(std::make_unique<APF>(
        "COMP", "Compression",
        juce::NormalisableRange<float>(0, 100, .1f), 45));

    p.add(std::make_unique<APF>(
        "PRES", "Presence",
        juce::NormalisableRange<float>(-12, 12, .1f), 2));

    p.add(std::make_unique<APF>(
        "AIR", "Air",
        juce::NormalisableRange<float>(-12, 12, .1f), 1));

    p.add(std::make_unique<APF>(
        "DEESS", "De-Esser",
        juce::NormalisableRange<float>(0, 100, .1f), 30));

    p.add(std::make_unique<APF>(
        "SAT", "Saturation",
        juce::NormalisableRange<float>(0, 100, .1f), 10));

    p.add(std::make_unique<APF>(
        "REVERB", "Reverb",
        juce::NormalisableRange<float>(0, 100, .1f), 10));

    p.add(std::make_unique<APF>(
        "OUTPUT", "Output",
        juce::NormalisableRange<float>(-18, 12, .1f), 0));

    return p;
}

WTVocalStudioAudioProcessor::WTVocalStudioAudioProcessor()
    : AudioProcessor(
        BusesProperties()
            .withInput("Input", juce::AudioChannelSet::stereo(), true)
            .withOutput("Output", juce::AudioChannelSet::stereo(), true)
    ),
    apvts(*this, nullptr, "PARAMETERS", makeParams())
{
}

void WTVocalStudioAudioProcessor::prepareToPlay(double sr, int block)
{
    juce::dsp::ProcessSpec spec{
        sr,
        (juce::uint32)block,
        (juce::uint32)getTotalNumOutputChannels()
    };

    presence.prepare(spec);
    air.prepare(spec);

    presence.reset();
    air.reset();
    reverb.reset();

    auto rp = reverb.getParameters();

    rp.roomSize = .35f;
    rp.damping = .6f;
    rp.wetLevel = .15f;
    rp.dryLevel = .85f;

    reverb.setParameters(rp);

    env = 0;
}

bool WTVocalStudioAudioProcessor::isBusesLayoutSupported(
    const BusesLayout& l) const
{
    auto i = l.getMainInputChannelSet();
    auto o = l.getMainOutputChannelSet();

    return i == o &&
        (o == juce::AudioChannelSet::mono() ||
         o == juce::AudioChannelSet::stereo());
}

void WTVocalStudioAudioProcessor::processBlock(
    juce::AudioBuffer<float>& b,
    juce::MidiBuffer&)
{
    juce::ScopedNoDenormals n;

    const int chs = b.getNumChannels();
    const int ns = b.getNumSamples();

    if (!chs)
        return;

    auto v = [this](const char* id)
    {
        return apvts.getRawParameterValue(id)->load();
    };

    bool a = v("AUTO") > .5f;

    float comp = (a ? 52 : v("COMP")) / 100.f;
    float pr = a ? 2 : v("PRES");
    float ar = a ? 1 : v("AIR");
    float ds = (a ? 32 : v("DEESS")) / 100.f;
    float sat = (a ? 10 : v("SAT")) / 100.f;
    float rv = (a ? 10 : v("REVERB")) / 100.f;

    float ig = juce::Decibels::decibelsToGain(v("INPUT"));
    float og = juce::Decibels::decibelsToGain(v("OUTPUT"));

    auto pc = juce::dsp::IIR::Coefficients<float>::makePeakFilter(
        getSampleRate(),
        3500,
        .85,
        juce::Decibels::decibelsToGain(pr)
    );

    auto ac = juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        getSampleRate(),
        9500,
        .7,
        juce::Decibels::decibelsToGain(ar)
    );

    // Correção: atribuição pelos coeficientes públicos do filtro.
    presence.coefficients = pc;
    air.coefficients = ac;

    for (int s = 0; s < ns; ++s)
    {
        float peak = 0;

        for (int c = 0; c < chs; ++c)
        {
            peak = juce::jmax(
                peak,
                std::abs(b.getSample(c, s) * ig)
            );
        }

        float coeff = peak > env ? .995f : .9995f;

        env = coeff * env + (1 - coeff) * peak;

        float gr = env > .22f
            ? std::pow(.22f / juce::jmax(env, .0001f), comp * .7f)
            : 1.f;

        for (int c = 0; c < chs; ++c)
        {
            float x = b.getSample(c, s) * ig * gr;

            x = presence.processSample(x);
            x = air.processSample(x);

            float ax = std::abs(x);

            if (ax > .5f)
            {
                x *= 1 - ds * juce::jlimit(
                    0.f,
                    .6f,
                    (ax - .5f) * 1.5f
                );
            }

            if (sat > 0)
            {
                x = (1 - sat * .3f) * x +
                    sat * .3f * std::tanh(x * (1 + sat * 2));
            }

            b.setSample(c, s, x * og);
        }
    }

    if (chs == 2 && rv > 0)
    {
        juce::dsp::AudioBlock<float> block(b);

        juce::dsp::ProcessContextReplacing<float> ctx(block);

        auto rp = reverb.getParameters();

        rp.wetLevel = rv * .3f;
        rp.dryLevel = 1 - rv * .12f;

        reverb.setParameters(rp);

        reverb.process(ctx);
    }
}

juce::AudioProcessorEditor*
WTVocalStudioAudioProcessor::createEditor()
{
    return new WTVocalStudioAudioProcessorEditor(*this);
}

void WTVocalStudioAudioProcessor::getStateInformation(
    juce::MemoryBlock& d)
{
    auto x = apvts.copyState().createXml();

    copyXmlToBinary(*x, d);
}

void WTVocalStudioAudioProcessor::setStateInformation(
    const void* d,
    int s)
{
    std::unique_ptr<juce::XmlElement> x(getXmlFromBinary(d, s));

    if (x && x->hasTagName(apvts.state.getType()))
    {
        apvts.replaceState(juce::ValueTree::fromXml(*x));
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new WTVocalStudioAudioProcessor();
}
