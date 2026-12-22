#pragma once
// Motherland R&B — ONE include for the whole bank (INFINITE GALAXIES by Hazel Bandz).
// Include this single header in Library.h instead of including each bank by hand.
// It pulls in every Motherland department, exposes all hand-crafted presets
// behind one index, and dispatches every endless generator by bank number.
// Nothing existing is removed, replaced or renamed; Galaxy numbering is untouched.
// No multisampling, no SFZ: coded preset recipes only.

#include "MotherlandPresets.h"        // 156 flagship + main generator
#include "MotherlandConcepts.h"       // endless concepts
#include "MotherlandPianos.h"         // 96 pianos/keys + 16 layered realism
#include "MotherlandExpansion.h"      // 158 organs/brass/guitars/choir/drums/ocarina completion...
#include "MotherlandDarkBass.h"       // 120 dark bass (church / film / game)
#include "MotherlandPalace.h"         // 324 palace / ambient / cinematic (81 categories)
#include "MotherlandOrchestra.h"      // 294 sax / trumpet / orchestra / world / big band
#include "MotherlandReference.h"      // 160 reference-library presets (new material only)
#include "MotherlandFlutter.h"        // 160 flutter textures
#include "MotherlandOcarinaFlutter.h" // 240 fluttering ocarina versions
#include "MotherlandBeyond.h"         // 960 beyond space / beyond time
#include "MotherlandTrinity.h"        // 240 Trinity-inspired workstation sounds
#include "MotherlandMidnightClub.h"            // 304 Midnight Club (EDM / city genres)
#include "MotherlandMidnightClubGenres.h"      // 232 dark/bright club genres

