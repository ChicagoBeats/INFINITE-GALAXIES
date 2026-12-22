#include "PluginProcessor.h"
#include <algorithm>
#include <cmath>

namespace
{
constexpr float kPi = 3.14159265358979323846f;

float clampf (float v, float lo, float hi) { return std::max (lo, std::min (hi, v)); }

double midiFreq (int note) { return 440.0 * std::pow (2.0, (note - 69) / 12.0); }

// PolyBLEP correction for a discontinuity at phase t (cycles), step dt.
float polyBlep (double t, double dt)
{
    if (dt <= 0.0) return 0.0f;
    if (t < dt)        { const double x = t / dt;         return (float) (2.0 * x - x * x - 1.0); }
    if (t > 1.0 - dt)  { const double x = (t - 1.0) / dt; return (float) (x * x + 2.0 * x + 1.0); }
    return 0.0f;
}

float sawWave (double phase, double dt)
{
    return (float) (2.0 * phase - 1.0) - polyBlep (phase, dt);
}

float pulseWave (double phase, double dt, float width)
{
    float v = phase < (double) width ? 1.0f : -1.0f;
    v += polyBlep (phase, dt);
    double t2 = phase - (double) width;
    if (t2 < 0.0) t2 += 1.0;
    v -= polyBlep (t2, dt);
    return v;
}

float triWave (double phase)
{
    return (float) (phase < 0.5 ? 4.0 * phase - 1.0 : 3.0 - 4.0 * phase);
}

float noiseNext (uint32_t& state)
{
    state ^= state << 13; state ^= state >> 17; state ^= state << 5;
    return (float) ((int32_t) state) * (1.0f / 2147483648.0f);
}

double wrapPhase (double p)
{
    p -= std::floor (p);
    return p;
}
} // namespace

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout
InfiniteGalaxiesProcessor::createParameterLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout layout;

    auto range = [] (float lo, float hi, float centre)
    {
        NormalisableRange<float> r (lo, hi);
        r.setSkewForCentre (centre);
        return r;
    };

    layout.add (std::make_unique<AudioParameterChoice> (
        ParameterID { "engine", 1 }, "Engine",
        StringArray { "Analog", "Supersaw", "FM", "Wavetable",
                      "Acid", "Drums", "String", "Vocal" }, 0));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "detune", 1 }, "Detune", range (0.0f, 0.06f, 0.008f), 0.008f));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "cutoff", 1 }, "Cutoff", range (40.0f, 18000.0f, 1000.0f), 3200.0f,
        AudioParameterFloatAttributes().withLabel ("Hz")));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "resonance", 1 }, "Resonance", NormalisableRange<float> (0.0f, 0.98f), 0.25f));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "filterEnv", 1 }, "Filter Env", NormalisableRange<float> (0.0f, 1.0f), 0.4f));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "attack", 1 }, "Attack", range (0.0005f, 4.0f, 0.05f), 0.01f,
        AudioParameterFloatAttributes().withLabel ("s")));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "decay", 1 }, "Decay", range (0.01f, 8.0f, 0.4f), 0.6f,
        AudioParameterFloatAttributes().withLabel ("s")));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "sustain", 1 }, "Sustain", NormalisableRange<float> (0.0f, 1.0f), 0.8f));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "release", 1 }, "Release", range (0.01f, 8.0f, 0.4f), 0.6f,
        AudioParameterFloatAttributes().withLabel ("s")));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "shape", 1 }, "Shape", NormalisableRange<float> (0.0f, 10.0f), 0.3f));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "reverb", 1 }, "Reverb", NormalisableRange<float> (0.0f, 1.0f), 0.3f));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "chorus", 1 }, "Chorus", NormalisableRange<float> (0.0f, 1.0f), 0.2f));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "delay", 1 }, "Delay", NormalisableRange<float> (0.0f, 1.0f), 0.15f));
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "volume", 1 }, "Volume", NormalisableRange<float> (0.0f, 1.5f), 0.8f));

    return layout;
}

InfiniteGalaxiesProcessor::InfiniteGalaxiesProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    pEngine_    = apvts.getRawParameterValue ("engine");
    pDetune_    = apvts.getRawParameterValue ("detune");
    pCutoff_    = apvts.getRawParameterValue ("cutoff");
    pRes_       = apvts.getRawParameterValue ("resonance");
    pFilterEnv_ = apvts.getRawParameterValue ("filterEnv");
    pAttack_    = apvts.getRawParameterValue ("attack");
    pDecay_     = apvts.getRawParameterValue ("decay");
    pSustain_   = apvts.getRawParameterValue ("sustain");
    pRelease_   = apvts.getRawParameterValue ("release");
    pShape_     = apvts.getRawParameterValue ("shape");
    pReverb_    = apvts.getRawParameterValue ("reverb");
    pChorus_    = apvts.getRawParameterValue ("chorus");
    pDelay_     = apvts.getRawParameterValue ("delay");
    pVolume_    = apvts.getRawParameterValue ("volume");

    // Start on a real preset so the browser shows a name immediately.
    if (! lib::cats().empty())
        loadPreset (0, 0);
}

