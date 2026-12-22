#pragma once
// INFINITE GALAXIES by Hazel Bandz — VST3 synth processor.
// Up to 32-voice polyphonic (voice count set by Synth Quality; Low default = 8), 8 coded engines (see Engines.h), no samples / no SFZ.
// Nothing sounds until MIDI or the on-screen keyboard plays a note.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "Engines.h"
#include "Library.h"
#include <array>
#include <cstdint>
#include <functional>
#include <vector>

class InfiniteGalaxiesProcessor final : public juce::AudioProcessor
{
public:
    InfiniteGalaxiesProcessor();
    ~InfiniteGalaxiesProcessor() override = default;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;   // defined in PluginEditor.cpp
    bool hasEditor() const override { return true; }

    //==============================================================================
    const juce::String getName() const override { return "INFINITE GALAXIES"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    //==============================================================================
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return currentName(); }
    void changeProgramName (int, const juce::String&) override {}

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    // Preset API used by the editor. Call on the message thread.
    void loadPreset (int cat, int64_t index);              // lib::get(cat, index)
    bool loadGalaxy (const juce::String& text);            // lib::galaxy(text) — false if invalid
    void randomize (uint32_t seed);                        // lib::vary(current, seed)
    void loadItem (const lib::Item& item);                 // push patch + FX into APVTS
    void applyFxSynth (const juce::String& name, int engine,
                       float detune, float cutoff, float res, float env,
                       float attack, float decay, float sustain, float release,
                       float shape, float reverb, float chorus, float delay);

    juce::String currentName() const { return juce::String (currentItem_.name); }
    int          currentCat() const  { return presetCat_; }
    int64_t      currentIndex() const { return presetIndex_; }
    juce::String galaxyText() const  { return galaxyText_; }
    const lib::Item& currentItem() const { return currentItem_; }
    Patch currentPatch() const;                            // live patch from APVTS values

    // Favorites are opaque keys the editor builds (e.g. "cat:index" or "galaxy:123").
    juce::StringArray favorites;
    bool isFavorite (const juce::String& key) const { return favorites.contains (key); }
    void toggleFavorite (const juce::String& key)
    {
        if (favorites.contains (key)) favorites.removeString (key);
        else                          favorites.add (key);
    }

    std::function<void()> onPresetChanged;                 // editor refresh hook

    // Background animation settings (editor only, saved in plugin state).
    // Style: 0 Starfield Flow, 1 Water Ripple, 2 Nebula Drift,
    //        3 Galaxy Spiral, 4 Aurora Waves.
    // DEFAULTS (fresh instance): everything optional is OFF / LOW so CPU
    // stays low until the user turns things on in Options.
    bool animationEnabled = false;   // OFF by default; star button / Options
    int  animationStyle = 0;
    // Quality tiers: 0 Low, 1 Medium, 2 High, 3 Ultra.
    std::atomic<int> synthQuality { 0 };      // Low by default
    std::atomic<int> animationQuality { 0 };  // Low by default (when enabled)
    int voiceLimit() const
    {
        static const int limits[4] { 8, 16, 24, 32 };
        return limits[juce::jlimit (0, 3, synthQuality.load())];
    }

    //==============================================================================
    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState keyboardState;                 // editor keyboard -> MIDI

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    //==============================================================================
    struct Voice
    {
        bool   active = false;
        bool   held = false;               // key down (before sustain pedal)
        int    note = -1;
        int    engine = -1;                // engine currently initialised in this voice
        float  velocity = 0.0f;
        uint64_t age = 0;                  // for voice stealing

        double phase[9] {};                // oscillator phases, in cycles
        double lfoPhase = 0.0;
        uint32_t rng = 0x1234567u;         // noise generator state

        // Amp ADSR
        int   envStage = 0;                // 0 idle 1 attack 2 decay 3 sustain 4 release
        float envLevel = 0.0f;
        // Filter / modulation envelope (fast attack, exponential decay)
        float modEnv = 0.0f;

        // TPT state-variable lowpass state
        float svfIc1 = 0.0f, svfIc2 = 0.0f;
        float svf2Ic1 = 0.0f, svf2Ic2 = 0.0f;   // 2nd filter stage (High/Ultra)
        // Vocal formant bandpasses (3 x SVF state)
        float formIc1[3] {}, formIc2[3] {};

        // Karplus-Strong string
        std::vector<float> ks;
        size_t ksPos = 0, ksLen = 0;
        float  ksDamp = 0.996f;

        // Drums
        float drumEnv = 0.0f, drumPitch = 100.0f, drumHp = 0.0f;
        int   drumType = 0;                // 0 kick 1 snare 2 hat 3 open hat/crash 4 tom
    };

