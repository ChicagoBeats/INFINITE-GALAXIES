#pragma once
// INFINITE GALAXIES by Hazel Bandz — core patch recipe.
// Every sound in the synth is one of these coded recipes (no multisampling, no SFZ).
// Engines: 0 analog, 1 supersaw, 2 FM, 3 wavetable, 4 acid, 5 drums, 6 string, 7 vocal.
struct Patch
{
    int   engine = 0;      // 0..7, see above
    float detune = 0.006f; // unison spread, 0..~0.05
    float cutoff = 3200.0f;// filter cutoff Hz
    float res    = 0.25f;  // resonance 0..~0.95
    float env    = 0.4f;   // filter-envelope amount 0..1
    float a      = 0.01f;  // attack seconds
    float d      = 0.6f;   // decay seconds
    float s      = 0.8f;   // sustain level 0..1
    float r      = 0.6f;   // release seconds
    float mod    = 0.3f;   // shape / FM index / character, engine-dependent
};

inline const char* engineName (int e)
{
    static const char* names[] { "Analog", "Supersaw", "FM", "Wavetable",
                                 "Acid", "Drums", "String", "Vocal" };
    return names[(e >= 0 && e < 8) ? e : 0];
}