//==============================================================================
Patch InfiniteGalaxiesProcessor::snapshotPatch() const
{
    Patch p;
    p.engine = (int) std::lround (clampf (pEngine_->load(), 0.0f, 7.0f));
    p.detune = pDetune_->load();
    p.cutoff = pCutoff_->load();
    p.res    = pRes_->load();
    p.env    = pFilterEnv_->load();
    p.a      = pAttack_->load();
    p.d      = pDecay_->load();
    p.s      = pSustain_->load();
    p.r      = pRelease_->load();
    p.mod    = pShape_->load();
    return p;
}

Patch InfiniteGalaxiesProcessor::currentPatch() const { return snapshotPatch(); }

InfiniteGalaxiesProcessor::FxParams InfiniteGalaxiesProcessor::snapshotFx() const
{
    return { pReverb_->load(), pChorus_->load(), pDelay_->load(), pVolume_->load() };
}

//==============================================================================
void InfiniteGalaxiesProcessor::setParam (const char* id, float value)
{
    if (auto* param = apvts.getParameter (id))
    {
        const auto& r = param->getNormalisableRange();
        const float clamped = clampf (value, r.start, r.end);
        param->setValueNotifyingHost (r.convertTo0to1 (clamped));
    }
}

void InfiniteGalaxiesProcessor::loadItem (const lib::Item& item)
{
    currentItem_ = item;
    const Patch& p = item.patch;
    setParam ("engine",    (float) clampf ((float) p.engine, 0.0f, 7.0f));
    setParam ("detune",    p.detune);
    setParam ("cutoff",    p.cutoff);
    setParam ("resonance", p.res);
    setParam ("filterEnv", p.env);
    setParam ("attack",    p.a);
    setParam ("decay",     p.d);
    setParam ("sustain",   p.s);
    setParam ("release",   p.r);
    setParam ("shape",     p.mod);
    setParam ("reverb",    item.reverb);
    setParam ("chorus",    item.chorus);
    setParam ("delay",     item.delay);
    // Volume is the player's, not the preset's — leave it alone.
    if (onPresetChanged) onPresetChanged();
}

void InfiniteGalaxiesProcessor::loadPreset (int cat, int64_t index)
{
    const auto& all = lib::cats();
    if (all.empty()) return;
    cat = (int) clampf ((float) cat, 0.0f, (float) all.size() - 1.0f);
    const int64_t count = all[(size_t) cat].count;
    if (count > 0 && count != INT64_MAX)
        index = std::max<int64_t> (0, std::min<int64_t> (index, count - 1));
    else
        index = std::max<int64_t> (0, index);
    presetCat_ = cat;
    presetIndex_ = index;
    galaxyText_.clear();
    loadItem (lib::get (cat, index));
}

bool InfiniteGalaxiesProcessor::loadGalaxy (const juce::String& text)
{
    lib::Item item;
    if (! lib::galaxy (text.toStdString(), item))
        return false;
    galaxyText_ = text.trim();
    loadItem (item);
    return true;
}

void InfiniteGalaxiesProcessor::randomize (uint32_t seed)
{
    // Vary from what is actually dialled in right now, not just the loaded preset.
    lib::Item base = currentItem_;
    base.patch = snapshotPatch();
    const auto fx = snapshotFx();
    base.reverb = fx.reverb; base.chorus = fx.chorus; base.delay = fx.delay;
    loadItem (lib::vary (base, seed));
}

void InfiniteGalaxiesProcessor::applyFxSynth (const juce::String& name, int engine,
                                              float detune, float cutoff, float res, float env,
                                              float attack, float decay, float sustain, float release,
                                              float shape, float reverb, float chorus, float delay)
{
    lib::Item item;
    item.name = name.toStdString();
    item.patch = Patch { engine, detune, cutoff, res, env,
                         attack, decay, sustain, release, shape };
    item.reverb = reverb; item.chorus = chorus; item.delay = delay;
    loadItem (item);
}