namespace motherland {

// ---- Hand-crafted bank table, in delivery order ---------------------------
struct BankInfo { const char* name; int count; int offset; };
inline constexpr BankInfo banks[] = {
    { "Motherland R&B",            numPresets,              0 },
    { "Motherland R&B - Pianos",   numPianoPresets,         numPresets },
    { "Motherland R&B - Expansion",numExpansionPresets,     numPresets + numPianoPresets },
    { "Motherland R&B - Dark Bass",numDarkBassPresets,      numPresets + numPianoPresets + numExpansionPresets },
    { "Motherland R&B - Palace",   numPalacePresets,        numPresets + numPianoPresets + numExpansionPresets + numDarkBassPresets },
    { "Motherland R&B - Orchestra",numOrchestraPresets,     numPresets + numPianoPresets + numExpansionPresets + numDarkBassPresets + numPalacePresets },
    { "Motherland R&B - Reference",numReferencePresets,     numPresets + numPianoPresets + numExpansionPresets + numDarkBassPresets + numPalacePresets + numOrchestraPresets },
    { "Motherland R&B - Flutter",  numFlutterPresets,       numPresets + numPianoPresets + numExpansionPresets + numDarkBassPresets + numPalacePresets + numOrchestraPresets + numReferencePresets },
    { "Motherland R&B - Ocarina Flutter", numOcarinaFlutterPresets, numPresets + numPianoPresets + numExpansionPresets + numDarkBassPresets + numPalacePresets + numOrchestraPresets + numReferencePresets + numFlutterPresets },
    { "Motherland R&B - Beyond",   numBeyondPresets,        numPresets + numPianoPresets + numExpansionPresets + numDarkBassPresets + numPalacePresets + numOrchestraPresets + numReferencePresets + numFlutterPresets + numOcarinaFlutterPresets },
    { "Motherland R&B - Trinity",  numTrinityPresets,       numPresets + numPianoPresets + numExpansionPresets + numDarkBassPresets + numPalacePresets + numOrchestraPresets + numReferencePresets + numFlutterPresets + numOcarinaFlutterPresets + numBeyondPresets },
    { "Motherland R&B - Midnight Club",      numMidnightClubPresets,           numPresets + numPianoPresets + numExpansionPresets + numDarkBassPresets + numPalacePresets + numOrchestraPresets + numReferencePresets + numFlutterPresets + numOcarinaFlutterPresets + numBeyondPresets + numTrinityPresets },
    { "Motherland R&B - Midnight Club Genres", numMidnightClubGenrePresets, numPresets + numPianoPresets + numExpansionPresets + numDarkBassPresets + numPalacePresets + numOrchestraPresets + numReferencePresets + numFlutterPresets + numOcarinaFlutterPresets + numBeyondPresets + numTrinityPresets + numMidnightClubPresets },
};
inline constexpr int numBanks = (int)(sizeof(banks) / sizeof(banks[0]));
inline constexpr int totalHandPresets =
    numPresets + numPianoPresets + numExpansionPresets + numDarkBassPresets +
    numPalacePresets + numOrchestraPresets + numReferencePresets +
    numFlutterPresets + numOcarinaFlutterPresets + numBeyondPresets +
    numTrinityPresets + numMidnightClubPresets + numMidnightClubGenrePresets; // 3,444

// One index across the whole hand bank: 0 .. totalHandPresets-1.
// Out-of-range indexes clamp to the ends, same spirit as Library.h get().
inline const Preset& handPreset(int64_t index) {
    if (index < 0) index = 0;
    if (index >= totalHandPresets) index = totalHandPresets - 1;
    int i = (int)index;
    if (i < (int)(sizeof(presets) / sizeof(presets[0]))) return presets[i];
    i -= numPresets;
    if (i < numPianoPresets) return pianoPresets[i];
    i -= numPianoPresets;
    if (i < numExpansionPresets) return expansionPresets[i];
    i -= numExpansionPresets;
    if (i < numDarkBassPresets) return darkBassPresets[i];
    i -= numDarkBassPresets;
    if (i < numPalacePresets) return palacePresets[i];
    i -= numPalacePresets;
    if (i < numOrchestraPresets) return orchestraPresets[i];
    i -= numOrchestraPresets;
    if (i < numReferencePresets) return referencePresets[i];
    i -= numReferencePresets;
    if (i < numFlutterPresets) return flutterPresets[i];
    i -= numFlutterPresets;
    if (i < numOcarinaFlutterPresets) return ocarinaFlutterPresets[i];
    i -= numOcarinaFlutterPresets;
    if (i < numBeyondPresets) return beyondPresets[i];
    i -= numBeyondPresets;
    if (i < numTrinityPresets) return trinityPresets[i];
    i -= numTrinityPresets;
    if (i < numMidnightClubPresets) return midnightClubPresets[i];
    i -= numMidnightClubPresets;
    return midnightClubGenrePresets[i];
}

inline Item handItem(int64_t index) {
    const Preset& p = handPreset(index);
    return { p.name, p.patch, p.reverb, p.chorus, p.delay };
}

// ---- Endless generators, dispatched by bank number ------------------------
// Bank numbers: 0 Main, 1 Concepts, 2 Pianos, 3 Dark Bass, 4 Palace,
// 5 Orchestra, 6 Reference, 7 Flutter, 8 Ocarina Flutter, 9 Beyond,
// 10 Trinity, 11 Midnight Club, 12 Midnight Club Genres. (Expansion is hand presets only; its sounds also live in
// the main generator's family/world axes.)
inline constexpr int numGenerators = 13;
inline constexpr const char* generatorNames[numGenerators] = {
    "Motherland R&B - Endless", "Motherland R&B - Concepts",
    "Motherland R&B - Piano Endless", "Motherland R&B - Dark Bass Endless",
    "Motherland R&B - Palace Endless", "Motherland R&B - Orchestra Endless",
    "Motherland R&B - Reference Endless", "Motherland R&B - Flutter Endless",
    "Motherland R&B - Ocarina Flutter Endless", "Motherland R&B - Beyond Endless",
    "Motherland R&B - Trinity Endless", "Motherland R&B - Midnight Club Endless", "Motherland R&B - Midnight Club Genres Endless",
};
inline constexpr int64_t generatorCounts[numGenerators] = {
    conceptCount, conceptUniverseCount, pianoConceptCount,
    darkBassConceptCount, palaceConceptCount, orchestraConceptCount,
    referenceConceptCount, flutterConceptCount, ocarinaFlutterConceptCount,
    beyondConceptCount, trinityConceptCount, midnightClubConceptCount, midnightClubGenreConceptCount,
};

inline Item generateByBank(int bank, int64_t index) {
    switch (bank) {
        case 1:  return makeConcept(index).item;
        case 2:  return generatePiano(index);
        case 3:  return generateDarkBass(index);
        case 4:  return generatePalace(index);
        case 5:  return generateOrchestra(index);
        case 6:  return generateReference(index);
        case 7:  return generateFlutter(index);
        case 8:  return generateOcarinaFlutter(index);
        case 9:  return generateBeyond(index);
        case 10: return generateTrinity(index);
        case 11: return generateMidnightClub(index);
        case 12: return generateMidnightClubGenre(index);
        default: return generate(index);
    }
}

} // namespace motherland
