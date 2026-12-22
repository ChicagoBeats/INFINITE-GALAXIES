#pragma once
// Motherland Dark Bass — church/gospel sub, film/TV braaam/drone/LFE,
// game Reese/granular/sub-drop bass. Original coded recipes, no samples.
#include "MotherlandPresets.h"
#include <string>

namespace motherland {
inline constexpr int64_t darkBassConceptCount = 5573836800LL; // 5,573,836,800 dark bass concepts
inline const Preset darkBassPresets[] = {
 {"32 Foot Contra Bourdon Pure", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 220.0f, 0.080f, 0.200f, 0.2500f, 2.500f, 0.950f, 2.500f, 0.600f}, 0.500f, 0.100f, 0.000f},
 {"32 Foot Contra Bourdon Abyss", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 154.0f, 0.080f, 0.200f, 0.2500f, 2.500f, 0.950f, 3.125f, 0.600f}, 0.500f, 0.100f, 0.000f},
 {"32 Foot Contra Bourdon Cathedral", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 198.0f, 0.080f, 0.200f, 0.2500f, 2.500f, 0.950f, 3.500f, 0.600f}, 0.500f, 0.100f, 0.000f},
 {"32 Foot Contra Bourdon Midnight", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 176.0f, 0.080f, 0.200f, 0.2500f, 2.500f, 0.950f, 2.875f, 0.600f}, 0.500f, 0.100f, 0.000f},
 {"64 Foot Subbass Abyss Pure", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 160.0f, 0.060f, 0.150f, 0.4000f, 3.000f, 0.970f, 3.000f, 0.700f}, 0.550f, 0.050f, 0.000f},
 {"64 Foot Subbass Abyss Abyss", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 112.0f, 0.060f, 0.150f, 0.4000f, 3.000f, 0.970f, 3.750f, 0.700f}, 0.550f, 0.050f, 0.000f},
 {"64 Foot Subbass Abyss Cathedral", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 144.0f, 0.060f, 0.150f, 0.4000f, 3.000f, 0.970f, 4.000f, 0.700f}, 0.550f, 0.050f, 0.000f},
 {"64 Foot Subbass Abyss Midnight", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 128.0f, 0.060f, 0.150f, 0.4000f, 3.000f, 0.970f, 3.450f, 0.700f}, 0.550f, 0.050f, 0.000f},
 {"Cathedral Pedal Foundation Pure", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 260.0f, 0.100f, 0.250f, 0.1800f, 2.200f, 0.930f, 2.200f, 0.550f}, 0.480f, 0.120f, 0.000f},
 {"Cathedral Pedal Foundation Abyss", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 182.0f, 0.100f, 0.250f, 0.1800f, 2.200f, 0.930f, 2.750f, 0.550f}, 0.480f, 0.120f, 0.000f},
 {"Cathedral Pedal Foundation Cathedral", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 234.0f, 0.100f, 0.250f, 0.1800f, 2.200f, 0.930f, 3.080f, 0.550f}, 0.480f, 0.120f, 0.000f},
 {"Cathedral Pedal Foundation Midnight", "Motherland R&B - Dark Bass Church Gospel Sub", {3, 0.000000f, 208.0f, 0.100f, 0.250f, 0.1800f, 2.200f, 0.930f, 2.530f, 0.550f}, 0.480f, 0.120f, 0.000f},
 {"Gospel 5 String Low B Pure", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.002000f, 380.0f, 0.220f, 0.500f, 0.0040f, 0.500f, 0.850f, 0.250f, 0.200f}, 0.080f, 0.050f, 0.000f},
 {"Gospel 5 String Low B Abyss", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.002000f, 266.0f, 0.220f, 0.500f, 0.0040f, 0.500f, 0.850f, 0.312f, 0.200f}, 0.080f, 0.050f, 0.000f},
 {"Gospel 5 String Low B Cathedral", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.002000f, 342.0f, 0.220f, 0.500f, 0.0040f, 0.500f, 0.850f, 0.350f, 0.200f}, 0.080f, 0.050f, 0.000f},
 {"Gospel 5 String Low B Midnight", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.002000f, 304.0f, 0.220f, 0.500f, 0.0040f, 0.500f, 0.850f, 0.287f, 0.200f}, 0.080f, 0.050f, 0.000f},
 {"Gospel 6 String Low A Pure", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.002000f, 340.0f, 0.240f, 0.520f, 0.0040f, 0.550f, 0.860f, 0.280f, 0.200f}, 0.080f, 0.050f, 0.000f},
 {"Gospel 6 String Low A Abyss", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.002000f, 238.0f, 0.240f, 0.520f, 0.0040f, 0.550f, 0.860f, 0.350f, 0.200f}, 0.080f, 0.050f, 0.000f},
 {"Gospel 6 String Low A Cathedral", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.002000f, 306.0f, 0.240f, 0.520f, 0.0040f, 0.550f, 0.860f, 0.392f, 0.200f}, 0.080f, 0.050f, 0.000f},
 {"Gospel 6 String Low A Midnight", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.002000f, 272.0f, 0.240f, 0.520f, 0.0040f, 0.550f, 0.860f, 0.322f, 0.200f}, 0.080f, 0.050f, 0.000f},
 {"Active Bass Warm Anchor Pure", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.001000f, 520.0f, 0.200f, 0.480f, 0.0030f, 0.450f, 0.820f, 0.220f, 0.180f}, 0.060f, 0.080f, 0.000f},
 {"Active Bass Warm Anchor Abyss", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.001000f, 364.0f, 0.200f, 0.480f, 0.0030f, 0.450f, 0.820f, 0.275f, 0.180f}, 0.060f, 0.080f, 0.000f},
 {"Active Bass Warm Anchor Cathedral", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.001000f, 468.0f, 0.200f, 0.480f, 0.0030f, 0.450f, 0.820f, 0.308f, 0.180f}, 0.060f, 0.080f, 0.000f},
 {"Active Bass Warm Anchor Midnight", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.001000f, 416.0f, 0.200f, 0.480f, 0.0030f, 0.450f, 0.820f, 0.253f, 0.180f}, 0.060f, 0.080f, 0.000f},
 {"Moog Taurus Pedal Swell Pure", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.000000f, 300.0f, 0.350f, 0.400f, 0.3000f, 2.000f, 0.900f, 1.800f, 0.250f}, 0.250f, 0.050f, 0.050f},
 {"Moog Taurus Pedal Swell Abyss", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.000000f, 210.0f, 0.350f, 0.400f, 0.3000f, 2.000f, 0.900f, 2.250f, 0.250f}, 0.250f, 0.050f, 0.050f},
 {"Moog Taurus Pedal Swell Cathedral", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.000000f, 270.0f, 0.350f, 0.400f, 0.3000f, 2.000f, 0.900f, 2.520f, 0.250f}, 0.250f, 0.050f, 0.050f},
 {"Moog Taurus Pedal Swell Midnight", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.000000f, 240.0f, 0.350f, 0.400f, 0.3000f, 2.000f, 0.900f, 2.070f, 0.250f}, 0.250f, 0.050f, 0.050f},
 {"Sub Synth Worship Swell Pure", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.004000f, 280.0f, 0.300f, 0.380f, 0.5000f, 2.400f, 0.920f, 2.200f, 0.220f}, 0.350f, 0.080f, 0.050f},
 {"Sub Synth Worship Swell Abyss", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.004000f, 196.0f, 0.300f, 0.380f, 0.5000f, 2.400f, 0.920f, 2.750f, 0.220f}, 0.350f, 0.080f, 0.050f},
 {"Sub Synth Worship Swell Cathedral", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.004000f, 252.0f, 0.300f, 0.380f, 0.5000f, 2.400f, 0.920f, 3.080f, 0.220f}, 0.350f, 0.080f, 0.050f},
 {"Sub Synth Worship Swell Midnight", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.004000f, 224.0f, 0.300f, 0.380f, 0.5000f, 2.400f, 0.920f, 2.530f, 0.220f}, 0.350f, 0.080f, 0.050f},
 {"Octaver Room Shaker Pure", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.000000f, 240.0f, 0.280f, 0.450f, 0.0200f, 1.200f, 0.880f, 0.800f, 0.300f}, 0.150f, 0.050f, 0.000f},
 {"Octaver Room Shaker Abyss", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.000000f, 168.0f, 0.280f, 0.450f, 0.0200f, 1.200f, 0.880f, 1.000f, 0.300f}, 0.150f, 0.050f, 0.000f},
 {"Octaver Room Shaker Cathedral", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.000000f, 216.0f, 0.280f, 0.450f, 0.0200f, 1.200f, 0.880f, 1.120f, 0.300f}, 0.150f, 0.050f, 0.000f},
 {"Octaver Room Shaker Midnight", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.000000f, 192.0f, 0.280f, 0.450f, 0.0200f, 1.200f, 0.880f, 0.920f, 0.300f}, 0.150f, 0.050f, 0.000f},
 {"Sanctuary Sub Foundation Pure", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.003000f, 260.0f, 0.260f, 0.420f, 0.0800f, 1.800f, 0.900f, 1.500f, 0.240f}, 0.300f, 0.060f, 0.000f},
 {"Sanctuary Sub Foundation Abyss", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.003000f, 182.0f, 0.260f, 0.420f, 0.0800f, 1.800f, 0.900f, 1.875f, 0.240f}, 0.300f, 0.060f, 0.000f},
 {"Sanctuary Sub Foundation Cathedral", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.003000f, 234.0f, 0.260f, 0.420f, 0.0800f, 1.800f, 0.900f, 2.100f, 0.240f}, 0.300f, 0.060f, 0.000f},
 {"Sanctuary Sub Foundation Midnight", "Motherland R&B - Dark Bass Church Gospel Sub", {0, 0.003000f, 208.0f, 0.260f, 0.420f, 0.0800f, 1.800f, 0.900f, 1.725f, 0.240f}, 0.300f, 0.060f, 0.000f},
 {"Braaam Distorted Brass Pure", "Motherland R&B - Dark Bass Film TV Bass", {1, 0.018000f, 700.0f, 0.550f, 0.750f, 0.0800f, 1.800f, 0.700f, 1.600f, 0.500f}, 0.500f, 0.150f, 0.100f},
 {"Braaam Distorted Brass Abyss", "Motherland R&B - Dark Bass Film TV Bass", {1, 0.018000f, 490.0f, 0.550f, 0.750f, 0.0800f, 1.800f, 0.700f, 2.000f, 0.500f}, 0.500f, 0.150f, 0.100f},
 {"Braaam Distorted Brass Cathedral", "Motherland R&B - Dark Bass Film TV Bass", {1, 0.018000f, 630.0f, 0.550f, 0.750f, 0.0800f, 1.800f, 0.700f, 2.240f, 0.500f}, 0.500f, 0.150f, 0.100f},
 {"Braaam Distorted Brass Midnight", "Motherland R&B - Dark Bass Film TV Bass", {1, 0.018000f, 560.0f, 0.550f, 0.750f, 0.0800f, 1.800f, 0.700f, 1.840f, 0.500f}, 0.500f, 0.150f, 0.100f},
 {"Braaam Sub Drop Pure", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.006000f, 320.0f, 0.500f, 0.800f, 0.0500f, 2.200f, 0.600f, 2.000f, 0.450f}, 0.550f, 0.050f, 0.080f},
 {"Braaam Sub Drop Abyss", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.006000f, 224.0f, 0.500f, 0.800f, 0.0500f, 2.200f, 0.600f, 2.500f, 0.450f}, 0.550f, 0.050f, 0.080f},
 {"Braaam Sub Drop Cathedral", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.006000f, 288.0f, 0.500f, 0.800f, 0.0500f, 2.200f, 0.600f, 2.800f, 0.450f}, 0.550f, 0.050f, 0.080f},
 {"Braaam Sub Drop Midnight", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.006000f, 256.0f, 0.500f, 0.800f, 0.0500f, 2.200f, 0.600f, 2.300f, 0.450f}, 0.550f, 0.050f, 0.080f},
 {"Contrabass Trombone Wall Pure", "Motherland R&B - Dark Bass Film TV Bass", {3, 0.008000f, 520.0f, 0.400f, 0.650f, 0.1200f, 1.600f, 0.780f, 1.400f, 0.350f}, 0.480f, 0.120f, 0.050f},
 {"Contrabass Trombone Wall Abyss", "Motherland R&B - Dark Bass Film TV Bass", {3, 0.008000f, 364.0f, 0.400f, 0.650f, 0.1200f, 1.600f, 0.780f, 1.750f, 0.350f}, 0.480f, 0.120f, 0.050f},
 {"Contrabass Trombone Wall Cathedral", "Motherland R&B - Dark Bass Film TV Bass", {3, 0.008000f, 468.0f, 0.400f, 0.650f, 0.1200f, 1.600f, 0.780f, 1.960f, 0.350f}, 0.480f, 0.120f, 0.050f},
 {"Contrabass Trombone Wall Midnight", "Motherland R&B - Dark Bass Film TV Bass", {3, 0.008000f, 416.0f, 0.400f, 0.650f, 0.1200f, 1.600f, 0.780f, 1.610f, 0.350f}, 0.480f, 0.120f, 0.050f},
 {"CS80 Dark Sub Drone Pure", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.010000f, 300.0f, 0.450f, 0.500f, 1.2000f, 3.000f, 0.900f, 3.000f, 0.400f}, 0.500f, 0.250f, 0.150f},
 {"CS80 Dark Sub Drone Abyss", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.010000f, 210.0f, 0.450f, 0.500f, 1.2000f, 3.000f, 0.900f, 3.750f, 0.400f}, 0.500f, 0.250f, 0.150f},
 {"CS80 Dark Sub Drone Cathedral", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.010000f, 270.0f, 0.450f, 0.500f, 1.2000f, 3.000f, 0.900f, 4.000f, 0.400f}, 0.500f, 0.250f, 0.150f},
 {"CS80 Dark Sub Drone Midnight", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.010000f, 240.0f, 0.450f, 0.500f, 1.2000f, 3.000f, 0.900f, 3.450f, 0.400f}, 0.500f, 0.250f, 0.150f},
 {"Oberheim Rumble Drone Pure", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.012000f, 340.0f, 0.420f, 0.480f, 1.0000f, 2.800f, 0.880f, 2.800f, 0.380f}, 0.480f, 0.280f, 0.120f},
 {"Oberheim Rumble Drone Abyss", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.012000f, 238.0f, 0.420f, 0.480f, 1.0000f, 2.800f, 0.880f, 3.500f, 0.380f}, 0.480f, 0.280f, 0.120f},
 {"Oberheim Rumble Drone Cathedral", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.012000f, 306.0f, 0.420f, 0.480f, 1.0000f, 2.800f, 0.880f, 3.920f, 0.380f}, 0.480f, 0.280f, 0.120f},
 {"Oberheim Rumble Drone Midnight", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.012000f, 272.0f, 0.420f, 0.480f, 1.0000f, 2.800f, 0.880f, 3.220f, 0.380f}, 0.480f, 0.280f, 0.120f},
 {"Moog Saw Rumble Pure", "Motherland R&B - Dark Bass Film TV Bass", {4, 0.004000f, 280.0f, 0.650f, 0.600f, 0.6000f, 2.500f, 0.850f, 2.500f, 0.500f}, 0.400f, 0.100f, 0.100f},
 {"Moog Saw Rumble Abyss", "Motherland R&B - Dark Bass Film TV Bass", {4, 0.004000f, 196.0f, 0.650f, 0.600f, 0.6000f, 2.500f, 0.850f, 3.125f, 0.500f}, 0.400f, 0.100f, 0.100f},
 {"Moog Saw Rumble Cathedral", "Motherland R&B - Dark Bass Film TV Bass", {4, 0.004000f, 252.0f, 0.650f, 0.600f, 0.6000f, 2.500f, 0.850f, 3.500f, 0.500f}, 0.400f, 0.100f, 0.100f},
 {"Moog Saw Rumble Midnight", "Motherland R&B - Dark Bass Film TV Bass", {4, 0.004000f, 224.0f, 0.650f, 0.600f, 0.6000f, 2.500f, 0.850f, 2.875f, 0.500f}, 0.400f, 0.100f, 0.100f},
 {"LFE Thunder Impact Pure", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.000000f, 200.0f, 0.300f, 0.850f, 0.0010f, 1.500f, 0.200f, 1.800f, 0.600f}, 0.600f, 0.000f, 0.050f},
 {"LFE Thunder Impact Abyss", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.000000f, 140.0f, 0.300f, 0.850f, 0.0010f, 1.500f, 0.200f, 2.250f, 0.600f}, 0.600f, 0.000f, 0.050f},
 {"LFE Thunder Impact Cathedral", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.000000f, 180.0f, 0.300f, 0.850f, 0.0010f, 1.500f, 0.200f, 2.520f, 0.600f}, 0.600f, 0.000f, 0.050f},
 {"LFE Thunder Impact Midnight", "Motherland R&B - Dark Bass Film TV Bass", {0, 0.000000f, 160.0f, 0.300f, 0.850f, 0.0010f, 1.500f, 0.200f, 2.070f, 0.600f}, 0.600f, 0.000f, 0.050f},
 {"LFE Sine Drop 30Hz Pure", "Motherland R&B - Dark Bass Film TV Bass", {2, 0.000000f, 180.0f, 0.100f, 0.700f, 0.0020f, 2.000f, 0.300f, 2.000f, 1.200f}, 0.450f, 0.000f, 0.000f},
 {"LFE Sine Drop 30Hz Abyss", "Motherland R&B - Dark Bass Film TV Bass", {2, 0.000000f, 126.0f, 0.100f, 0.700f, 0.0020f, 2.000f, 0.300f, 2.500f, 1.200f}, 0.450f, 0.000f, 0.000f},
 {"LFE Sine Drop 30Hz Cathedral", "Motherland R&B - Dark Bass Film TV Bass", {2, 0.000000f, 162.0f, 0.100f, 0.700f, 0.0020f, 2.000f, 0.300f, 2.800f, 1.200f}, 0.450f, 0.000f, 0.000f},
 {"LFE Sine Drop 30Hz Midnight", "Motherland R&B - Dark Bass Film TV Bass", {2, 0.000000f, 144.0f, 0.100f, 0.700f, 0.0020f, 2.000f, 0.300f, 2.300f, 1.200f}, 0.450f, 0.000f, 0.000f},
 {"Bowed Metal Tension Pure", "Motherland R&B - Dark Bass Film TV Bass", {6, 0.006000f, 900.0f, 0.500f, 0.600f, 0.3000f, 2.400f, 0.650f, 2.400f, 0.900f}, 0.550f, 0.200f, 0.200f},
 {"Bowed Metal Tension Abyss", "Motherland R&B - Dark Bass Film TV Bass", {6, 0.006000f, 630.0f, 0.500f, 0.600f, 0.3000f, 2.400f, 0.650f, 3.000f, 0.900f}, 0.550f, 0.200f, 0.200f},
 {"Bowed Metal Tension Cathedral", "Motherland R&B - Dark Bass Film TV Bass", {6, 0.006000f, 810.0f, 0.500f, 0.600f, 0.3000f, 2.400f, 0.650f, 3.360f, 0.900f}, 0.550f, 0.200f, 0.200f},
 {"Bowed Metal Tension Midnight", "Motherland R&B - Dark Bass Film TV Bass", {6, 0.006000f, 720.0f, 0.500f, 0.600f, 0.3000f, 2.400f, 0.650f, 2.760f, 0.900f}, 0.550f, 0.200f, 0.200f},
 {"Thriller Pulse Sub Pure", "Motherland R&B - Dark Bass Film TV Bass", {4, 0.002000f, 360.0f, 0.600f, 0.700f, 0.0100f, 0.800f, 0.700f, 0.600f, 0.550f}, 0.300f, 0.050f, 0.250f},
 {"Thriller Pulse Sub Abyss", "Motherland R&B - Dark Bass Film TV Bass", {4, 0.002000f, 252.0f, 0.600f, 0.700f, 0.0100f, 0.800f, 0.700f, 0.750f, 0.550f}, 0.300f, 0.050f, 0.250f},
 {"Thriller Pulse Sub Cathedral", "Motherland R&B - Dark Bass Film TV Bass", {4, 0.002000f, 324.0f, 0.600f, 0.700f, 0.0100f, 0.800f, 0.700f, 0.840f, 0.550f}, 0.300f, 0.050f, 0.250f},
 {"Thriller Pulse Sub Midnight", "Motherland R&B - Dark Bass Film TV Bass", {4, 0.002000f, 288.0f, 0.600f, 0.700f, 0.0100f, 0.800f, 0.700f, 0.690f, 0.550f}, 0.300f, 0.050f, 0.250f},
 {"Reese Bass Growl Pure", "Motherland R&B - Dark Bass Game Dark Bass", {1, 0.020000f, 620.0f, 0.500f, 0.600f, 0.0100f, 1.200f, 0.800f, 0.700f, 0.450f}, 0.150f, 0.300f, 0.050f},
 {"Reese Bass Growl Abyss", "Motherland R&B - Dark Bass Game Dark Bass", {1, 0.020000f, 434.0f, 0.500f, 0.600f, 0.0100f, 1.200f, 0.800f, 0.875f, 0.450f}, 0.150f, 0.300f, 0.050f},
 {"Reese Bass Growl Cathedral", "Motherland R&B - Dark Bass Game Dark Bass", {1, 0.020000f, 558.0f, 0.500f, 0.600f, 0.0100f, 1.200f, 0.800f, 0.980f, 0.450f}, 0.150f, 0.300f, 0.050f},
 {"Reese Bass Growl Midnight", "Motherland R&B - Dark Bass Game Dark Bass", {1, 0.020000f, 496.0f, 0.500f, 0.600f, 0.0100f, 1.200f, 0.800f, 0.805f, 0.450f}, 0.150f, 0.300f, 0.050f},
 {"Reese Horror Phase Pure", "Motherland R&B - Dark Bass Game Dark Bass", {1, 0.024000f, 480.0f, 0.550f, 0.620f, 0.0500f, 1.800f, 0.820f, 1.200f, 0.500f}, 0.350f, 0.400f, 0.100f},
 {"Reese Horror Phase Abyss", "Motherland R&B - Dark Bass Game Dark Bass", {1, 0.024000f, 336.0f, 0.550f, 0.620f, 0.0500f, 1.800f, 0.820f, 1.500f, 0.500f}, 0.350f, 0.400f, 0.100f},
 {"Reese Horror Phase Cathedral", "Motherland R&B - Dark Bass Game Dark Bass", {1, 0.024000f, 432.0f, 0.550f, 0.620f, 0.0500f, 1.800f, 0.820f, 1.680f, 0.500f}, 0.350f, 0.400f, 0.100f},
 {"Reese Horror Phase Midnight", "Motherland R&B - Dark Bass Game Dark Bass", {1, 0.024000f, 384.0f, 0.550f, 0.620f, 0.0500f, 1.800f, 0.820f, 1.380f, 0.500f}, 0.350f, 0.400f, 0.100f},
 {"Granular Dark Drone Pure", "Motherland R&B - Dark Bass Game Dark Bass", {3, 0.014000f, 420.0f, 0.600f, 0.550f, 1.0000f, 3.000f, 0.880f, 3.000f, 0.700f}, 0.550f, 0.350f, 0.200f},
 {"Granular Dark Drone Abyss", "Motherland R&B - Dark Bass Game Dark Bass", {3, 0.014000f, 294.0f, 0.600f, 0.550f, 1.0000f, 3.000f, 0.880f, 3.750f, 0.700f}, 0.550f, 0.350f, 0.200f},
 {"Granular Dark Drone Cathedral", "Motherland R&B - Dark Bass Game Dark Bass", {3, 0.014000f, 378.0f, 0.600f, 0.550f, 1.0000f, 3.000f, 0.880f, 4.000f, 0.700f}, 0.550f, 0.350f, 0.200f},
 {"Granular Dark Drone Midnight", "Motherland R&B - Dark Bass Game Dark Bass", {3, 0.014000f, 336.0f, 0.600f, 0.550f, 1.0000f, 3.000f, 0.880f, 3.450f, 0.700f}, 0.550f, 0.350f, 0.200f},
 {"Boss Intro Sub Drop Pure", "Motherland R&B - Dark Bass Game Dark Bass", {2, 0.000000f, 220.0f, 0.150f, 0.800f, 0.0020f, 2.200f, 0.350f, 2.200f, 1.600f}, 0.500f, 0.000f, 0.050f},
 {"Boss Intro Sub Drop Abyss", "Motherland R&B - Dark Bass Game Dark Bass", {2, 0.000000f, 154.0f, 0.150f, 0.800f, 0.0020f, 2.200f, 0.350f, 2.750f, 1.600f}, 0.500f, 0.000f, 0.050f},
 {"Boss Intro Sub Drop Cathedral", "Motherland R&B - Dark Bass Game Dark Bass", {2, 0.000000f, 198.0f, 0.150f, 0.800f, 0.0020f, 2.200f, 0.350f, 3.080f, 1.600f}, 0.500f, 0.000f, 0.050f},
 {"Boss Intro Sub Drop Midnight", "Motherland R&B - Dark Bass Game Dark Bass", {2, 0.000000f, 176.0f, 0.150f, 0.800f, 0.0020f, 2.200f, 0.350f, 2.530f, 1.600f}, 0.500f, 0.000f, 0.050f},
 {"Jumpscare 808 Impact Pure", "Motherland R&B - Dark Bass Game Dark Bass", {2, 0.000000f, 260.0f, 0.200f, 0.850f, 0.0010f, 1.200f, 0.250f, 1.000f, 1.800f}, 0.350f, 0.000f, 0.000f},
 {"Jumpscare 808 Impact Abyss", "Motherland R&B - Dark Bass Game Dark Bass", {2, 0.000000f, 182.0f, 0.200f, 0.850f, 0.0010f, 1.200f, 0.250f, 1.250f, 1.800f}, 0.350f, 0.000f, 0.000f},
 {"Jumpscare 808 Impact Cathedral", "Motherland R&B - Dark Bass Game Dark Bass", {2, 0.000000f, 234.0f, 0.200f, 0.850f, 0.0010f, 1.200f, 0.250f, 1.400f, 1.800f}, 0.350f, 0.000f, 0.000f},
 {"Jumpscare 808 Impact Midnight", "Motherland R&B - Dark Bass Game Dark Bass", {2, 0.000000f, 208.0f, 0.200f, 0.850f, 0.0010f, 1.200f, 0.250f, 1.150f, 1.800f}, 0.350f, 0.000f, 0.000f},
 {"Riser Dread Sub Pure", "Motherland R&B - Dark Bass Game Dark Bass", {4, 0.008000f, 500.0f, 0.750f, 0.700f, 1.5000f, 2.500f, 0.600f, 1.000f, 0.800f}, 0.450f, 0.150f, 0.300f},
 {"Riser Dread Sub Abyss", "Motherland R&B - Dark Bass Game Dark Bass", {4, 0.008000f, 350.0f, 0.750f, 0.700f, 1.5000f, 2.500f, 0.600f, 1.250f, 0.800f}, 0.450f, 0.150f, 0.300f},
 {"Riser Dread Sub Cathedral", "Motherland R&B - Dark Bass Game Dark Bass", {4, 0.008000f, 450.0f, 0.750f, 0.700f, 1.5000f, 2.500f, 0.600f, 1.400f, 0.800f}, 0.450f, 0.150f, 0.300f},
 {"Riser Dread Sub Midnight", "Motherland R&B - Dark Bass Game Dark Bass", {4, 0.008000f, 400.0f, 0.750f, 0.700f, 1.5000f, 2.500f, 0.600f, 1.150f, 0.800f}, 0.450f, 0.150f, 0.300f},
 {"Bowed Double Bass Abyss Pure", "Motherland R&B - Dark Bass Game Dark Bass", {6, 0.004000f, 380.0f, 0.350f, 0.500f, 0.2000f, 2.200f, 0.800f, 2.000f, 0.850f}, 0.450f, 0.150f, 0.080f},
 {"Bowed Double Bass Abyss Abyss", "Motherland R&B - Dark Bass Game Dark Bass", {6, 0.004000f, 266.0f, 0.350f, 0.500f, 0.2000f, 2.200f, 0.800f, 2.500f, 0.850f}, 0.450f, 0.150f, 0.080f},
 {"Bowed Double Bass Abyss Cathedral", "Motherland R&B - Dark Bass Game Dark Bass", {6, 0.004000f, 342.0f, 0.350f, 0.500f, 0.2000f, 2.200f, 0.800f, 2.800f, 0.850f}, 0.450f, 0.150f, 0.080f},
 {"Bowed Double Bass Abyss Midnight", "Motherland R&B - Dark Bass Game Dark Bass", {6, 0.004000f, 304.0f, 0.350f, 0.500f, 0.2000f, 2.200f, 0.800f, 2.300f, 0.850f}, 0.450f, 0.150f, 0.080f},
 {"Bowed Cello Dark Bed Pure", "Motherland R&B - Dark Bass Game Dark Bass", {6, 0.005000f, 460.0f, 0.320f, 0.480f, 0.2500f, 2.400f, 0.820f, 2.200f, 0.880f}, 0.500f, 0.180f, 0.100f},
 {"Bowed Cello Dark Bed Abyss", "Motherland R&B - Dark Bass Game Dark Bass", {6, 0.005000f, 322.0f, 0.320f, 0.480f, 0.2500f, 2.400f, 0.820f, 2.750f, 0.880f}, 0.500f, 0.180f, 0.100f},
 {"Bowed Cello Dark Bed Cathedral", "Motherland R&B - Dark Bass Game Dark Bass", {6, 0.005000f, 414.0f, 0.320f, 0.480f, 0.2500f, 2.400f, 0.820f, 3.080f, 0.880f}, 0.500f, 0.180f, 0.100f},
 {"Bowed Cello Dark Bed Midnight", "Motherland R&B - Dark Bass Game Dark Bass", {6, 0.005000f, 368.0f, 0.320f, 0.480f, 0.2500f, 2.400f, 0.820f, 2.530f, 0.880f}, 0.500f, 0.180f, 0.100f},
 {"Industrial Machinery Bass Pure", "Motherland R&B - Dark Bass Game Dark Bass", {4, 0.010000f, 540.0f, 0.700f, 0.650f, 0.1000f, 1.600f, 0.750f, 1.400f, 0.900f}, 0.400f, 0.250f, 0.150f},
 {"Industrial Machinery Bass Abyss", "Motherland R&B - Dark Bass Game Dark Bass", {4, 0.010000f, 378.0f, 0.700f, 0.650f, 0.1000f, 1.600f, 0.750f, 1.750f, 0.900f}, 0.400f, 0.250f, 0.150f},
 {"Industrial Machinery Bass Cathedral", "Motherland R&B - Dark Bass Game Dark Bass", {4, 0.010000f, 486.0f, 0.700f, 0.650f, 0.1000f, 1.600f, 0.750f, 1.960f, 0.900f}, 0.400f, 0.250f, 0.150f},
 {"Industrial Machinery Bass Midnight", "Motherland R&B - Dark Bass Game Dark Bass", {4, 0.010000f, 432.0f, 0.700f, 0.650f, 0.1000f, 1.600f, 0.750f, 1.610f, 0.900f}, 0.400f, 0.250f, 0.150f},
 {"Survival Horror Sub Bed Pure", "Motherland R&B - Dark Bass Game Dark Bass", {0, 0.012000f, 260.0f, 0.500f, 0.500f, 1.4000f, 3.000f, 0.900f, 3.000f, 0.550f}, 0.600f, 0.300f, 0.200f},
 {"Survival Horror Sub Bed Abyss", "Motherland R&B - Dark Bass Game Dark Bass", {0, 0.012000f, 182.0f, 0.500f, 0.500f, 1.4000f, 3.000f, 0.900f, 3.750f, 0.550f}, 0.600f, 0.300f, 0.200f},
 {"Survival Horror Sub Bed Cathedral", "Motherland R&B - Dark Bass Game Dark Bass", {0, 0.012000f, 234.0f, 0.500f, 0.500f, 1.4000f, 3.000f, 0.900f, 4.000f, 0.550f}, 0.600f, 0.300f, 0.200f},
 {"Survival Horror Sub Bed Midnight", "Motherland R&B - Dark Bass Game Dark Bass", {0, 0.012000f, 208.0f, 0.500f, 0.500f, 1.4000f, 3.000f, 0.900f, 3.450f, 0.550f}, 0.600f, 0.300f, 0.200f},
};
inline constexpr int numDarkBassPresets=(int)(sizeof(darkBassPresets)/sizeof(darkBassPresets[0]));