//==============================================================================
void InfiniteGalaxiesProcessor::prepareToPlay (double sampleRate, int)
{
    sampleRate_ = sampleRate > 0.0 ? sampleRate : 44100.0;
    const double sr = sampleRate_;

    for (auto& v : voices_)
    {
        v.active = false; v.held = false; v.note = -1; v.engine = -1;
        v.envStage = 0; v.envLevel = 0.0f; v.modEnv = 0.0f;
        v.svfIc1 = v.svfIc2 = 0.0f; v.svf2Ic1 = v.svf2Ic2 = 0.0f;
        v.ks.assign ((size_t) (sr / 16.0) + 64, 0.0f);   // down to ~16 Hz strings
        v.ksPos = 0; v.ksLen = 0;
    }
    pitchBend_ = 1.0f; modWheel_ = 0.0f; sustainPedal_ = false;

    chorusL_.prepare ((size_t) (sr * 0.1));
    chorusR_.prepare ((size_t) (sr * 0.1));
    delayL_.prepare ((size_t) (sr * 2.0));
    delayR_.prepare ((size_t) (sr * 2.0));
    chorusPhase_ = 0.0f; delayLpL_ = delayLpR_ = 0.0f;

    // Freeverb tunings (at 44.1 kHz), right channel spread by 23 samples.
    static const int combTune[8]    { 1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617 };
    static const int allpassTune[4] { 556, 441, 341, 225 };
    const double scale = sr / 44100.0;
    for (int i = 0; i < 8; ++i)
    {
        combsL_[(size_t) i].prepare ((size_t) std::max (1.0, combTune[i] * scale));
        combsR_[(size_t) i].prepare ((size_t) std::max (1.0, (combTune[i] + 23) * scale));
    }
    for (int i = 0; i < 4; ++i)
    {
        allpassL_[(size_t) i].prepare ((size_t) std::max (1.0, allpassTune[i] * scale));
        allpassR_[(size_t) i].prepare ((size_t) std::max (1.0, (allpassTune[i] + 23) * scale));
    }
}

void InfiniteGalaxiesProcessor::releaseResources()
{
    allNotesOff (true);
    chorusL_.clear(); chorusR_.clear(); delayL_.clear(); delayR_.clear();
    for (auto& c : combsL_) c.clear();
    for (auto& c : combsR_) c.clear();
    for (auto& a : allpassL_) a.clear();
    for (auto& a : allpassR_) a.clear();
}

bool InfiniteGalaxiesProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

//==============================================================================
void InfiniteGalaxiesProcessor::initVoiceEngine (Voice& v, const Patch& patch)
{
    v.engine = patch.engine;
    for (auto& ph : v.phase) ph = 0.0;
    v.lfoPhase = 0.0;
    v.svfIc1 = v.svfIc2 = 0.0f; v.svf2Ic1 = v.svf2Ic2 = 0.0f;
    for (int i = 0; i < 3; ++i) v.formIc1[i] = v.formIc2[i] = 0.0f;
    v.rng ^= (uint32_t) (v.note * 2654435761u) ^ (uint32_t) (v.age * 40503u) ^ 0x9e3779b9u;
    if (v.rng == 0) v.rng = 0x1234567u;

    if (patch.engine == 6)   // Karplus-Strong: excite the string with a noise burst
    {
        const double freq = midiFreq (v.note);
        size_t len = (size_t) std::max (2.0, sampleRate_ / freq - 0.5);
        len = std::min (len, v.ks.size());
        v.ksLen = len; v.ksPos = 0;
        // Burst brightness follows the cutoff knob.
        const float bright = clampf (patch.cutoff / 8000.0f, 0.05f, 1.0f);
        float lp = 0.0f;
        for (size_t i = 0; i < len; ++i)
        {
            lp += bright * (noiseNext (v.rng) - lp);
            v.ks[i] = lp * (0.4f + 0.6f * v.velocity);
        }
        // Damping: patch.mod carries ~0.98..0.997 for strings; otherwise derive from decay.
        if (patch.mod > 0.9f && patch.mod < 1.0f)
            v.ksDamp = patch.mod;
        else
            v.ksDamp = (float) std::exp (-6.9078 / (std::max (0.1f, patch.d * 2.0f) * sampleRate_)
                                          * (sampleRate_ / freq));
        v.ksDamp = clampf (v.ksDamp, 0.90f, 0.9995f);
    }

    if (patch.engine == 5)   // Drums: keyboard zones pick the drum
    {
        const int n = v.note;
        v.drumType = n <= 43 ? 0 : n <= 55 ? 1 : n <= 67 ? 2 : 3;
        v.drumEnv = 1.0f;
        v.drumHp = 0.0f;
        v.drumPitch = (float) clampf ((float) midiFreq (n), 40.0f, 220.0f);
    }
}

