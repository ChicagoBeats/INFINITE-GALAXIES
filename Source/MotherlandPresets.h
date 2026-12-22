#pragma once
// Motherland R&B — original preset bank + endless seeded generator for INFINITE GALAXIES.
// Drop-in beside Presets.h / Library.h. Uses the existing Patch struct from Engines.h.
// No multisampling, no SFZ: coded preset recipes + single WAV one-shots only.
#include "Engines.h"
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <string>

namespace motherland {
struct Item { std::string name; Patch patch; float reverb, chorus, delay; };
inline const char* genres[32] { "Alternative R&B", "Future Soul", "Trapsoul", "Contemporary R&B", "Quiet Storm", "Nu-Jazz", "Acid Jazz", "Jazz-Funk", "Lo-Fi Chillhop", "Classic Soul Motown", "New Jack Swing", "P-Funk G-Funk", "Retro Soul", "UK Garage 2-Step", "Alte Afro-Soul", "Bedroom Pop Indie Soul", "Funk Boogie", "Grand Piano Soul Keys", "Wave Pads", "Wave Leads", "Gospel Workstation", "Dark Bass", "Nature Soul", "Ocarina Universe", "Anime", "Adventure Game", "JRPG", "Classic Game", "Neo-Soul Keys", "Ambient R&B", "Organic Soul", "Chillwave Downtempo" };
inline const char* families[30] { "Chords", "Pads", "Keys", "Electric Piano", "Acoustic Piano", "Plucks", "Leads", "Bells", "Mallets", "Bass", "Sub Bass", "Strings", "Orchestral", "Choir", "Vocal", "Flute Breath", "Guitar", "Brass", "Organic", "Synthetic", "Hybrid", "Ambient", "Cinematic", "Experimental", "Soundscape", "Drone", "Tonal FX", "Rhythmic Texture", "Transition", "Sound Effect" };
inline const char* worlds[48] { "Harmonic Bloom", "Crystal Resonance", "Analog Velvet", "Harmonic Architecture", "Liquid Tones", "Infinite Atmospheres", "Celestial Textures", "Aquatic", "Organic Atmospheres", "Aurora Motion", "Morphing", "Organic Motion", "Fractal", "Generative", "Infinite Evolution", "Spectral Animation", "Granular Worlds", "Vector Morphing", "Physical Modeling", "Modal Resonance", "Hybrid Acoustic Synthetic", "Mallet Percussive", "Breath and Air", "Vocal Formant", "Spectral Sculpture", "Frequency Alchemy", "Resynthesis", "Time Warped", "Microtonal", "Resonant Feedback", "Noise Alchemy", "Hybrid Multi Engine", "Sonic Jewelry", "Dream Fragments", "Deep Drones", "Sonic Architecture", "Impact Resonance", "Sound Particles", "Harmonic Clouds", "Sonic Transitions", "Elastic", "Metallic Alchemy", "Soft Matter", "Synthetic Nature", "Micro Detail", "Infinite Resonators", "Dream Machines", "Emotional Sculpting" };
inline const char* characters[36] { "Velvet", "Golden", "Angelic", "Heavenly", "Crystal", "Liquid", "Celestial", "Aurora", "Infinite", "Dream", "Ethereal", "Organic", "Vintage", "Analog", "Warm", "Soft", "Deep", "Floating", "Shimmering", "Luminous", "Glass", "Aquatic", "Atmospheric", "Hypnotic", "Romantic", "Mysterious", "Majestic", "Emotional", "Expansive", "Fractal", "Spectral", "Cinematic", "Soft Matter", "Harmonic", "Moonlit", "Motherland" };
inline constexpr int numGenres=32, numFamilies=30, numWorlds=48, numCharacters=36;
inline constexpr int numVoicings=12, numFxModes=10, numEngines=8;
// Endless concept space: 32 genres/departments x 30 families x 48 worlds x 36 characters x 8 engines x 12 voicings x 10 FX modes
inline constexpr int64_t conceptCount = 1592524800LL; // 1,592,524,800 concepts

// Hand-crafted flagship presets (156): 17 core genres x 4 + signature departments incl. Ocarina.
struct Preset { const char* name; const char* category; Patch patch; float reverb, chorus, delay; };
inline const Preset presets[] = {
 {"Velvet Horizon Pads", "Motherland R&B - Alternative R&B", {3, 0.009000f, 1557.0f, 0.200f, 0.250f, 0.6500f, 2.024f, 0.820f, 2.112f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Golden Ember Keys", "Motherland R&B - Alternative R&B", {3, 0.004240f, 2912.0f, 0.155f, 0.350f, 0.0084f, 1.200f, 0.720f, 1.034f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Midnight Mirage Leads", "Motherland R&B - Alternative R&B", {0, 0.003360f, 4011.0f, 0.350f, 0.500f, 0.0132f, 0.486f, 0.810f, 0.450f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Crystal Whisper Bass", "Motherland R&B - Alternative R&B", {0, 0.000000f, 420.0f, 0.305f, 0.500f, 0.0046f, 0.325f, 0.790f, 0.170f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Liquid Garden Keys", "Motherland R&B - Future Soul", {3, 0.004240f, 2912.0f, 0.155f, 0.350f, 0.0084f, 1.200f, 0.720f, 1.034f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Celestial Temple Bass", "Motherland R&B - Future Soul", {0, 0.000000f, 401.1f, 0.280f, 0.600f, 0.0044f, 0.302f, 0.850f, 0.160f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Amber Tide Leads", "Motherland R&B - Future Soul", {0, 0.003540f, 4200.0f, 0.375f, 0.400f, 0.0138f, 0.522f, 0.750f, 0.477f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Royal Heart Pads", "Motherland R&B - Future Soul", {3, 0.011160f, 1881.0f, 0.300f, 0.300f, 0.7800f, 2.024f, 0.850f, 2.688f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Moonlit Halo Pads", "Motherland R&B - Trapsoul", {3, 0.010080f, 1719.0f, 0.250f, 0.350f, 0.7150f, 2.376f, 0.880f, 2.400f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Silk Sanctuary Keys", "Motherland R&B - Trapsoul", {3, 0.004720f, 3200.0f, 0.205f, 0.300f, 0.0092f, 1.392f, 0.690f, 1.166f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Honey Voyage Bass", "Motherland R&B - Trapsoul", {0, 0.000000f, 438.9f, 0.330f, 0.550f, 0.0048f, 0.258f, 0.820f, 0.179f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Emerald River Bells", "Motherland R&B - Trapsoul", {2, 0.000000f, 8938.0f, 0.000f, 0.700f, 0.0013f, 1.400f, 0.110f, 1.584f, 3.200f}, 0.420f, 0.120f, 0.240f},
 {"Scarlet Cascade Keys", "Motherland R&B - Contemporary R&B", {3, 0.004720f, 3200.0f, 0.205f, 0.300f, 0.0092f, 1.392f, 0.690f, 1.166f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Ivory Palace Pads", "Motherland R&B - Contemporary R&B", {3, 0.011160f, 1881.0f, 0.300f, 0.300f, 0.7800f, 2.024f, 0.850f, 2.688f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Cosmic Legacy Leads", "Motherland R&B - Contemporary R&B", {0, 0.003900f, 4578.0f, 0.300f, 0.500f, 0.0150f, 0.450f, 0.810f, 0.396f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Soulful Harbor Bass", "Motherland R&B - Contemporary R&B", {0, 0.000000f, 476.7f, 0.255f, 0.500f, 0.0052f, 0.302f, 0.790f, 0.150f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Dreamy Bloom Keys", "Motherland R&B - Quiet Storm", {3, 0.004960f, 3344.0f, 0.230f, 0.350f, 0.0096f, 1.104f, 0.720f, 1.232f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Warm Aurora Strings", "Motherland R&B - Quiet Storm", {0, 0.014300f, 2834.0f, 0.130f, 0.300f, 0.3500f, 1.400f, 0.910f, 1.320f, 0.150f}, 0.420f, 0.500f, 0.080f},
 {"Infinite Crown Bass", "Motherland R&B - Quiet Storm", {0, 0.000000f, 476.7f, 0.255f, 0.500f, 0.0052f, 0.302f, 0.790f, 0.150f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Motherland Meadow Pads", "Motherland R&B - Quiet Storm", {3, 0.012780f, 1557.0f, 0.250f, 0.300f, 0.8775f, 2.552f, 0.850f, 2.400f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Velvet Whisper Keys", "Motherland R&B - Nu-Jazz", {3, 0.005200f, 3488.0f, 0.130f, 0.400f, 0.0100f, 1.200f, 0.750f, 0.968f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Golden Horizon Leads", "Motherland R&B - Nu-Jazz", {0, 0.004080f, 4767.0f, 0.325f, 0.400f, 0.0156f, 0.486f, 0.750f, 0.423f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Midnight Ember Bass", "Motherland R&B - Nu-Jazz", {0, 0.000000f, 363.3f, 0.280f, 0.550f, 0.0054f, 0.325f, 0.820f, 0.160f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Crystal Mirage Guitar", "Motherland R&B - Nu-Jazz", {6, 0.000000f, 4368.0f, 0.175f, 0.500f, 0.0042f, 1.012f, 0.380f, 0.742f, 0.920f}, 0.300f, 0.250f, 0.180f},
 {"Liquid Heart Organ", "Motherland R&B - Acid Jazz", {3, 0.000000f, 5902.0f, 0.095f, 0.100f, 0.0130f, 1.080f, 0.920f, 0.329f, 0.450f}, 0.280f, 0.350f, 0.050f},
 {"Celestial Garden Bass", "Motherland R&B - Acid Jazz", {0, 0.000000f, 363.3f, 0.280f, 0.550f, 0.0054f, 0.325f, 0.820f, 0.160f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Amber Temple Keys", "Motherland R&B - Acid Jazz", {3, 0.005920f, 2912.0f, 0.205f, 0.400f, 0.0112f, 1.104f, 0.750f, 1.166f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Royal Tide Guitar", "Motherland R&B - Acid Jazz", {6, 0.000000f, 4584.0f, 0.200f, 0.400f, 0.0043f, 1.100f, 0.320f, 0.784f, 0.920f}, 0.300f, 0.250f, 0.180f},
 {"Moonlit River Keys", "Motherland R&B - Jazz-Funk", {3, 0.005680f, 2768.0f, 0.180f, 0.350f, 0.0108f, 1.392f, 0.720f, 1.100f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Silk Halo Bass", "Motherland R&B - Jazz-Funk", {0, 0.000000f, 382.2f, 0.305f, 0.600f, 0.0056f, 0.258f, 0.850f, 0.170f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Honey Sanctuary Guitar", "Motherland R&B - Jazz-Funk", {6, 0.000000f, 4584.0f, 0.200f, 0.400f, 0.0043f, 1.100f, 0.320f, 0.784f, 0.920f}, 0.300f, 0.250f, 0.180f},
 {"Emerald Voyage Leads", "Motherland R&B - Jazz-Funk", {0, 0.004800f, 4200.0f, 0.300f, 0.450f, 0.0180f, 0.486f, 0.780f, 0.396f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Scarlet Harbor Keys", "Motherland R&B - Lo-Fi Chillhop", {3, 0.005920f, 2912.0f, 0.205f, 0.400f, 0.0112f, 1.104f, 0.750f, 1.166f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Ivory Cascade Pads", "Motherland R&B - Lo-Fi Chillhop", {3, 0.013860f, 1719.0f, 0.300f, 0.250f, 0.9425f, 2.200f, 0.820f, 2.688f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Cosmic Palace Bass", "Motherland R&B - Lo-Fi Chillhop", {0, 0.000000f, 420.0f, 0.230f, 0.550f, 0.0060f, 0.302f, 0.820f, 0.141f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Soulful Legacy Plucks", "Motherland R&B - Lo-Fi Chillhop", {6, 0.000000f, 5852.0f, 0.175f, 0.650f, 0.0031f, 0.812f, 0.210f, 0.517f, 0.960f}, 0.300f, 0.150f, 0.200f},
 {"Dreamy Meadow Organ", "Motherland R&B - Classic Soul Motown", {3, 0.000000f, 4966.0f, 0.170f, 0.100f, 0.0145f, 1.000f, 0.920f, 0.392f, 0.450f}, 0.280f, 0.350f, 0.050f},
 {"Warm Bloom Strings", "Motherland R&B - Classic Soul Motown", {0, 0.017600f, 2600.0f, 0.130f, 0.250f, 0.4200f, 1.512f, 0.880f, 1.320f, 0.150f}, 0.420f, 0.500f, 0.080f},
 {"Infinite Aurora Bass", "Motherland R&B - Classic Soul Motown", {0, 0.000000f, 438.9f, 0.255f, 0.600f, 0.0062f, 0.325f, 0.850f, 0.150f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Motherland Crown Keys", "Motherland R&B - Classic Soul Motown", {3, 0.006880f, 3488.0f, 0.180f, 0.300f, 0.0128f, 1.104f, 0.690f, 1.100f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Velvet Mirage Keys", "Motherland R&B - New Jack Swing", {3, 0.006400f, 3200.0f, 0.130f, 0.350f, 0.0120f, 1.296f, 0.720f, 0.968f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Golden Whisper Bass", "Motherland R&B - New Jack Swing", {0, 0.000000f, 438.9f, 0.255f, 0.600f, 0.0062f, 0.325f, 0.850f, 0.150f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Midnight Horizon Leads", "Motherland R&B - New Jack Swing", {0, 0.005160f, 4578.0f, 0.350f, 0.400f, 0.0192f, 0.414f, 0.750f, 0.450f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Crystal Ember Plucks", "Motherland R&B - New Jack Swing", {6, 0.000000f, 6356.0f, 0.225f, 0.600f, 0.0033f, 0.700f, 0.180f, 0.583f, 0.960f}, 0.300f, 0.150f, 0.200f},
 {"Liquid Tide Bass", "Motherland R&B - P-Funk G-Funk", {0, 0.000000f, 438.9f, 0.255f, 0.600f, 0.0062f, 0.325f, 0.850f, 0.150f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Celestial Heart Leads", "Motherland R&B - P-Funk G-Funk", {0, 0.005160f, 4578.0f, 0.350f, 0.400f, 0.0192f, 0.414f, 0.750f, 0.450f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Amber Garden Keys", "Motherland R&B - P-Funk G-Funk", {3, 0.007120f, 3632.0f, 0.205f, 0.350f, 0.0132f, 1.200f, 0.720f, 1.166f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Royal Temple Pads", "Motherland R&B - P-Funk G-Funk", {3, 0.016560f, 1557.0f, 0.300f, 0.350f, 1.1050f, 2.376f, 0.880f, 2.688f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Moonlit Voyage Organ", "Motherland R&B - Retro Soul", {3, 0.000000f, 5668.0f, 0.120f, 0.100f, 0.0160f, 0.920f, 0.920f, 0.350f, 0.450f}, 0.280f, 0.350f, 0.050f},
 {"Silk River Guitar", "Motherland R&B - Retro Soul", {6, 0.000000f, 5448.0f, 0.175f, 0.450f, 0.0049f, 1.100f, 0.350f, 0.742f, 0.920f}, 0.300f, 0.250f, 0.180f},
 {"Honey Halo Strings", "Motherland R&B - Retro Soul", {0, 0.020240f, 2249.0f, 0.230f, 0.300f, 0.4760f, 1.512f, 0.910f, 1.680f, 0.150f}, 0.420f, 0.500f, 0.080f},
 {"Emerald Sanctuary Keys", "Motherland R&B - Retro Soul", {3, 0.007600f, 2912.0f, 0.130f, 0.300f, 0.0140f, 1.392f, 0.690f, 0.968f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Scarlet Legacy Plucks", "Motherland R&B - UK Garage 2-Step", {6, 0.000000f, 6356.0f, 0.225f, 0.600f, 0.0033f, 0.700f, 0.180f, 0.583f, 0.960f}, 0.300f, 0.150f, 0.200f},
 {"Ivory Harbor Bass", "Motherland R&B - UK Garage 2-Step", {0, 0.000000f, 363.3f, 0.330f, 0.600f, 0.0068f, 0.302f, 0.850f, 0.179f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Cosmic Cascade Pads", "Motherland R&B - UK Garage 2-Step", {3, 0.017100f, 1638.0f, 0.200f, 0.250f, 1.1375f, 2.552f, 0.820f, 2.112f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Soulful Palace Leads", "Motherland R&B - UK Garage 2-Step", {0, 0.005880f, 4011.0f, 0.325f, 0.450f, 0.0216f, 0.414f, 0.780f, 0.423f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Dreamy Crown Plucks", "Motherland R&B - Alte Afro-Soul", {6, 0.000000f, 4844.0f, 0.250f, 0.650f, 0.0034f, 0.756f, 0.210f, 0.616f, 0.960f}, 0.300f, 0.150f, 0.200f},
 {"Warm Meadow Keys", "Motherland R&B - Alte Afro-Soul", {3, 0.007600f, 2912.0f, 0.130f, 0.300f, 0.0140f, 1.392f, 0.690f, 0.968f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Infinite Bloom Bass", "Motherland R&B - Alte Afro-Soul", {0, 0.000000f, 401.1f, 0.255f, 0.550f, 0.0072f, 0.258f, 0.820f, 0.150f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Motherland Aurora Flute", "Motherland R&B - Alte Afro-Soul", {3, 0.002020f, 2400.0f, 0.120f, 0.250f, 0.1295f, 0.700f, 0.930f, 0.500f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Velvet Ember Guitar", "Motherland R&B - Bedroom Pop Indie Soul", {6, 0.000000f, 4368.0f, 0.100f, 0.400f, 0.0053f, 1.276f, 0.320f, 0.616f, 0.920f}, 0.300f, 0.250f, 0.180f},
 {"Golden Mirage Pads", "Motherland R&B - Bedroom Pop Indie Soul", {3, 0.017640f, 1719.0f, 0.225f, 0.300f, 1.1700f, 2.024f, 0.850f, 2.256f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Midnight Whisper Keys", "Motherland R&B - Bedroom Pop Indie Soul", {3, 0.008080f, 3200.0f, 0.180f, 0.400f, 0.0148f, 1.200f, 0.750f, 1.100f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Crystal Horizon Bass", "Motherland R&B - Bedroom Pop Indie Soul", {0, 0.000000f, 438.9f, 0.305f, 0.500f, 0.0076f, 0.302f, 0.790f, 0.170f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Liquid Temple Keys", "Motherland R&B - Funk Boogie", {3, 0.007840f, 3056.0f, 0.155f, 0.350f, 0.0144f, 1.104f, 0.720f, 1.034f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Celestial Tide Bass", "Motherland R&B - Funk Boogie", {0, 0.000000f, 420.0f, 0.280f, 0.600f, 0.0074f, 0.280f, 0.850f, 0.160f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Amber Heart Leads", "Motherland R&B - Funk Boogie", {0, 0.006240f, 4389.0f, 0.375f, 0.400f, 0.0228f, 0.486f, 0.750f, 0.477f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Royal Garden Plucks", "Motherland R&B - Funk Boogie", {6, 0.000000f, 6104.0f, 0.250f, 0.600f, 0.0039f, 0.812f, 0.180f, 0.616f, 0.960f}, 0.300f, 0.150f, 0.200f},
 {"Concert Grand", "Motherland R&B - Grand Piano Soul Keys", {3, 0.002240f, 4393.0f, 0.100f, 0.450f, 0.0044f, 2.376f, 0.480f, 1.600f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Warm Neo Soul Piano", "Motherland R&B - Grand Piano Soul Keys", {3, 0.002360f, 4600.0f, 0.125f, 0.350f, 0.0046f, 2.552f, 0.420f, 1.696f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Dark Neo Soul Keys", "Motherland R&B - Grand Piano Soul Keys", {3, 0.002480f, 4807.0f, 0.150f, 0.400f, 0.0048f, 2.024f, 0.450f, 1.792f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Bright R&B Piano", "Motherland R&B - Grand Piano Soul Keys", {3, 0.002600f, 5014.0f, 0.050f, 0.450f, 0.0050f, 2.200f, 0.480f, 1.408f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Vintage Soul Piano", "Motherland R&B - Grand Piano Soul Keys", {3, 0.002720f, 5221.0f, 0.075f, 0.350f, 0.0052f, 2.376f, 0.420f, 1.504f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Mellow Electric Keys", "Motherland R&B - Grand Piano Soul Keys", {3, 0.002840f, 3979.0f, 0.100f, 0.400f, 0.0054f, 2.552f, 0.450f, 1.600f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Gospel Worship Piano", "Motherland R&B - Grand Piano Soul Keys", {3, 0.002960f, 4186.0f, 0.125f, 0.450f, 0.0056f, 2.024f, 0.480f, 1.696f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Smooth Contemporary Keys", "Motherland R&B - Grand Piano Soul Keys", {3, 0.003080f, 4393.0f, 0.150f, 0.350f, 0.0058f, 2.200f, 0.420f, 1.792f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Deep Warm Chord Keys", "Motherland R&B - Grand Piano Soul Keys", {3, 0.003200f, 4600.0f, 0.050f, 0.400f, 0.0060f, 2.376f, 0.450f, 1.408f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Soft Felt Grand", "Motherland R&B - Grand Piano Soul Keys", {3, 0.003320f, 4807.0f, 0.075f, 0.450f, 0.0062f, 2.552f, 0.480f, 1.504f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Layered Piano Texture", "Motherland R&B - Grand Piano Soul Keys", {3, 0.003440f, 5014.0f, 0.100f, 0.350f, 0.0064f, 2.024f, 0.420f, 1.600f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Atmospheric Piano Keys", "Motherland R&B - Grand Piano Soul Keys", {3, 0.003560f, 5221.0f, 0.125f, 0.400f, 0.0066f, 2.200f, 0.450f, 1.696f, 0.180f}, 0.300f, 0.120f, 0.060f},
 {"Ocean Velvet Pad", "Motherland R&B - Wave Pads", {3, 0.010080f, 1719.0f, 0.250f, 0.350f, 0.7150f, 2.376f, 0.880f, 2.400f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Cathedral Air Pad", "Motherland R&B - Wave Pads", {3, 0.010620f, 1800.0f, 0.275f, 0.250f, 0.7475f, 2.552f, 0.820f, 2.544f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Worship Glory Pad", "Motherland R&B - Wave Pads", {3, 0.011160f, 1881.0f, 0.300f, 0.300f, 0.7800f, 2.024f, 0.850f, 2.688f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Neo Soul Cloud Pad", "Motherland R&B - Wave Pads", {3, 0.011700f, 1962.0f, 0.200f, 0.350f, 0.8125f, 2.200f, 0.880f, 2.112f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Lo Fi Sunset Pad", "Motherland R&B - Wave Pads", {3, 0.012240f, 2043.0f, 0.225f, 0.250f, 0.8450f, 2.376f, 0.820f, 2.256f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Cinematic Bloom Pad", "Motherland R&B - Wave Pads", {3, 0.012780f, 1557.0f, 0.250f, 0.300f, 0.8775f, 2.552f, 0.850f, 2.400f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Rainforest Dream Pad", "Motherland R&B - Wave Pads", {3, 0.013320f, 1638.0f, 0.275f, 0.350f, 0.9100f, 2.024f, 0.880f, 2.544f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Golden Hour Pad", "Motherland R&B - Wave Pads", {3, 0.013860f, 1719.0f, 0.300f, 0.250f, 0.9425f, 2.200f, 0.820f, 2.688f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Infinite Silk Pad", "Motherland R&B - Wave Pads", {3, 0.014400f, 1800.0f, 0.200f, 0.300f, 0.9750f, 2.376f, 0.850f, 2.112f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Motherland Sky Pad", "Motherland R&B - Wave Pads", {3, 0.014940f, 1881.0f, 0.225f, 0.350f, 1.0075f, 2.552f, 0.880f, 2.256f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Velvet Soul Lead", "Motherland R&B - Wave Leads", {0, 0.003360f, 4011.0f, 0.350f, 0.500f, 0.0132f, 0.486f, 0.810f, 0.450f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Chrome Funk Lead", "Motherland R&B - Wave Leads", {0, 0.003540f, 4200.0f, 0.375f, 0.400f, 0.0138f, 0.522f, 0.750f, 0.477f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"G Funk Whistle Lead", "Motherland R&B - Wave Leads", {0, 0.003720f, 4389.0f, 0.400f, 0.450f, 0.0144f, 0.414f, 0.780f, 0.504f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Trap Soul Cry Lead", "Motherland R&B - Wave Leads", {0, 0.003900f, 4578.0f, 0.300f, 0.500f, 0.0150f, 0.450f, 0.810f, 0.396f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Afrobeats Sun Lead", "Motherland R&B - Wave Leads", {0, 0.004080f, 4767.0f, 0.325f, 0.400f, 0.0156f, 0.486f, 0.750f, 0.423f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Retrowave Neon Lead", "Motherland R&B - Wave Leads", {0, 0.004260f, 3633.0f, 0.350f, 0.450f, 0.0162f, 0.522f, 0.780f, 0.450f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Cinematic Hero Lead", "Motherland R&B - Wave Leads", {0, 0.004440f, 3822.0f, 0.375f, 0.500f, 0.0168f, 0.414f, 0.810f, 0.477f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Liquid Dream Lead", "Motherland R&B - Wave Leads", {0, 0.004620f, 4011.0f, 0.400f, 0.400f, 0.0174f, 0.450f, 0.750f, 0.504f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Golden Glide Lead", "Motherland R&B - Wave Leads", {0, 0.004800f, 4200.0f, 0.300f, 0.450f, 0.0180f, 0.486f, 0.780f, 0.396f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Motherland Anthem Lead", "Motherland R&B - Wave Leads", {0, 0.004980f, 4389.0f, 0.325f, 0.500f, 0.0186f, 0.522f, 0.810f, 0.423f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Peculiar Rhodes", "Motherland R&B - Gospel Workstation", {3, 0.004480f, 3056.0f, 0.180f, 0.400f, 0.0088f, 1.296f, 0.750f, 1.100f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Glide Gospel Lead", "Motherland R&B - Gospel Workstation", {3, 0.004720f, 3200.0f, 0.205f, 0.300f, 0.0092f, 1.392f, 0.690f, 1.166f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"FM Tines Glory", "Motherland R&B - Gospel Workstation", {3, 0.004960f, 3344.0f, 0.230f, 0.350f, 0.0096f, 1.104f, 0.720f, 1.232f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Sine Soul Lead", "Motherland R&B - Gospel Workstation", {3, 0.005200f, 3488.0f, 0.130f, 0.400f, 0.0100f, 1.200f, 0.750f, 0.968f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Workstation Strings", "Motherland R&B - Gospel Workstation", {3, 0.005440f, 3632.0f, 0.155f, 0.300f, 0.0104f, 1.296f, 0.690f, 1.034f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"MKS Electric Piano", "Motherland R&B - Gospel Workstation", {3, 0.005680f, 2768.0f, 0.180f, 0.350f, 0.0108f, 1.392f, 0.720f, 1.100f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Juno Chorus Pad", "Motherland R&B - Gospel Workstation", {3, 0.005920f, 2912.0f, 0.205f, 0.400f, 0.0112f, 1.104f, 0.750f, 1.166f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"D50 Glass Bell", "Motherland R&B - Gospel Workstation", {3, 0.006160f, 3056.0f, 0.230f, 0.300f, 0.0116f, 1.200f, 0.690f, 1.232f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"EX5 Hybrid Keys", "Motherland R&B - Gospel Workstation", {3, 0.006400f, 3200.0f, 0.130f, 0.350f, 0.0120f, 1.296f, 0.720f, 0.968f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"SY99 Digital Pad", "Motherland R&B - Gospel Workstation", {3, 0.006640f, 3344.0f, 0.155f, 0.400f, 0.0124f, 1.392f, 0.750f, 1.034f, 0.250f}, 0.320f, 0.280f, 0.120f},
 {"Church Sub Foundation", "Motherland R&B - Dark Bass", {0, 0.000000f, 401.1f, 0.280f, 0.600f, 0.0044f, 0.302f, 0.850f, 0.160f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Sanctuary Moog Bass", "Motherland R&B - Dark Bass", {0, 0.000000f, 420.0f, 0.305f, 0.500f, 0.0046f, 0.325f, 0.790f, 0.170f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Cinematic Braam Bass", "Motherland R&B - Dark Bass", {0, 0.000000f, 438.9f, 0.330f, 0.550f, 0.0048f, 0.258f, 0.820f, 0.179f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Sub Drop Abyss", "Motherland R&B - Dark Bass", {0, 0.000000f, 457.8f, 0.230f, 0.600f, 0.0050f, 0.280f, 0.850f, 0.141f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"TV Dread Bass", "Motherland R&B - Dark Bass", {0, 0.000000f, 476.7f, 0.255f, 0.500f, 0.0052f, 0.302f, 0.790f, 0.150f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Reese Shadow Bass", "Motherland R&B - Dark Bass", {0, 0.000000f, 363.3f, 0.280f, 0.550f, 0.0054f, 0.325f, 0.820f, 0.160f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Game Boss Bass", "Motherland R&B - Dark Bass", {0, 0.000000f, 382.2f, 0.305f, 0.600f, 0.0056f, 0.258f, 0.850f, 0.170f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Organ Pedal Depth", "Motherland R&B - Dark Bass", {0, 0.000000f, 401.1f, 0.330f, 0.500f, 0.0058f, 0.280f, 0.790f, 0.179f, 0.150f}, 0.030f, 0.050f, 0.000f},
 {"Forest Soul Rhodes", "Motherland R&B - Nature Soul", {3, 0.010080f, 1719.0f, 0.250f, 0.350f, 0.7150f, 2.376f, 0.880f, 2.400f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Ocean Soul Pad", "Motherland R&B - Nature Soul", {3, 0.010620f, 1800.0f, 0.275f, 0.250f, 0.7475f, 2.552f, 0.820f, 2.544f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Rain Soul Keys", "Motherland R&B - Nature Soul", {3, 0.011160f, 1881.0f, 0.300f, 0.300f, 0.7800f, 2.024f, 0.850f, 2.688f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Tropical Soul Pluck", "Motherland R&B - Nature Soul", {3, 0.011700f, 1962.0f, 0.200f, 0.350f, 0.8125f, 2.200f, 0.880f, 2.112f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Mountain Soul Strings", "Motherland R&B - Nature Soul", {3, 0.012240f, 2043.0f, 0.225f, 0.250f, 0.8450f, 2.376f, 0.820f, 2.256f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Night Soul Bells", "Motherland R&B - Nature Soul", {3, 0.012780f, 1557.0f, 0.250f, 0.300f, 0.8775f, 2.552f, 0.850f, 2.400f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Garden Soul Flute", "Motherland R&B - Nature Soul", {3, 0.013320f, 1638.0f, 0.275f, 0.350f, 0.9100f, 2.024f, 0.880f, 2.544f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Earth Soul Bass", "Motherland R&B - Nature Soul", {3, 0.013860f, 1719.0f, 0.300f, 0.250f, 0.9425f, 2.200f, 0.820f, 2.688f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Celestial Nature Pad", "Motherland R&B - Nature Soul", {3, 0.014400f, 1800.0f, 0.200f, 0.300f, 0.9750f, 2.376f, 0.850f, 2.112f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Pure Ambient Soul", "Motherland R&B - Nature Soul", {3, 0.014940f, 1881.0f, 0.225f, 0.350f, 1.0075f, 2.552f, 0.880f, 2.256f, 0.350f}, 0.550f, 0.450f, 0.180f},
 {"Pure Alto Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001120f, 2292.0f, 0.120f, 0.250f, 0.0770f, 0.756f, 0.930f, 0.500f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Warm Ceramic Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001180f, 2400.0f, 0.145f, 0.150f, 0.0805f, 0.812f, 0.870f, 0.530f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Breath Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001240f, 2508.0f, 0.170f, 0.200f, 0.0840f, 0.644f, 0.900f, 0.560f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Deep Chamber Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001300f, 2616.0f, 0.070f, 0.250f, 0.0875f, 0.700f, 0.930f, 0.440f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Fairy Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001360f, 2724.0f, 0.095f, 0.150f, 0.0910f, 0.756f, 0.870f, 0.470f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Ancient Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001420f, 2076.0f, 0.120f, 0.200f, 0.0945f, 0.812f, 0.900f, 0.500f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Hero Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001480f, 2184.0f, 0.145f, 0.250f, 0.0980f, 0.644f, 0.930f, 0.530f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Enchanted Forest Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001540f, 2292.0f, 0.170f, 0.150f, 0.1015f, 0.700f, 0.870f, 0.560f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Celestial Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001600f, 2400.0f, 0.070f, 0.200f, 0.1050f, 0.756f, 0.900f, 0.440f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Dream Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001660f, 2508.0f, 0.095f, 0.250f, 0.1085f, 0.812f, 0.930f, 0.470f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Glass Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001720f, 2616.0f, 0.120f, 0.150f, 0.1120f, 0.644f, 0.870f, 0.500f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Crystal Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001780f, 2724.0f, 0.145f, 0.200f, 0.1155f, 0.700f, 0.900f, 0.530f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"FM Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001840f, 2076.0f, 0.170f, 0.250f, 0.1190f, 0.756f, 0.930f, 0.560f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Neon Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001900f, 2184.0f, 0.070f, 0.150f, 0.1225f, 0.812f, 0.870f, 0.440f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Ethereal Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.001960f, 2292.0f, 0.095f, 0.200f, 0.1260f, 0.644f, 0.900f, 0.470f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Whispering Ocarina", "Motherland R&B - Ocarina Universe", {3, 0.002020f, 2400.0f, 0.120f, 0.250f, 0.1295f, 0.700f, 0.930f, 0.500f, 0.080f}, 0.380f, 0.150f, 0.180f},
 {"Anime Opening Lead", "Motherland R&B - Anime Adventure Game", {0, 0.003360f, 4011.0f, 0.350f, 0.500f, 0.0132f, 0.486f, 0.810f, 0.450f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Sakura Keys", "Motherland R&B - Anime Adventure Game", {0, 0.003540f, 4200.0f, 0.375f, 0.400f, 0.0138f, 0.522f, 0.750f, 0.477f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Adventure Hero Lead", "Motherland R&B - Anime Adventure Game", {0, 0.003720f, 4389.0f, 0.400f, 0.450f, 0.0144f, 0.414f, 0.780f, 0.504f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"JRPG Town Piano", "Motherland R&B - Anime Adventure Game", {0, 0.003900f, 4578.0f, 0.300f, 0.500f, 0.0150f, 0.450f, 0.810f, 0.396f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Crystal Save Point Bell", "Motherland R&B - Anime Adventure Game", {0, 0.004080f, 4767.0f, 0.325f, 0.400f, 0.0156f, 0.486f, 0.750f, 0.423f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Classic Game Pluck", "Motherland R&B - Anime Adventure Game", {0, 0.004260f, 3633.0f, 0.350f, 0.450f, 0.0162f, 0.522f, 0.780f, 0.450f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Fantasy Castle Strings", "Motherland R&B - Anime Adventure Game", {0, 0.004440f, 3822.0f, 0.375f, 0.500f, 0.0168f, 0.414f, 0.810f, 0.477f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Battle Theme Brass", "Motherland R&B - Anime Adventure Game", {0, 0.004620f, 4011.0f, 0.400f, 0.400f, 0.0174f, 0.450f, 0.750f, 0.504f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Dream Town Pad", "Motherland R&B - Anime Adventure Game", {0, 0.004800f, 4200.0f, 0.300f, 0.450f, 0.0180f, 0.486f, 0.780f, 0.396f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Final Boss Organ", "Motherland R&B - Anime Adventure Game", {0, 0.004980f, 4389.0f, 0.325f, 0.500f, 0.0186f, 0.522f, 0.810f, 0.423f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Pixel Heart Lead", "Motherland R&B - Anime Adventure Game", {0, 0.005160f, 4578.0f, 0.350f, 0.400f, 0.0192f, 0.414f, 0.750f, 0.450f, 0.200f}, 0.280f, 0.180f, 0.220f},
 {"Moon Kingdom Choir", "Motherland R&B - Anime Adventure Game", {0, 0.005340f, 4767.0f, 0.375f, 0.450f, 0.0198f, 0.450f, 0.780f, 0.477f, 0.200f}, 0.280f, 0.180f, 0.220f},
};
inline constexpr int numPresets = (int)(sizeof(presets)/sizeof(presets[0]));

inline uint32_t mix32(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);}
inline float limf(float v,float lo,float hi){return std::max(lo,std::min(hi,v));}
// Deterministic endless generator: same index always recalls the same sound.
// Index decodes across genre x family x world x character x engine x voicing x FX mode,
// then a seeded hash varies parameters inside musical, family-safe ranges.
inline Item generate(int64_t index){
    int64_t n = ((index % conceptCount) + conceptCount) % conceptCount;
    auto take=[&](int m){int v=(int)(n%m); n/=m; return v;};
    const int fx=take(numFxModes), voicing=take(numVoicings), engineAxis=take(numEngines);
    const int character=take(numCharacters), world=take(numWorlds), family=take(numFamilies), genre=take(numGenres);
    uint32_t h=mix32((uint32_t)(index+1)*2654435761u ^ (uint32_t)(genre*131+family*17+world*7+character));
    auto rnd=[&](float a,float b){h=mix32(h+0x9e3779b9u); return a+(float)(h>>8)/16777216.0f*(b-a);};
    // Family-safe musical templates: cutoff, attack, decay, sustain, release
    static const float tmpl[30][5]={
      {3200,.01,1.2,.75,1.2},{1800,.65,2.2,.85,2.4},{3400,.008,1.1,.72,1.0},{3000,.006,1.4,.7,1.1},
      {4600,.004,2.2,.45,1.6},{5600,.002,.7,.18,.55},{4200,.012,.45,.78,.45},{8200,.001,1.4,.08,1.8},
      {6200,.001,.9,.12,1.0},{420,.004,.28,.82,.16},{180,.003,.35,.9,.2},{2600,.28,1.4,.88,1.5},
      {3000,.35,1.8,.85,1.8},{3000,.45,1.8,.92,1.9},{2800,.2,1.2,.85,1.2},{2400,.07,.7,.9,.5},
      {4800,.003,1.1,.35,.7},{3600,.06,.8,.8,.6},{2200,.3,1.6,.85,1.8},{5000,.01,.8,.65,.8},
      {3400,.15,1.4,.8,1.4},{1600,.8,2.5,.88,2.8},{2800,.5,2.0,.85,2.2},{6000,.02,.6,.4,.7},
      {1400,1.0,3.0,.9,3.0},{300,.8,2.5,.9,2.5},{7000,.002,.5,.1,.6},{3800,.005,.25,.45,.25},
      {5000,.4,1.5,.5,1.5},{6500,.001,.4,.05,.5}};
    const float* t=tmpl[family];
    // Engine axis is real, with musical guardrails: drums only for rhythmic/FX families,
    // vocal engine favored for choir/vocal, string engine for plucked/string families.
    int engine=engineAxis;
    if(engine==5 && family!=27 && family!=29) engine=(family%2?1:4);
    if(family==13||family==14) engine=7;
    if(family==5||family==16) engine=6;
    Patch p; p.engine=engine;
    p.detune=rnd(0.0f, engine==1?0.022f:0.012f);
    p.cutoff=limf(t[0]*rnd(0.55f,1.8f)*(1.0f+voicing*0.03f),180.0f,12000.0f);
    p.res=rnd(0.03f, engine==4?0.9f:0.55f);
    p.env=rnd(0.05f,0.85f);
    p.a=limf(t[1]*rnd(0.6f,1.6f),0.001f,2.0f);
    p.d=limf(t[2]*rnd(0.6f,1.6f),0.05f,3.0f);
    p.s=limf(t[3]*rnd(0.8f,1.15f),0.03f,1.0f);
    p.r=limf(t[4]*rnd(0.6f,1.6f),0.05f,4.0f);
    p.mod=engine==2?rnd(0.2f,3.8f):rnd(0.0f,1.0f);
    const float fxAmt=0.12f+fx*0.05f;
    Item out; out.patch=p;
    out.reverb=limf(fxAmt*rnd(0.5f,1.4f),0.0f,0.65f);
    out.chorus=limf(fxAmt*rnd(0.2f,1.2f),0.0f,0.65f);
    out.delay=limf(fxAmt*rnd(0.0f,1.0f),0.0f,0.55f);
    out.name=std::string(characters[character])+" "+worlds[world]+" "+families[family]+" - "+genres[genre];
    return out;
}
} // namespace motherland