inline Item generateDarkBass(int64_t index){
    int64_t n=((index%darkBassConceptCount)+darkBassConceptCount)%darkBassConceptCount;
    auto take=[&](int m){int v=(int)(n%m);n/=m;return v;};
    const int articulation=take(14), harmony=take(16), fx=take(10), voicing=take(12);
    const int character=take(36), world=take(48), variant=take(4), type=take(10), group=take(3);
    const Preset& base=darkBassPresets[(group*10+type)*4+variant];
    Item it; it.patch=base.patch;
    uint32_t h=mix32((uint32_t)index*2654435761u^(uint32_t)(group*131+type*17+world));
    auto rnd=[&](float a,float b){h=mix32(h+0x9e3779b9u);return a+(float)(h>>8)/16777216.0f*(b-a);};
    it.patch.cutoff=limf(it.patch.cutoff*rnd(0.65f,1.5f),90.0f,1400.0f); // sub-harmonic focus
    it.patch.detune=limf(it.patch.detune*rnd(0.7f,1.6f),0.0f,0.03f);
    it.patch.r=limf(it.patch.r*rnd(0.8f,1.3f),0.1f,4.0f);
    it.patch.a=limf(it.patch.a*(0.7f+articulation*0.05f),0.001f,2.0f);
    it.reverb=limf(base.reverb+fx*0.015f,0.0f,0.7f);
    it.chorus=limf(base.chorus+voicing*0.008f,0.0f,0.6f);
    it.delay=limf(base.delay+harmony*0.006f,0.0f,0.5f);
    it.name=std::string(characters[character])+" "+base.name+" - "+worlds[world];
    return it;
}
} // namespace motherland