void InfiniteGalaxiesProcessor::noteOn (int note, float velocity, const Patch& patch)
{
    const int limit = voiceLimit();               // Synth Quality voice cap
    Voice* chosen = nullptr;
    for (int i = 0; i < limit; ++i)               // retrigger same note first
        if (voices_[(size_t) i].active && voices_[(size_t) i].note == note)
            { chosen = &voices_[(size_t) i]; break; }
    if (chosen == nullptr)
        for (int i = 0; i < limit; ++i)
            if (! voices_[(size_t) i].active) { chosen = &voices_[(size_t) i]; break; }
    if (chosen == nullptr)                        // steal: releasing voices, then oldest
    {
        uint64_t bestAge = UINT64_MAX;
        for (int i = 0; i < limit; ++i)
            if (voices_[(size_t) i].envStage == 4 && voices_[(size_t) i].age < bestAge)
                { bestAge = voices_[(size_t) i].age; chosen = &voices_[(size_t) i]; }
        if (chosen == nullptr)
        {
            bestAge = UINT64_MAX;
            for (int i = 0; i < limit; ++i)
                if (voices_[(size_t) i].age < bestAge)
                    { bestAge = voices_[(size_t) i].age; chosen = &voices_[(size_t) i]; }
        }
    }

    Voice& v = *chosen;
    v.active = true; v.held = true; v.note = note;
    v.velocity = clampf (velocity, 0.0f, 1.0f);
    v.age = ++noteCounter_;
    v.envStage = 1;
    v.modEnv = 0.0f;
    // Keep envLevel for click-free retrigger; fresh voices start from 0.
    initVoiceEngine (v, patch);
}

void InfiniteGalaxiesProcessor::noteOff (int note)
{
    for (auto& v : voices_)
        if (v.active && v.note == note && v.held)
        {
            v.held = false;
            if (! sustainPedal_ && v.envStage != 4)
                v.envStage = 4;
        }
}

void InfiniteGalaxiesProcessor::allNotesOff (bool immediate)
{
    for (auto& v : voices_)
    {
        v.held = false;
        if (immediate) { v.active = false; v.envStage = 0; v.envLevel = 0.0f; }
        else if (v.active) v.envStage = 4;
    }
}

