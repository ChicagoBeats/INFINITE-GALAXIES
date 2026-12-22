#pragma once
// FP bank — deterministic generated presets (compatible replacement header).
// Library.h expects: fpx::numCats(), catName(c), PER, idOf(cat,i), gen(id), nameOf(id).
// First 8 categories are the classic engine families; the rest are genre families.
#include <cstdint>
#include <string>
namespace fpx {
inline constexpr int PER = 128;                 // presets per category
inline int numCats() { return 18; }
inline const char* catName (int c)
{
    static const char* n[] { "Supersaw", "Analog", "FM", "Wavetable", "String", "Vocal", "Acid", "Dance",
                             "R&B Soul", "Neo Soul", "Gospel", "Lo-Fi", "Trap Soul", "House", "Trance",
                             "Cinematic", "Ambient", "Fantasy" };
    return n[(c >= 0 && c < 18) ? c : 0];
}
inline int idOf (int cat, int i) { return cat * PER + i; }
struct Gen { float spread, fcut, res, fenv, atk, dec, sus, rel, fa, rv, chor; int eng; };
inline uint32_t mix32 (uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; return x ^ (x >> 16); }
inline Gen gen (int id)
{
    uint32_t h = mix32 ((uint32_t) id * 2654435761u + 12345u);
    auto r = [&] { h = mix32 (h + 0x9e3779b9u); return (float) (h >> 8) / 16777216.0f; };
    Gen g; g.spread = r(); g.fcut = 0.25f + r() * 0.75f; g.res = r() * 0.7f; g.fenv = r();
    g.atk = 0.002f + r() * r() * 1.2f; g.dec = 0.1f + r() * 1.4f; g.sus = 0.25f + r() * 0.75f;
    g.rel = 0.1f + r() * 1.2f; g.fa = r(); g.rv = r() * 0.55f; g.chor = r() * 0.55f;
    g.eng = (int) (r() * 9.999f); if (g.eng > 9) g.eng = 9;
    return g;
}
inline std::string nameOf (int id)
{
    static const char* a[] { "Velvet","Golden","Crystal","Midnight","Solar","Lunar","Neon","Royal","Cosmic","Dream",
                             "Velvet","Amber","Ivory","Scarlet","Emerald","Hazel","Motherland","Galaxy","Infinite","Chrome" };
    static const char* b[] { "Horizon","Keys","Pads","Lead","Bass","Strings","Choir","Bells","Arp","Pluck",
                             "Keys","Pads","Lead","Keys","Pads","Lead","Bass","Strings","Keys","Pads" };
    const int cat = id / PER, i = id % PER;
    return std::string (a[(id * 7 + cat) % 20]) + " " + b[(id * 13 + i) % 20] + " " + std::to_string (i + 1);
}
} // namespace fpx
