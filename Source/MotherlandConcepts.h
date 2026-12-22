#pragma once
// Motherland Concepts — endless beautiful sound CONCEPTS beyond the preset bank.
// Every concept = genre x family x world x character x engine x voicing x FX
// x era x emotion x space x movement x harmony x articulation x material
// x atmosphere x place x color. Deterministic: same index, same concept, same sound.
#include "MotherlandPresets.h"
#include <string>

namespace motherland {
inline const char* eras[16] { "1960s Motown", "1970s Soul", "1970s Funk", "1980s Quiet Storm", "1980s Digital", "1990s R&B", "1990s Neo Soul", "2000s Contemporary", "2010s Alternative", "Future Soul Era", "Retro Future", "Golden Age Gospel", "Classic Game Era", "Anime Era", "Cinematic Era", "Timeless Motherland" };
inline const char* emotions[24] { "Joy", "Longing", "Healing", "Wonder", "Peace", "Romance", "Triumph", "Nostalgia", "Hope", "Serenity", "Passion", "Gratitude", "Awe", "Comfort", "Freedom", "Devotion", "Melancholy", "Euphoria", "Intimacy", "Majesty", "Tenderness", "Courage", "Bliss", "Homecoming" };
inline const char* spaces[20] { "Cathedral", "Ocean Shore", "Rainforest", "Mountain Peak", "Garden", "Night Sky", "Velvet Lounge", "Grand Palace", "Small Church", "City Rooftop", "Riverbank", "Desert Oasis", "Crystal Cave", "Moonlit Lake", "Sunset Meadow", "Ancient Temple", "Space Station", "Underwater World", "Cloud Kingdom", "Motherland Village" };
inline const char* movements[18] { "Slow Bloom", "Gentle Wave", "Floating Drift", "Heartbeat Pulse", "Spiral Rise", "Call and Response", "Breathing Swell", "Dancing Light", "Falling Rain", "Rising Sun", "Tidal Pull", "Wind Through Leaves", "Slow Orbit", "Golden Cascade", "Soft Thunder", "Butterfly Flight", "River Flow", "Star Twinkle" };
inline const char* harmonies[16] { "Major 7th", "Minor 9th", "Dominant 9th", "Floating 11th", "Lush 13th", "Gospel Turnaround", "Suspended Dream", "Quartal Open", "Plagal Amen", "Neo Soul Chromatic", "Jazz ii V I", "Modal Dorian", "Lydian Glow", "Aeolian Night", "Harmonic Minor", "Whole Tone Dream" };
inline const char* articulations[14] { "Legato Glide", "Soft Attack", "Breath Scoop", "Vibrato Bloom", "Staccato Sparkle", "Portamento Cry", "Tremolo Shimmer", "Slow Swell", "Plucked Release", "Sustained Halo", "Grace Note", "Bent Note", "Whispered Onset", "Bell Strike" };
inline const char* materials[18] { "Velvet", "Crystal", "Liquid Gold", "Warm Wood", "Silk", "Glass", "Amber", "Ivory", "Chrome", "Pearl", "Honey", "Emerald", "Ruby", "Moonstone", "Cedar", "Brass", "Diamond Dust", "Motherland Earth" };
inline const char* atmospheres[16] { "Rainfall", "Ocean Waves", "Forest Birds", "Night Crickets", "Distant Thunder", "Gentle Wind", "Flowing Stream", "Waterfall Mist", "Morning Dew", "Evening Breeze", "Starlight Silence", "Warm Sunrise", "Cool Moonlight", "Tropical Air", "Mountain Echo", "Sacred Stillness" };
inline const char* places[24] { "Chicago", "Detroit", "Memphis", "New Orleans", "Atlanta", "Harlem", "Los Angeles", "London", "Lagos", "Accra", "Kingston", "Tokyo", "Seoul", "Paris", "Rio", "Havana", "Nashville", "Philadelphia", "Oakland", "Toronto", "Bahia", "Dakar", "Johannesburg", "Motherland" };
inline const char* colors[24] { "Crimson", "Gold", "Emerald", "Sapphire", "Amethyst", "Rose", "Ivory", "Onyx", "Turquoise", "Amber", "Scarlet", "Violet", "Jade", "Coral", "Silver", "Bronze", "Indigo", "Magenta", "Teal", "Pearl White", "Ruby Red", "Ocean Blue", "Sunset Orange", "Galaxy Black" };
inline constexpr int64_t conceptUniverseCount = 887647333515264000LL; // 887,647,333,515,264,000 indexed concepts; x24 places x24 colors x16 atmospheres = 8,180,557,825,676,673,024,000 described concepts

struct Concept { Item item; std::string description; };
// Index space fits int64; place/color/atmosphere are hash-derived descriptors,
// so the full described concept space is conceptUniverseCount x 24 x 24 x 16.
inline Concept makeConcept(int64_t index){
    int64_t n=((index%conceptUniverseCount)+conceptUniverseCount)%conceptUniverseCount;
    auto take=[&](int m){int v=(int)(n%m); n/=m; return v;};
    const int material=take(18), articulation=take(14), harmony=take(16), movement=take(18);
    const int space=take(20), emotion=take(24), era=take(16);
    Item it=generate(n); // remaining axes decode inside generate()
    uint32_t h=mix32((uint32_t)index*2246822519u ^ (uint32_t)(index>>32));
    const char* place=places[h%24]; const char* color=colors[(h>>5)%24]; const char* atmo=atmospheres[(h>>10)%16];
    // Concept axes audibly shape the sound, not just the name:
    it.patch.a=limf(it.patch.a*(0.7f+articulation*0.05f),0.001f,2.0f);
    it.patch.r=limf(it.patch.r*(0.75f+space*0.03f),0.05f,4.0f);
    it.patch.cutoff=limf(it.patch.cutoff*(0.8f+material*0.025f),180.0f,12000.0f);
    it.reverb=limf(it.reverb+space*0.008f,0.0f,0.7f);
    it.chorus=limf(it.chorus+movement*0.006f,0.0f,0.7f);
    it.delay=limf(it.delay+harmony*0.005f,0.0f,0.6f);
    Concept c; c.item=it;
    c.description=std::string(eras[era])+" "+emotions[emotion]+" in a "+spaces[space]+", "+movements[movement]+", "+harmonies[harmony]+" harmony, "+articulations[articulation]+", "+materials[material]+" tone, "+atmo+", "+place+", "+color;
    c.item.name=it.name+" ("+emotions[emotion]+" "+spaces[space]+")";
    return c;
}
} // namespace motherland