//==============================================================================
float InfiniteGalaxiesProcessor::renderVoiceSample (Voice& v, const Patch& patch,
                                                    float bend, float vibrato)
{
    const double sr = sampleRate_;
    const double freq = midiFreq (v.note) * bend * vibrato;
    const double dt = freq / sr;                       // phase increment, cycles
    const float shape = patch.mod;
    float out = 0.0f;

    switch (patch.engine)
    {
        case 0:   // Analog: two detuned saws morphing to pulse, plus sub sine
        {
            const float morph = clampf (shape, 0.0f, 1.0f);
            const double d1 = dt * (1.0 - patch.detune * 0.5);
            const double d2 = dt * (1.0 + patch.detune * 0.5);
            const int q = synthQuality.load();
            const float saws = q == 0 ? sawWave (v.phase[0], d1)   // Low: 1 osc
                                      : 0.5f * (sawWave (v.phase[0], d1) + sawWave (v.phase[1], d2));
            const float pulse = q >= 2 ? pulseWave (v.phase[0], d1, 0.5f - 0.35f * morph) : 0.0f;
            const float sub = q >= 3 ? std::sin ((float) (2.0 * kPi * v.phase[2])) : 0.0f;
            out = (1.0f - morph) * saws + morph * 0.8f * pulse + 0.25f * sub;
            v.phase[0] = wrapPhase (v.phase[0] + d1);
            v.phase[1] = wrapPhase (v.phase[1] + d2);
            v.phase[2] = wrapPhase (v.phase[2] + dt * 0.5);
            break;
        }
        case 1:   // Supersaw: 3/5/7/9 detuned saws by Synth Quality
        {
            static const float spread[9] { -1.0f, -0.75f, -0.5f, -0.25f, 0.0f,
                                            0.25f, 0.5f, 0.75f, 1.0f };
            static const int counts[4] { 3, 5, 7, 9 };
            const int count = counts[juce::jlimit (0, 3, synthQuality.load())];
            const int start = (9 - count) / 2;
            const float amount = 0.002f + patch.detune;
            float sum = 0.0f;
            for (int i = start; i < start + count; ++i)
            {
                const double d = dt * (1.0 + amount * 0.5 * spread[i]);
                sum += sawWave (v.phase[i], d) * (i == 4 ? 0.9f : 0.55f);
                v.phase[i] = wrapPhase (v.phase[i] + d);
            }
            out = sum * (2.1f / (float) count);
            break;
        }
        case 2:   // FM: two modulators into one carrier, index follows the mod envelope
        {
            const float ratio = shape <= 0.05f ? 1.0f : clampf (shape, 0.25f, 12.0f);
            const float index = 0.3f + 4.5f * v.modEnv * (0.4f + 0.6f * v.velocity);
            const float mod1 = std::sin ((float) (2.0 * kPi * v.phase[1]));
            const float mod2 = std::sin ((float) (2.0 * kPi * v.phase[2]));
            out = std::sin ((float) (2.0 * kPi * v.phase[0]
                                     + index * mod1 + index * 0.35f * mod2));
            const double det = 1.0 + patch.detune * 0.5;
            v.phase[0] = wrapPhase (v.phase[0] + dt);
            v.phase[1] = wrapPhase (v.phase[1] + dt * ratio);
            v.phase[2] = wrapPhase (v.phase[2] + dt * ratio * 2.01 * det);
            break;
        }
        case 3:   // Wavetable: position morph sine -> tri -> saw -> square, slow scan
        {
            float pos = clampf (shape / 6.2831853f, 0.0f, 1.0f);
            pos = clampf (pos + 0.12f * std::sin ((float) (2.0 * kPi * v.lfoPhase)), 0.0f, 1.0f);
            v.lfoPhase = wrapPhase (v.lfoPhase + 0.15 / sr);
            auto wave = [] (double ph, double step, float p)
            {
                const float seg = p * 3.0f;
                const int i = std::min (2, (int) seg);
                const float f = seg - (float) i;
                const float w[4] { std::sin ((float) (2.0 * kPi * ph)), triWave (ph),
                                   sawWave (ph, step), pulseWave (ph, step, 0.5f) };
                return w[i] * (1.0f - f) + w[i + 1] * f;
            };
            const double d2 = dt * (1.0 + patch.detune);
            out = synthQuality.load() == 0 ? wave (v.phase[0], dt, pos)
                    : 0.65f * wave (v.phase[0], dt, pos) + 0.45f * wave (v.phase[1], d2, pos);
            v.phase[0] = wrapPhase (v.phase[0] + dt);
            v.phase[1] = wrapPhase (v.phase[1] + d2);
            break;
        }
        case 4:   // Acid: single saw/square into the resonant filter (the filter is the sound)
        {
            out = shape < 0.5f ? sawWave (v.phase[0], dt)
                               : pulseWave (v.phase[0], dt, 0.5f);
            v.phase[0] = wrapPhase (v.phase[0] + dt);
            break;
        }
        case 5:   // Drums: pitched kick / snare / hats from the keyboard zone
        {
            const float decayScale = 0.5f + clampf (shape, 0.0f, 10.0f) / 9.0f;
            float decayTime = 0.25f;
            if (v.drumType == 0)        // kick: pitch drop + sine body + click
            {
                decayTime = 0.35f * decayScale;
                const float f = v.drumPitch * (1.0f + 2.5f * v.drumEnv * v.drumEnv);
                out = std::sin ((float) (2.0 * kPi * v.phase[0])) * v.drumEnv;
                out += noiseNext (v.rng) * 0.25f * v.drumEnv * v.drumEnv * v.drumEnv;
                v.phase[0] = wrapPhase (v.phase[0] + f / sr);
            }
            else if (v.drumType == 1)   // snare: noise snap + body tone
            {
                decayTime = 0.18f * decayScale;
                const float nz = noiseNext (v.rng);
                v.drumHp += 0.25f * (nz - v.drumHp);
                out = (nz - v.drumHp) * 0.8f * v.drumEnv
                    + std::sin ((float) (2.0 * kPi * v.phase[0])) * 0.5f * v.drumEnv * v.drumEnv;
                v.phase[0] = wrapPhase (v.phase[0] + 190.0 / sr);
            }
            else                        // hats: highpassed noise, open rings longer
            {
                decayTime = (v.drumType == 2 ? 0.05f : 0.6f) * decayScale;
                const float nz = noiseNext (v.rng);
                v.drumHp += 0.08f * (nz - v.drumHp);
                out = (nz - v.drumHp) * 0.55f * v.drumEnv;
            }
            v.drumEnv *= (float) std::exp (-1.0 / (decayTime * sr));
            if (v.drumEnv < 0.0005f && v.envStage != 4)
                v.envStage = 4;         // let the amp envelope finish the voice
            break;
        }
        case 6:   // String: Karplus-Strong plucked string
        {
            if (v.ksLen >= 2)
            {
                const float cur = v.ks[v.ksPos];
                const size_t next = (v.ksPos + 1) % v.ksLen;
                float damp = v.ksDamp;
                if (v.envStage == 4)    // note released: string dies with the release time
                    damp *= (float) std::exp (-1.0 / (std::max (0.02f, patch.r) * sr)
                                               * (double) v.ksLen);
                v.ks[v.ksPos] = damp * 0.5f * (cur + v.ks[next]);
                v.ksPos = next;
                out = cur * 1.4f;
            }
            break;
        }
        case 7:   // Vocal: detuned saws through three formant bandpasses (ah -> ee -> oo)
        {
            const double d2 = dt * (1.0 + patch.detune);
            float src = 0.5f * (sawWave (v.phase[0], dt) + sawWave (v.phase[1], d2));
            src += noiseNext (v.rng) * 0.03f;      // breath
            v.phase[0] = wrapPhase (v.phase[0] + dt);
            v.phase[1] = wrapPhase (v.phase[1] + d2);

            static const float formants[3][3] { { 730.0f, 1090.0f, 2440.0f },   // ah
                                                { 270.0f, 2290.0f, 3010.0f },   // ee
                                                { 300.0f,  870.0f, 2240.0f } }; // oo
            static const float gains[3] { 1.0f, 0.6f, 0.25f };
            const float morph = clampf (shape, 0.0f, 2.0f);
            const int seg = std::min (1, (int) morph);
            const float f = morph - (float) seg;
            float sum = 0.0f;
            for (int i = 0; i < 3; ++i)
            {
                const float fc = formants[seg][i] * (1.0f - f) + formants[seg + 1][i] * f;
                const float g = std::tan (kPi * clampf (fc, 60.0f, (float) sr * 0.45f) / (float) sr);
                const float k = 0.18f;              // narrow bandpass
                const float a1 = 1.0f / (1.0f + g * (g + k));
                const float a2 = g * a1;
                const float a3 = g * a2;
                const float v3 = src - v.formIc2[i];
                const float v1 = a1 * v.formIc1[i] + a2 * v3;
                const float v2 = v.formIc2[i] + a2 * v.formIc1[i] + a3 * v3;
                v.formIc1[i] = 2.0f * v1 - v.formIc1[i];
                v.formIc2[i] = 2.0f * v2 - v.formIc2[i];
                sum += v1 * gains[i];               // bandpass output
            }
            out = sum * 1.6f;
            break;
        }
        default:
            break;
    }

    // ---- Filter / mod envelope: instant attack, exponential decay ----
    if (v.envStage == 1 || v.envStage == 2 || v.envStage == 3)
    {
        const float attackCoef = (float) std::exp (-1.0 / (0.002 * sr));
        if (v.modEnv < 0.999f && v.envStage == 1)
            v.modEnv = 1.0f - (1.0f - v.modEnv) * attackCoef;
        else
            v.modEnv *= (float) std::exp (-1.0 / (std::max (0.02f, patch.d) * 0.35f * sr));
    }
    else
    {
        v.modEnv *= (float) std::exp (-1.0 / (0.05 * sr));
    }

    // ---- Resonant lowpass (TPT SVF), cutoff swept by the filter envelope ----
    // Drums and strings keep their own character: filter stays wide open for them.
    if (patch.engine != 5 && patch.engine != 6)
    {
        float envAmt = patch.env;
        if (patch.engine == 4 && v.velocity > 0.8f) envAmt = std::min (1.0f, envAmt * 1.3f); // acid accent
        float fc = patch.cutoff * (0.6f + 0.8f * v.velocity)
                 * std::exp (3.5f * envAmt * v.modEnv);
        fc = clampf (fc, 30.0f, (float) sr * 0.45f);
        const float g = std::tan (kPi * fc / (float) sr);
        const float k = std::max (0.06f, 2.0f * (1.0f - clampf (patch.res, 0.0f, 0.98f)));
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = out - v.svfIc2;
        const float v1 = a1 * v.svfIc1 + a2 * v3;
        const float v2 = v.svfIc2 + a2 * v.svfIc1 + a3 * v3;
        v.svfIc1 = 2.0f * v1 - v.svfIc1;
        v.svfIc2 = 2.0f * v2 - v.svfIc2;
        out = v2;                                   // lowpass output
        if (synthQuality.load() >= 2)               // High/Ultra: 2nd SVF stage
        {
            const float w3 = out - v.svf2Ic2;
            const float w1 = a1 * v.svf2Ic1 + a2 * w3;
            const float w2 = v.svf2Ic2 + a2 * v.svf2Ic1 + a3 * w3;
            v.svf2Ic1 = 2.0f * w1 - v.svf2Ic1;
            v.svf2Ic2 = 2.0f * w2 - v.svf2Ic2;
            out = w2;
        }
        // Resonance compensation so high-res patches don't just get quieter.
        out *= 1.0f + patch.res * 0.6f;
    }

    // ---- Amp ADSR ----
    switch (v.envStage)
    {
        case 1:   // attack (linear, min 0.5 ms to avoid clicks)
            v.envLevel += 1.0f / (float) (std::max (0.0005f, patch.a) * sr);
            if (v.envLevel >= 1.0f) { v.envLevel = 1.0f; v.envStage = 2; }
            break;
        case 2:   // decay to sustain (exponential)
        {
            const float target = clampf (patch.s, 0.0f, 1.0f);
            v.envLevel = target + (v.envLevel - target)
                       * (float) std::exp (-1.0 / (std::max (0.01f, patch.d) * 0.35f * sr));
            if (std::abs (v.envLevel - target) < 0.001f) { v.envLevel = target; v.envStage = 3; }
            break;
        }
        case 3:   // sustain follows the knob live
            v.envLevel = clampf (patch.s, 0.0f, 1.0f);
            break;
        case 4:   // release (exponential)
            v.envLevel *= (float) std::exp (-1.0 / (std::max (0.01f, patch.r) * 0.35f * sr));
            if (v.envLevel < 0.0001f) { v.envLevel = 0.0f; v.envStage = 0; v.active = false; }
            break;
        default:
            v.active = false;
            break;
    }

    const float velAmp = 0.25f + 0.75f * v.velocity * v.velocity;
    return out * v.envLevel * velAmp * 0.5f;
}