    static constexpr int kNumVoices = 32;   // max; Synth Quality caps active voices
    std::array<Voice, kNumVoices> voices_;
    uint64_t noteCounter_ = 0;
    double sampleRate_ = 44100.0;
    float  pitchBend_ = 1.0f;             // frequency multiplier, +/-2 semitones
    float  modWheel_ = 0.0f;
    double vibPhase_ = 0.0;
    bool   sustainPedal_ = false;

    // Raw parameter pointers (read on the audio thread)
    std::atomic<float>* pEngine_ = nullptr;
    std::atomic<float>* pDetune_ = nullptr;
    std::atomic<float>* pCutoff_ = nullptr;
    std::atomic<float>* pRes_ = nullptr;
    std::atomic<float>* pFilterEnv_ = nullptr;
    std::atomic<float>* pAttack_ = nullptr;
    std::atomic<float>* pDecay_ = nullptr;
    std::atomic<float>* pSustain_ = nullptr;
    std::atomic<float>* pRelease_ = nullptr;
    std::atomic<float>* pShape_ = nullptr;
    std::atomic<float>* pReverb_ = nullptr;
    std::atomic<float>* pChorus_ = nullptr;
    std::atomic<float>* pDelay_ = nullptr;
    std::atomic<float>* pVolume_ = nullptr;

    struct FxParams { float reverb, chorus, delay, volume; };
    Patch    snapshotPatch() const;        // APVTS -> Patch (audio thread safe)
    FxParams snapshotFx() const;

    void noteOn (int note, float velocity, const Patch& patch);
    void noteOff (int note);
    void allNotesOff (bool immediate);
    void initVoiceEngine (Voice& v, const Patch& patch);
    float renderVoiceSample (Voice& v, const Patch& patch, float bend, float vibrato);
    void renderSegment (juce::AudioBuffer<float>& buffer, int start, int numSamples,
                        const Patch& patch);
    void processFx (juce::AudioBuffer<float>& buffer, const FxParams& fx);

    //==============================================================================
    // FX state (allocated in prepareToPlay)
    struct DelayLine
    {
        std::vector<float> buf;
        size_t pos = 0;
        void prepare (size_t length) { buf.assign (juce::jmax<size_t> (length, 1), 0.0f); pos = 0; }
        void clear() { std::fill (buf.begin(), buf.end(), 0.0f); pos = 0; }
        float read (float delaySamples) const   // linear-interpolated, delaySamples >= 1
        {
            const auto n = (int) buf.size();
            float rp = (float) pos - delaySamples;
            while (rp < 0.0f) rp += (float) n;
            const int i0 = (int) rp;
            const float frac = rp - (float) i0;
            const int i1 = (i0 + 1) % n;
            return buf[(size_t) i0] * (1.0f - frac) + buf[(size_t) i1] * frac;
        }
        void write (float x) { buf[pos] = x; pos = (pos + 1) % buf.size(); }
    };

    DelayLine chorusL_, chorusR_, delayL_, delayR_;
    float chorusPhase_ = 0.0f;
    float delayLpL_ = 0.0f, delayLpR_ = 0.0f;

    struct Comb
    {
        std::vector<float> buf; size_t pos = 0; float lp = 0.0f;
        void prepare (size_t length) { buf.assign (juce::jmax<size_t> (length, 1), 0.0f); pos = 0; lp = 0.0f; }
        void clear() { std::fill (buf.begin(), buf.end(), 0.0f); pos = 0; lp = 0.0f; }
        float process (float in, float feedback, float damp)
        {
            const float out = buf[pos];
            lp = out * (1.0f - damp) + lp * damp;
            buf[pos] = in + lp * feedback;
            pos = (pos + 1) % buf.size();
            return out;
        }
    };
    struct Allpass
    {
        std::vector<float> buf; size_t pos = 0;
        void prepare (size_t length) { buf.assign (juce::jmax<size_t> (length, 1), 0.0f); pos = 0; }
        void clear() { std::fill (buf.begin(), buf.end(), 0.0f); pos = 0; }
        float process (float in)
        {
            const float buffered = buf[pos];
            const float out = buffered - in;
            buf[pos] = in + buffered * 0.5f;
            pos = (pos + 1) % buf.size();
            return out;
        }
    };
    std::array<Comb, 8>    combsL_, combsR_;
    std::array<Allpass, 4> allpassL_, allpassR_;

    //==============================================================================
    // Preset bookkeeping (message thread)
    lib::Item   currentItem_ { "Init", Patch {}, 0.3f, 0.2f, 0.15f };
    int         presetCat_ = 0;
    int64_t     presetIndex_ = 0;
    juce::String galaxyText_;

    void setParam (const char* id, float value);   // push a real value into APVTS

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InfiniteGalaxiesProcessor)
};
