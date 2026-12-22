#pragma once
// Motherland Pianos & Keys — realistic piano/keys recipes for INFINITE GALAXIES.
// Single-Patch compatible presets + 3-layer realism recipes (hammer/body/resonance)
// + endless piano concept generator. No multisampling, no SFZ.
#include "MotherlandPresets.h"
#include <string>

namespace motherland {
inline const char* pianoTypes[24] { "Concert Grand", "Studio Grand", "Warm Neo Soul Grand", "Dark Neo Soul Piano", "Bright R&B Piano", "Vintage Soul Piano", "Soft Felt Grand", "Gospel Worship Grand", "Cinematic Grand", "Intimate Upright", "Honky Tonk Piano", "Prepared Piano", "Rhodes Stage Piano", "Velvet Rhodes", "Wurlitzer Soul Keys", "CP Electric Grand", "DX FM Piano", "MKS Electric Piano", "Neo Soul Keys Studio", "Clavinet Funk Keys", "Harpsichord", "Toy Piano", "Music Box Piano", "Layered Piano Texture" };
inline const char* pianoRooms[16] { "Concert Hall", "Studio Room", "Cathedral", "Velvet Lounge", "Small Church", "Grand Palace", "Intimate Bedroom", "Ocean Shore", "Mountain Cabin", "Jazz Club", "Gospel Sanctuary", "Cinematic Stage", "Rainy Window", "Sunset Garden", "Moonlit Hall", "Motherland Home" };
inline const char* pianoTouches[12] { "Feather Soft", "Gentle", "Warm", "Expressive", "Soulful", "Gospel Power", "Jazz Light", "Cinematic", "Intimate", "Bright Attack", "Round Tone", "Deep Resonance" };
inline const char* pianoEras[12] { "Classical", "Motown", "1970s Soul", "Quiet Storm", "1990s R&B", "Neo Soul", "Contemporary", "Future Soul", "Vintage Tape", "Modern Studio", "Timeless", "Motherland" };
inline const char* pianoCharacters[24] { "Velvet", "Golden", "Crystal", "Liquid", "Warm", "Dreamy", "Majestic", "Intimate", "Shimmering", "Deep", "Bright", "Soft", "Rich", "Luminous", "Soulful", "Infinite", "Amber", "Ivory", "Honey", "Midnight", "Royal", "Gentle", "Expressive", "Motherland" };
inline constexpr int64_t pianoConceptCount = 35672555520LL; // 35,672,555,520 piano concepts
// Layered realism recipe: hammer attack (FM) + body (wavetable) + string resonance.
struct LayeredPiano { const char* name; Patch hammer, body, resonance; float hammerLevel, bodyLevel, resonanceLevel, reverb, chorus, delay; };
// Hand-crafted piano/keys presets: 96 (24 types x 4 touches)
inline const Preset pianoPresets[] = {
 {"Concert Grand Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 5200.0f, 0.080f, 0.500f, 0.0030f, 2.800f, 0.420f, 1.800f, 0.220f}, 0.340f, 0.080f, 0.040f},
 {"Concert Grand Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 4264.0f, 0.080f, 0.500f, 0.0030f, 3.024f, 0.420f, 2.016f, 0.220f}, 0.340f, 0.080f, 0.040f},
 {"Concert Grand Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 5824.0f, 0.080f, 0.500f, 0.0030f, 2.632f, 0.420f, 1.656f, 0.220f}, 0.340f, 0.080f, 0.040f},
 {"Concert Grand Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 3536.0f, 0.080f, 0.500f, 0.0030f, 3.220f, 0.420f, 2.250f, 0.220f}, 0.340f, 0.080f, 0.040f},
 {"Studio Grand Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 4800.0f, 0.100f, 0.480f, 0.0040f, 2.500f, 0.450f, 1.600f, 0.200f}, 0.300f, 0.100f, 0.050f},
 {"Studio Grand Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 3936.0f, 0.100f, 0.480f, 0.0040f, 2.700f, 0.450f, 1.792f, 0.200f}, 0.300f, 0.100f, 0.050f},
 {"Studio Grand Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 5376.0f, 0.100f, 0.480f, 0.0040f, 2.350f, 0.450f, 1.472f, 0.200f}, 0.300f, 0.100f, 0.050f},
 {"Studio Grand Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 3264.0f, 0.100f, 0.480f, 0.0040f, 2.875f, 0.450f, 2.000f, 0.200f}, 0.300f, 0.100f, 0.050f},
 {"Warm Neo Soul Grand Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 3600.0f, 0.120f, 0.420f, 0.0050f, 2.400f, 0.520f, 1.700f, 0.180f}, 0.360f, 0.180f, 0.080f},
 {"Warm Neo Soul Grand Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 2952.0f, 0.120f, 0.420f, 0.0050f, 2.592f, 0.520f, 1.904f, 0.180f}, 0.360f, 0.180f, 0.080f},
 {"Warm Neo Soul Grand Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 4032.0f, 0.120f, 0.420f, 0.0050f, 2.256f, 0.520f, 1.564f, 0.180f}, 0.360f, 0.180f, 0.080f},
 {"Warm Neo Soul Grand Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 2448.0f, 0.120f, 0.420f, 0.0050f, 2.760f, 0.520f, 2.125f, 0.180f}, 0.360f, 0.180f, 0.080f},
 {"Dark Neo Soul Piano Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 2400.0f, 0.140f, 0.380f, 0.0060f, 2.200f, 0.550f, 1.800f, 0.160f}, 0.400f, 0.220f, 0.100f},
 {"Dark Neo Soul Piano Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 1968.0f, 0.140f, 0.380f, 0.0060f, 2.376f, 0.550f, 2.016f, 0.160f}, 0.400f, 0.220f, 0.100f},
 {"Dark Neo Soul Piano Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 2688.0f, 0.140f, 0.380f, 0.0060f, 2.068f, 0.550f, 1.656f, 0.160f}, 0.400f, 0.220f, 0.100f},
 {"Dark Neo Soul Piano Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 1632.0f, 0.140f, 0.380f, 0.0060f, 2.530f, 0.550f, 2.250f, 0.160f}, 0.400f, 0.220f, 0.100f},
 {"Bright R&B Piano Pure", "Motherland R&B - Pianos Keys", {2, 0.000000f, 6800.0f, 0.060f, 0.620f, 0.0020f, 1.800f, 0.380f, 1.200f, 1.400f}, 0.260f, 0.100f, 0.060f},
 {"Bright R&B Piano Velvet", "Motherland R&B - Pianos Keys", {2, 0.001500f, 5576.0f, 0.060f, 0.620f, 0.0020f, 1.944f, 0.380f, 1.344f, 1.400f}, 0.260f, 0.100f, 0.060f},
 {"Bright R&B Piano Golden", "Motherland R&B - Pianos Keys", {2, 0.003000f, 7616.0f, 0.060f, 0.620f, 0.0020f, 1.692f, 0.380f, 1.104f, 1.400f}, 0.260f, 0.100f, 0.060f},
 {"Bright R&B Piano Midnight", "Motherland R&B - Pianos Keys", {2, 0.004500f, 4624.0f, 0.060f, 0.620f, 0.0020f, 2.070f, 0.380f, 1.500f, 1.400f}, 0.260f, 0.100f, 0.060f},
 {"Vintage Soul Piano Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 3000.0f, 0.160f, 0.400f, 0.0050f, 2.000f, 0.500f, 1.500f, 0.240f}, 0.340f, 0.240f, 0.080f},
 {"Vintage Soul Piano Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 2460.0f, 0.160f, 0.400f, 0.0050f, 2.160f, 0.500f, 1.680f, 0.240f}, 0.340f, 0.240f, 0.080f},
 {"Vintage Soul Piano Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 3360.0f, 0.160f, 0.400f, 0.0050f, 1.880f, 0.500f, 1.380f, 0.240f}, 0.340f, 0.240f, 0.080f},
 {"Vintage Soul Piano Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 2040.0f, 0.160f, 0.400f, 0.0050f, 2.300f, 0.500f, 1.875f, 0.240f}, 0.340f, 0.240f, 0.080f},
 {"Soft Felt Grand Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 1900.0f, 0.100f, 0.300f, 0.0080f, 2.600f, 0.480f, 2.000f, 0.120f}, 0.420f, 0.140f, 0.050f},
 {"Soft Felt Grand Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 1558.0f, 0.100f, 0.300f, 0.0080f, 2.808f, 0.480f, 2.240f, 0.120f}, 0.420f, 0.140f, 0.050f},
 {"Soft Felt Grand Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 2128.0f, 0.100f, 0.300f, 0.0080f, 2.444f, 0.480f, 1.840f, 0.120f}, 0.420f, 0.140f, 0.050f},
 {"Soft Felt Grand Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 1292.0f, 0.100f, 0.300f, 0.0080f, 2.990f, 0.480f, 2.500f, 0.120f}, 0.420f, 0.140f, 0.050f},
 {"Gospel Worship Grand Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 5000.0f, 0.090f, 0.520f, 0.0030f, 2.700f, 0.500f, 1.900f, 0.240f}, 0.440f, 0.160f, 0.060f},
 {"Gospel Worship Grand Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 4100.0f, 0.090f, 0.520f, 0.0030f, 2.916f, 0.500f, 2.128f, 0.240f}, 0.440f, 0.160f, 0.060f},
 {"Gospel Worship Grand Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 5600.0f, 0.090f, 0.520f, 0.0030f, 2.538f, 0.500f, 1.748f, 0.240f}, 0.440f, 0.160f, 0.060f},
 {"Gospel Worship Grand Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 3400.0f, 0.090f, 0.520f, 0.0030f, 3.105f, 0.500f, 2.375f, 0.240f}, 0.440f, 0.160f, 0.060f},
 {"Cinematic Grand Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 5600.0f, 0.070f, 0.460f, 0.0040f, 3.000f, 0.400f, 2.400f, 0.200f}, 0.580f, 0.100f, 0.080f},
 {"Cinematic Grand Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 4592.0f, 0.070f, 0.460f, 0.0040f, 3.240f, 0.400f, 2.688f, 0.200f}, 0.580f, 0.100f, 0.080f},
 {"Cinematic Grand Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 6272.0f, 0.070f, 0.460f, 0.0040f, 2.820f, 0.400f, 2.208f, 0.200f}, 0.580f, 0.100f, 0.080f},
 {"Cinematic Grand Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 3808.0f, 0.070f, 0.460f, 0.0040f, 3.450f, 0.400f, 3.000f, 0.200f}, 0.580f, 0.100f, 0.080f},
 {"Intimate Upright Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 3400.0f, 0.140f, 0.440f, 0.0040f, 1.700f, 0.420f, 1.100f, 0.260f}, 0.280f, 0.120f, 0.040f},
 {"Intimate Upright Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 2788.0f, 0.140f, 0.440f, 0.0040f, 1.836f, 0.420f, 1.232f, 0.260f}, 0.280f, 0.120f, 0.040f},
 {"Intimate Upright Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 3808.0f, 0.140f, 0.440f, 0.0040f, 1.598f, 0.420f, 1.012f, 0.260f}, 0.280f, 0.120f, 0.040f},
 {"Intimate Upright Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 2312.0f, 0.140f, 0.440f, 0.0040f, 1.955f, 0.420f, 1.375f, 0.260f}, 0.280f, 0.120f, 0.040f},
 {"Honky Tonk Piano Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 4200.0f, 0.200f, 0.500f, 0.0030f, 1.400f, 0.360f, 0.900f, 0.550f}, 0.220f, 0.300f, 0.050f},
 {"Honky Tonk Piano Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 3444.0f, 0.200f, 0.500f, 0.0030f, 1.512f, 0.360f, 1.008f, 0.550f}, 0.220f, 0.300f, 0.050f},
 {"Honky Tonk Piano Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 4704.0f, 0.200f, 0.500f, 0.0030f, 1.316f, 0.360f, 0.828f, 0.550f}, 0.220f, 0.300f, 0.050f},
 {"Honky Tonk Piano Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 2856.0f, 0.200f, 0.500f, 0.0030f, 1.610f, 0.360f, 1.125f, 0.550f}, 0.220f, 0.300f, 0.050f},
 {"Prepared Piano Pure", "Motherland R&B - Pianos Keys", {6, 0.000000f, 6000.0f, 0.250f, 0.600f, 0.0020f, 1.200f, 0.250f, 0.800f, 0.900f}, 0.360f, 0.100f, 0.180f},
 {"Prepared Piano Velvet", "Motherland R&B - Pianos Keys", {6, 0.001500f, 4920.0f, 0.250f, 0.600f, 0.0020f, 1.296f, 0.250f, 0.896f, 0.900f}, 0.360f, 0.100f, 0.180f},
 {"Prepared Piano Golden", "Motherland R&B - Pianos Keys", {6, 0.003000f, 6720.0f, 0.250f, 0.600f, 0.0020f, 1.128f, 0.250f, 0.736f, 0.900f}, 0.360f, 0.100f, 0.180f},
 {"Prepared Piano Midnight", "Motherland R&B - Pianos Keys", {6, 0.004500f, 4080.0f, 0.250f, 0.600f, 0.0020f, 1.380f, 0.250f, 1.000f, 0.900f}, 0.360f, 0.100f, 0.180f},
 {"Rhodes Stage Piano Pure", "Motherland R&B - Pianos Keys", {2, 0.000000f, 3800.0f, 0.120f, 0.450f, 0.0040f, 2.000f, 0.550f, 1.400f, 1.100f}, 0.300f, 0.420f, 0.100f},
 {"Rhodes Stage Piano Velvet", "Motherland R&B - Pianos Keys", {2, 0.001500f, 3116.0f, 0.120f, 0.450f, 0.0040f, 2.160f, 0.550f, 1.568f, 1.100f}, 0.300f, 0.420f, 0.100f},
 {"Rhodes Stage Piano Golden", "Motherland R&B - Pianos Keys", {2, 0.003000f, 4256.0f, 0.120f, 0.450f, 0.0040f, 1.880f, 0.550f, 1.288f, 1.100f}, 0.300f, 0.420f, 0.100f},
 {"Rhodes Stage Piano Midnight", "Motherland R&B - Pianos Keys", {2, 0.004500f, 2584.0f, 0.120f, 0.450f, 0.0040f, 2.300f, 0.550f, 1.750f, 1.100f}, 0.300f, 0.420f, 0.100f},
 {"Velvet Rhodes Pure", "Motherland R&B - Pianos Keys", {2, 0.000000f, 2900.0f, 0.100f, 0.380f, 0.0060f, 2.200f, 0.620f, 1.600f, 0.850f}, 0.380f, 0.500f, 0.120f},
 {"Velvet Rhodes Velvet", "Motherland R&B - Pianos Keys", {2, 0.001500f, 2378.0f, 0.100f, 0.380f, 0.0060f, 2.376f, 0.620f, 1.792f, 0.850f}, 0.380f, 0.500f, 0.120f},
 {"Velvet Rhodes Golden", "Motherland R&B - Pianos Keys", {2, 0.003000f, 3248.0f, 0.100f, 0.380f, 0.0060f, 2.068f, 0.620f, 1.472f, 0.850f}, 0.380f, 0.500f, 0.120f},
 {"Velvet Rhodes Midnight", "Motherland R&B - Pianos Keys", {2, 0.004500f, 1972.0f, 0.100f, 0.380f, 0.0060f, 2.530f, 0.620f, 2.000f, 0.850f}, 0.380f, 0.500f, 0.120f},
 {"Wurlitzer Soul Keys Pure", "Motherland R&B - Pianos Keys", {2, 0.000000f, 3400.0f, 0.180f, 0.520f, 0.0030f, 1.500f, 0.480f, 1.000f, 1.300f}, 0.280f, 0.360f, 0.080f},
 {"Wurlitzer Soul Keys Velvet", "Motherland R&B - Pianos Keys", {2, 0.001500f, 2788.0f, 0.180f, 0.520f, 0.0030f, 1.620f, 0.480f, 1.120f, 1.300f}, 0.280f, 0.360f, 0.080f},
 {"Wurlitzer Soul Keys Golden", "Motherland R&B - Pianos Keys", {2, 0.003000f, 3808.0f, 0.180f, 0.520f, 0.0030f, 1.410f, 0.480f, 0.920f, 1.300f}, 0.280f, 0.360f, 0.080f},
 {"Wurlitzer Soul Keys Midnight", "Motherland R&B - Pianos Keys", {2, 0.004500f, 2312.0f, 0.180f, 0.520f, 0.0030f, 1.725f, 0.480f, 1.250f, 1.300f}, 0.280f, 0.360f, 0.080f},
 {"CP Electric Grand Pure", "Motherland R&B - Pianos Keys", {2, 0.000000f, 4600.0f, 0.100f, 0.500f, 0.0030f, 2.100f, 0.460f, 1.300f, 1.600f}, 0.320f, 0.200f, 0.070f},
 {"CP Electric Grand Velvet", "Motherland R&B - Pianos Keys", {2, 0.001500f, 3772.0f, 0.100f, 0.500f, 0.0030f, 2.268f, 0.460f, 1.456f, 1.600f}, 0.320f, 0.200f, 0.070f},
 {"CP Electric Grand Golden", "Motherland R&B - Pianos Keys", {2, 0.003000f, 5152.0f, 0.100f, 0.500f, 0.0030f, 1.974f, 0.460f, 1.196f, 1.600f}, 0.320f, 0.200f, 0.070f},
 {"CP Electric Grand Midnight", "Motherland R&B - Pianos Keys", {2, 0.004500f, 3128.0f, 0.100f, 0.500f, 0.0030f, 2.415f, 0.460f, 1.625f, 1.600f}, 0.320f, 0.200f, 0.070f},
 {"DX FM Piano Pure", "Motherland R&B - Pianos Keys", {2, 0.000000f, 7200.0f, 0.050f, 0.660f, 0.0020f, 1.700f, 0.400f, 1.100f, 2.600f}, 0.300f, 0.160f, 0.120f},
 {"DX FM Piano Velvet", "Motherland R&B - Pianos Keys", {2, 0.001500f, 5904.0f, 0.050f, 0.660f, 0.0020f, 1.836f, 0.400f, 1.232f, 2.600f}, 0.300f, 0.160f, 0.120f},
 {"DX FM Piano Golden", "Motherland R&B - Pianos Keys", {2, 0.003000f, 8064.0f, 0.050f, 0.660f, 0.0020f, 1.598f, 0.400f, 1.012f, 2.600f}, 0.300f, 0.160f, 0.120f},
 {"DX FM Piano Midnight", "Motherland R&B - Pianos Keys", {2, 0.004500f, 4896.0f, 0.050f, 0.660f, 0.0020f, 1.955f, 0.400f, 1.375f, 2.600f}, 0.300f, 0.160f, 0.120f},
 {"MKS Electric Piano Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 4400.0f, 0.090f, 0.440f, 0.0040f, 2.300f, 0.580f, 1.500f, 0.300f}, 0.400f, 0.340f, 0.080f},
 {"MKS Electric Piano Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 3608.0f, 0.090f, 0.440f, 0.0040f, 2.484f, 0.580f, 1.680f, 0.300f}, 0.400f, 0.340f, 0.080f},
 {"MKS Electric Piano Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 4928.0f, 0.090f, 0.440f, 0.0040f, 2.162f, 0.580f, 1.380f, 0.300f}, 0.400f, 0.340f, 0.080f},
 {"MKS Electric Piano Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 2992.0f, 0.090f, 0.440f, 0.0040f, 2.645f, 0.580f, 1.875f, 0.300f}, 0.400f, 0.340f, 0.080f},
 {"Neo Soul Keys Studio Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 3800.0f, 0.110f, 0.430f, 0.0050f, 2.300f, 0.560f, 1.600f, 0.260f}, 0.380f, 0.400f, 0.100f},
 {"Neo Soul Keys Studio Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 3116.0f, 0.110f, 0.430f, 0.0050f, 2.484f, 0.560f, 1.792f, 0.260f}, 0.380f, 0.400f, 0.100f},
 {"Neo Soul Keys Studio Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 4256.0f, 0.110f, 0.430f, 0.0050f, 2.162f, 0.560f, 1.472f, 0.260f}, 0.380f, 0.400f, 0.100f},
 {"Neo Soul Keys Studio Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 2584.0f, 0.110f, 0.430f, 0.0050f, 2.645f, 0.560f, 2.000f, 0.260f}, 0.380f, 0.400f, 0.100f},
 {"Clavinet Funk Keys Pure", "Motherland R&B - Pianos Keys", {4, 0.000000f, 5200.0f, 0.420f, 0.720f, 0.0020f, 0.550f, 0.220f, 0.350f, 0.350f}, 0.160f, 0.200f, 0.080f},
 {"Clavinet Funk Keys Velvet", "Motherland R&B - Pianos Keys", {4, 0.001500f, 4264.0f, 0.420f, 0.720f, 0.0020f, 0.594f, 0.220f, 0.392f, 0.350f}, 0.160f, 0.200f, 0.080f},
 {"Clavinet Funk Keys Golden", "Motherland R&B - Pianos Keys", {4, 0.003000f, 5824.0f, 0.420f, 0.720f, 0.0020f, 0.517f, 0.220f, 0.322f, 0.350f}, 0.160f, 0.200f, 0.080f},
 {"Clavinet Funk Keys Midnight", "Motherland R&B - Pianos Keys", {4, 0.004500f, 3536.0f, 0.420f, 0.720f, 0.0020f, 0.632f, 0.220f, 0.438f, 0.350f}, 0.160f, 0.200f, 0.080f},
 {"Harpsichord Pure", "Motherland R&B - Pianos Keys", {6, 0.000000f, 7000.0f, 0.080f, 0.550f, 0.0010f, 1.300f, 0.300f, 0.700f, 0.970f}, 0.300f, 0.080f, 0.060f},
 {"Harpsichord Velvet", "Motherland R&B - Pianos Keys", {6, 0.001500f, 5740.0f, 0.080f, 0.550f, 0.0010f, 1.404f, 0.300f, 0.784f, 0.970f}, 0.300f, 0.080f, 0.060f},
 {"Harpsichord Golden", "Motherland R&B - Pianos Keys", {6, 0.003000f, 7840.0f, 0.080f, 0.550f, 0.0010f, 1.222f, 0.300f, 0.644f, 0.970f}, 0.300f, 0.080f, 0.060f},
 {"Harpsichord Midnight", "Motherland R&B - Pianos Keys", {6, 0.004500f, 4760.0f, 0.080f, 0.550f, 0.0010f, 1.495f, 0.300f, 0.875f, 0.970f}, 0.300f, 0.080f, 0.060f},
 {"Toy Piano Pure", "Motherland R&B - Pianos Keys", {6, 0.000000f, 6500.0f, 0.060f, 0.500f, 0.0010f, 0.900f, 0.180f, 0.600f, 0.990f}, 0.360f, 0.100f, 0.140f},
 {"Toy Piano Velvet", "Motherland R&B - Pianos Keys", {6, 0.001500f, 5330.0f, 0.060f, 0.500f, 0.0010f, 0.972f, 0.180f, 0.672f, 0.990f}, 0.360f, 0.100f, 0.140f},
 {"Toy Piano Golden", "Motherland R&B - Pianos Keys", {6, 0.003000f, 7280.0f, 0.060f, 0.500f, 0.0010f, 0.846f, 0.180f, 0.552f, 0.990f}, 0.360f, 0.100f, 0.140f},
 {"Toy Piano Midnight", "Motherland R&B - Pianos Keys", {6, 0.004500f, 4420.0f, 0.060f, 0.500f, 0.0010f, 1.035f, 0.180f, 0.750f, 0.990f}, 0.360f, 0.100f, 0.140f},
 {"Music Box Piano Pure", "Motherland R&B - Pianos Keys", {2, 0.000000f, 8400.0f, 0.040f, 0.580f, 0.0010f, 1.600f, 0.100f, 1.400f, 3.400f}, 0.460f, 0.120f, 0.240f},
 {"Music Box Piano Velvet", "Motherland R&B - Pianos Keys", {2, 0.001500f, 6888.0f, 0.040f, 0.580f, 0.0010f, 1.728f, 0.100f, 1.568f, 3.400f}, 0.460f, 0.120f, 0.240f},
 {"Music Box Piano Golden", "Motherland R&B - Pianos Keys", {2, 0.003000f, 9408.0f, 0.040f, 0.580f, 0.0010f, 1.504f, 0.100f, 1.288f, 3.400f}, 0.460f, 0.120f, 0.240f},
 {"Music Box Piano Midnight", "Motherland R&B - Pianos Keys", {2, 0.004500f, 5712.0f, 0.040f, 0.580f, 0.0010f, 1.840f, 0.100f, 1.750f, 3.400f}, 0.460f, 0.120f, 0.240f},
 {"Layered Piano Texture Pure", "Motherland R&B - Pianos Keys", {3, 0.000000f, 4200.0f, 0.100f, 0.400f, 0.0100f, 2.600f, 0.600f, 2.200f, 0.340f}, 0.520f, 0.440f, 0.160f},
 {"Layered Piano Texture Velvet", "Motherland R&B - Pianos Keys", {3, 0.001500f, 3444.0f, 0.100f, 0.400f, 0.0100f, 2.808f, 0.600f, 2.464f, 0.340f}, 0.520f, 0.440f, 0.160f},
 {"Layered Piano Texture Golden", "Motherland R&B - Pianos Keys", {3, 0.003000f, 4704.0f, 0.100f, 0.400f, 0.0100f, 2.444f, 0.600f, 2.024f, 0.340f}, 0.520f, 0.440f, 0.160f},
 {"Layered Piano Texture Midnight", "Motherland R&B - Pianos Keys", {3, 0.004500f, 2856.0f, 0.100f, 0.400f, 0.0100f, 2.990f, 0.600f, 2.750f, 0.340f}, 0.520f, 0.440f, 0.160f},
};
inline constexpr int numPianoPresets=(int)(sizeof(pianoPresets)/sizeof(pianoPresets[0]));
inline const LayeredPiano layeredPianos[] = {
 {"Concert Grand Layered Realism", {2,0.0f,8320.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,5200.0f,0.08f,0.50f,0.0030f,2.80f,0.42f,1.80f,0.22f}, {6,0.004f,6500.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.34f,0.08f,0.04f},
 {"Studio Grand Layered Realism", {2,0.0f,7680.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,4800.0f,0.10f,0.48f,0.0040f,2.50f,0.45f,1.60f,0.22f}, {6,0.004f,6000.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.30f,0.10f,0.05f},
 {"Warm Neo Soul Grand Layered Realism", {2,0.0f,5760.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,3600.0f,0.12f,0.42f,0.0050f,2.40f,0.52f,1.70f,0.22f}, {6,0.004f,4500.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.36f,0.18f,0.08f},
 {"Dark Neo Soul Piano Layered Realism", {2,0.0f,3840.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,2400.0f,0.14f,0.38f,0.0060f,2.20f,0.55f,1.80f,0.22f}, {6,0.004f,3000.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.40f,0.22f,0.10f},
 {"Bright R&B Piano Layered Realism", {2,0.0f,10880.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,6800.0f,0.06f,0.62f,0.0020f,1.80f,0.38f,1.20f,0.22f}, {6,0.004f,8500.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.26f,0.10f,0.06f},
 {"Vintage Soul Piano Layered Realism", {2,0.0f,4800.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,3000.0f,0.16f,0.40f,0.0050f,2.00f,0.50f,1.50f,0.22f}, {6,0.004f,3750.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.34f,0.24f,0.08f},
 {"Soft Felt Grand Layered Realism", {2,0.0f,3040.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,1900.0f,0.10f,0.30f,0.0080f,2.60f,0.48f,2.00f,0.22f}, {6,0.004f,2375.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.42f,0.14f,0.05f},
 {"Gospel Worship Grand Layered Realism", {2,0.0f,8000.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,5000.0f,0.09f,0.52f,0.0030f,2.70f,0.50f,1.90f,0.22f}, {6,0.004f,6250.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.44f,0.16f,0.06f},
 {"Cinematic Grand Layered Realism", {2,0.0f,8960.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,5600.0f,0.07f,0.46f,0.0040f,3.00f,0.40f,2.40f,0.22f}, {6,0.004f,7000.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.58f,0.10f,0.08f},
 {"Intimate Upright Layered Realism", {2,0.0f,5440.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,3400.0f,0.14f,0.44f,0.0040f,1.70f,0.42f,1.10f,0.22f}, {6,0.004f,4250.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.28f,0.12f,0.04f},
 {"Honky Tonk Piano Layered Realism", {2,0.0f,6720.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,4200.0f,0.20f,0.50f,0.0030f,1.40f,0.36f,0.90f,0.22f}, {6,0.004f,5250.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.22f,0.30f,0.05f},
 {"Prepared Piano Layered Realism", {2,0.0f,9600.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,6000.0f,0.25f,0.60f,0.0020f,1.20f,0.25f,0.80f,0.22f}, {6,0.004f,7500.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.36f,0.10f,0.18f},
 {"Rhodes Stage Piano Layered Realism", {2,0.0f,6080.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,3800.0f,0.12f,0.45f,0.0040f,2.00f,0.55f,1.40f,0.22f}, {6,0.004f,4750.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.30f,0.42f,0.10f},
 {"Velvet Rhodes Layered Realism", {2,0.0f,4640.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,2900.0f,0.10f,0.38f,0.0060f,2.20f,0.62f,1.60f,0.22f}, {6,0.004f,3625.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.38f,0.50f,0.12f},
 {"Wurlitzer Soul Keys Layered Realism", {2,0.0f,5440.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,3400.0f,0.18f,0.52f,0.0030f,1.50f,0.48f,1.00f,0.22f}, {6,0.004f,4250.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.28f,0.36f,0.08f},
 {"CP Electric Grand Layered Realism", {2,0.0f,7360.0f,0.05f,0.7f,0.001f,0.35f,0.05f,0.25f,2.8f}, {3,0.002f,4600.0f,0.10f,0.50f,0.0030f,2.10f,0.46f,1.30f,0.22f}, {6,0.004f,5750.0f,0.08f,0.3f,0.01f,2.8f,0.35f,2.2f,0.985f}, 0.35f,1.0f,0.45f,0.32f,0.20f,0.07f},
};
inline constexpr int numLayeredPianos=(int)(sizeof(layeredPianos)/sizeof(layeredPianos[0]));

inline Item generatePiano(int64_t index){
    int64_t n=((index%pianoConceptCount)+pianoConceptCount)%pianoConceptCount;
    auto take=[&](int m){int v=(int)(n%m);n/=m;return v;};
    const int articulation=take(14), harmony=take(16), fx=take(10), voicing=take(12);
    const int character=take(24), era=take(12), touch=take(12), room=take(16), type=take(24);
    Item it; const Preset& base=pianoPresets[type*4+(touch%4)]; it.patch=base.patch;
    uint32_t h=mix32((uint32_t)index*2654435761u^(uint32_t)(type*97+room*13+touch));
    auto rnd=[&](float a,float b){h=mix32(h+0x9e3779b9u);return a+(float)(h>>8)/16777216.0f*(b-a);};
    it.patch.cutoff=limf(it.patch.cutoff*rnd(0.8f,1.25f)*(0.85f+touch*0.03f),500.0f,12000.0f);
    it.patch.d=limf(it.patch.d*rnd(0.85f,1.2f),0.4f,3.2f);
    it.patch.r=limf(it.patch.r*(0.8f+room*0.035f),0.2f,4.0f);
    it.patch.a=limf(it.patch.a*(0.7f+articulation*0.05f),0.001f,0.05f);
    it.reverb=limf(0.15f+room*0.03f+fx*0.02f,0.0f,0.7f);
    it.chorus=limf(0.05f+character*0.012f,0.0f,0.55f);
    it.delay=limf(harmony*0.008f+voicing*0.004f,0.0f,0.35f);
    it.name=std::string(pianoCharacters[character])+" "+pianoTypes[type]+" - "+pianoRooms[room]+", "+pianoTouches[touch]+", "+pianoEras[era];
    return it;
}
} // namespace motherland