void InfiniteGalaxiesProcessor::renderSegment (juce::AudioBuffer<float>& buffer,
                                               int start, int numSamples, const Patch& patch)
{
    if (numSamples <= 0) return;
    const int numCh = buffer.getNumChannels();
    float* left  = buffer.getWritePointer (0, start);
    float* right = numCh > 1 ? buffer.getWritePointer (1, start) : nullptr;

    for (int i = 0; i < numSamples; ++i)
    {
        // Vibrato from the mod wheel, shared by all voices.
        vibPhase_ = wrapPhase (vibPhase_ + 5.0 / sampleRate_);
        const float vibrato = 1.0f + modWheel_ * 0.006f
                            * std::sin ((float) (2.0 * kPi * vibPhase_));

        float sum = 0.0f;
        const int limit = voiceLimit();
        for (int vi = 0; vi < limit; ++vi)
        {
            auto& v = voices_[(size_t) vi];
            if (! v.active) continue;
            if (v.engine != patch.engine)          // engine knob switched live
                initVoiceEngine (v, patch);
            sum += renderVoiceSample (v, patch, pitchBend_, vibrato);
        }
        left[i] += sum;
        if (right != nullptr) right[i] += sum;
    }
}

//==============================================================================
void InfiniteGalaxiesProcessor::processFx (juce::AudioBuffer<float>& buffer, const FxParams& fx)
{
    const int numSamples = buffer.getNumSamples();
    const int numCh = buffer.getNumChannels();
    float* left  = buffer.getWritePointer (0);
    float* right = numCh > 1 ? buffer.getWritePointer (1) : nullptr;
    const float sr = (float) sampleRate_;

    const float chorusMix = clampf (fx.chorus, 0.0f, 1.0f) * 0.5f;
    const float delayMix  = clampf (fx.delay,  0.0f, 1.0f) * 0.45f;
    const float reverbMix = clampf (fx.reverb, 0.0f, 1.0f) * 0.7f;
    const float delayTime = 0.375f * sr;                    // dotted-eighth feel at 120 BPM

    for (int i = 0; i < numSamples; ++i)
    {
        float inL = left[i];
        float inR = right != nullptr ? right[i] : inL;

        // ---- Chorus (skipped entirely at zero mix; mono read on Low) ----
        if (chorusMix > 0.0001f)
        {
        chorusPhase_ += 0.35f / sr;
        if (chorusPhase_ >= 1.0f) chorusPhase_ -= 1.0f;
        const float lfo = std::sin (2.0f * kPi * chorusPhase_);
        const float baseDelay = 0.016f * sr;
        const float depth = 0.007f * sr;
        chorusL_.write (inL);
        chorusR_.write (inR);
        inL += chorusL_.read (std::max (1.0f, baseDelay + depth * lfo)) * chorusMix;
        inR += (synthQuality.load() == 0
                    ? chorusL_.read (std::max (1.0f, baseDelay + depth * lfo))
                    : chorusR_.read (std::max (1.0f, baseDelay - depth * lfo))) * chorusMix;
        }

        // ---- Delay (skipped entirely at zero mix) ----
        if (delayMix > 0.0001f)
        {
        const float dOutL = delayL_.read (delayTime);
        const float dOutR = delayR_.read (delayTime);
        delayLpL_ += 0.35f * (dOutR - delayLpL_);
        delayLpR_ += 0.35f * (dOutL - delayLpR_);
        delayL_.write (inL + delayLpL_ * 0.42f);
        delayR_.write (inR + delayLpR_ * 0.42f);
        inL += dOutL * delayMix;
        inR += dOutR * delayMix;
        }

        // ---- Reverb: Freeverb-style 8 combs + 4 allpasses per channel ----
        if (reverbMix > 0.0001f)
        {
            const float revInL = inL * 0.02f;
            const float revInR = inR * 0.02f;
            static const int combCounts[4] { 4, 6, 8, 8 };
            static const int allpassCounts[4] { 2, 3, 4, 4 };
            const int q = juce::jlimit (0, 3, synthQuality.load());
            float wetL = 0.0f, wetR = 0.0f;
            for (int c = 0; c < combCounts[q]; ++c)
            {
                wetL += combsL_[(size_t) c].process (revInL, 0.84f, 0.2f);
                wetR += combsR_[(size_t) c].process (revInR, 0.84f, 0.2f);
            }
            for (int a = 0; a < allpassCounts[q]; ++a)
            {
                wetL = allpassL_[(size_t) a].process (wetL);
                wetR = allpassR_[(size_t) a].process (wetR);
            }
            const float wetScale = reverbMix * 1.4f * 8.0f / (float) combCounts[q];
            inL += wetL * wetScale;
            inR += wetR * wetScale;
        }

        // ---- Volume + soft clip so stacked voices/FX never harsh-clip ----
        const float vol = clampf (fx.volume, 0.0f, 1.5f);
        left[i] = std::tanh (inL * vol);
        if (right != nullptr) right[i] = std::tanh (inR * vol);
    }
}

void InfiniteGalaxiesProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                              juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;

    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());
    buffer.clear (0, 0, buffer.getNumSamples());
    if (buffer.getNumChannels() > 1)
        buffer.clear (1, 0, buffer.getNumSamples());

    // On-screen keyboard notes join the host MIDI stream.
    keyboardState.processNextMidiBuffer (midi, 0, buffer.getNumSamples(), true);

    const Patch patch = snapshotPatch();       // knob edits apply live, every block
    const FxParams fx = snapshotFx();

    int pos = 0;
    for (const auto meta : midi)
    {
        const int eventPos = juce::jlimit (0, buffer.getNumSamples(), meta.samplePosition);
        renderSegment (buffer, pos, eventPos - pos, patch);
        pos = eventPos;

        const auto msg = meta.getMessage();
        if (msg.isNoteOn())
            noteOn (msg.getNoteNumber(), msg.getFloatVelocity(), patch);
        else if (msg.isNoteOff())
            noteOff (msg.getNoteNumber());
        else if (msg.isPitchWheel())
        {
            const float semis = (msg.getPitchWheelValue() - 8192) / 8192.0f * 2.0f;
            pitchBend_ = std::pow (2.0f, semis / 12.0f);
        }
        else if (msg.isController())
        {
            const int cc = msg.getControllerNumber();
            const int val = msg.getControllerValue();
            if (cc == 1)        modWheel_ = val / 127.0f;
            else if (cc == 64)  // sustain pedal
            {
                sustainPedal_ = val >= 64;
                if (! sustainPedal_)
                    for (auto& v : voices_)
                        if (v.active && ! v.held && v.envStage != 4)
                            v.envStage = 4;
            }
            else if (cc == 120 || cc == 123)
                allNotesOff (cc == 120);
        }
    }
    renderSegment (buffer, pos, buffer.getNumSamples() - pos, patch);

    processFx (buffer, fx);
}

//==============================================================================
void InfiniteGalaxiesProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("presetCat", presetCat_, nullptr);
    state.setProperty ("presetIndex", (juce::int64) presetIndex_, nullptr);
    state.setProperty ("presetName", currentName(), nullptr);
    state.setProperty ("galaxyText", galaxyText_, nullptr);
    state.setProperty ("animationEnabled", animationEnabled, nullptr);
    state.setProperty ("animationStyle", animationStyle, nullptr);
    state.setProperty ("synthQuality", synthQuality.load(), nullptr);
    state.setProperty ("animationQuality", animationQuality.load(), nullptr);

    if (auto old = state.getChildWithName ("FAVORITES"); old.isValid())
        state.removeChild (old, nullptr);   // replaceState may have kept the old copy
    juce::ValueTree favs ("FAVORITES");
    for (const auto& key : favorites)
    {
        juce::ValueTree item ("FAV");
        item.setProperty ("key", key, nullptr);
        favs.appendChild (item, nullptr);
    }
    state.appendChild (favs, nullptr);

    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void InfiniteGalaxiesProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    auto xml = getXmlFromBinary (data, sizeInBytes);
    if (xml == nullptr || ! xml->hasTagName (apvts.state.getType()))
        return;

    auto state = juce::ValueTree::fromXml (*xml);
    presetCat_   = (int) state.getProperty ("presetCat", 0);
    presetIndex_ = (int64_t) (juce::int64) state.getProperty ("presetIndex", (juce::int64) 0);
    galaxyText_  = state.getProperty ("galaxyText", "").toString();
    // Missing properties (old/fresh state) = OFF / LOW defaults.
    animationEnabled = (bool) state.getProperty ("animationEnabled", false);
    animationStyle = juce::jlimit (0, 4, (int) state.getProperty ("animationStyle", 0));
    synthQuality.store (juce::jlimit (0, 3, (int) state.getProperty ("synthQuality", 0)));
    animationQuality.store (juce::jlimit (0, 3, (int) state.getProperty ("animationQuality", 0)));

    favorites.clear();
    if (auto favs = state.getChildWithName ("FAVORITES"); favs.isValid())
        for (int i = 0; i < favs.getNumChildren(); ++i)
            favorites.add (favs.getChild (i).getProperty ("key", "").toString());

    apvts.replaceState (state);   // parameter values come back exactly as saved

    // Rebuild the current item from the restored knobs so randomize/vary
    // and the preset name keep working without reloading the preset.
    currentItem_.name = state.getProperty ("presetName", "Init").toString().toStdString();
    currentItem_.patch = snapshotPatch();
    const auto fx = snapshotFx();
    currentItem_.reverb = fx.reverb;
    currentItem_.chorus = fx.chorus;
    currentItem_.delay  = fx.delay;

    if (onPresetChanged) onPresetChanged();
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new InfiniteGalaxiesProcessor();
}
