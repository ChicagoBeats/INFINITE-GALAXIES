#pragma once
// Every preset bank behind one interface: category -> count -> preset(index). No JUCE here, so it can be tested alone.
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <string>
#include <vector>
#include "Engines.h"
#include "Presets.h"
#include "trance/Banks.h"
#include "FpBank.h"
#include "TrinityPresets.h"
#include "TmRecipes.h"
#include "MotherlandAll.h"

namespace lib {
struct Item { std::string name; Patch patch; float reverb, chorus, delay; };
enum Kind { Original, Galaxy, Fp, Trance, Trinity, Tm, MlHand, MlGen };
struct Cat { std::string name; int kind, a, b; int64_t count; };

inline float lim (float v, float lo, float hi) { return std::max (lo, std::min (hi, v)); }
inline uint32_t mix (uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; return x ^ (x >> 16); }
inline int tmId (int recipe, int k)   // TRUE MAGIC generated preset numbering
{
    static const std::vector<std::vector<int>> ids = [] {
        std::vector<std::vector<int>> v (42); const int big[] { 0,2,4,5,8,26,30,31 };
        for (int i = 0; i < 21480; ++i) v[(size_t) (i < 640 ? i / 20 : i < 16480 ? big[(i - 640) / 1980] : 32 + (i - 16480) / 500)].push_back (i);
        return v; }();
    return k < 0 ? (int) ids[(size_t) recipe].size() : ids[(size_t) recipe][(size_t) k];
}
inline const std::vector<Cat>& cats()
{
    static const std::vector<Cat> all = [] {
        std::vector<Cat> v;
        for (int i = 0; i < (int) (sizeof (presets) / sizeof (presets[0])); ++i) {
            const std::string c = presets[i].category; bool seen = false;
            for (auto& x : v) if (x.name == c) { ++x.count; seen = true; break; }
            if (! seen) v.push_back ({ c, Original, 0, 0, 1 }); }
        v.push_back ({ "Galaxy", Galaxy, 0, 0, INT64_MAX });   // really 100 quintillion, addressed by text
        for (int c = 0; c < fpx::numCats(); ++c) v.push_back ({ std::string ("FP - ") + fpx::catName (c), Fp, c, 0, fpx::PER });
        for (int b = 0; b < tr::kNumBanks; ++b) for (int c = 0; c < tr::numCategories (b); ++c)
            v.push_back ({ std::string (tr::bankName (b)) + " - " + tr::categoryName (b, c), Trance, b, c, tr::count (b, c) });
        for (int d = 0; d < 20; ++d) v.push_back ({ std::string ("TM Trinity - ") + triDept[d], Trinity, d, 0, 25 });
        for (int r = 0; r < 42; ++r) v.push_back ({ std::string ("TM - ") + recipes[r].cat, Tm, r, 0, tmId (r, -1) });
        // Motherland R&B: hand presets by category, then the 13 generators (appended, so saved projects keep their category numbers)
        const size_t first = v.size();
        for (int i = 0; i < motherland::totalHandPresets; ++i) {
            const std::string c = motherland::handPreset (i).category; bool seen = false;
            for (size_t j = first; j < v.size(); ++j) if (v[j].name == c) { ++v[j].count; seen = true; break; }
            if (! seen) v.push_back ({ c, MlHand, 0, 0, 1 }); }
        for (int g = 0; g < motherland::numGenerators; ++g) v.push_back ({ motherland::generatorNames[g], MlGen, g, 0, motherland::generatorCounts[g] });
        return v; }();
    return all;
}
// Galaxy: n (decimal text, 1 .. 10^20) -> unique settings. 128+ bit maths done by hand so Win32 works.
inline bool galaxy (const std::string& text, Item& out)
{
    std::string s; for (char c : text) if (c >= '0' && c <= '9') s += c;
    s.erase (0, std::min (s.find_first_not_of ('0'), s.size()));
    if (s.empty() || s.size() > 21 || (s.size() == 21 && s != "1" + std::string (20, '0'))) return false;
    std::vector<uint32_t> big (8, 0);
    auto mulAdd = [&] (uint64_t m, uint64_t add) { uint64_t carry = add; for (auto& w : big) { const uint64_t t = (uint64_t) w * m + carry; w = (uint32_t) t; carry = t >> 32; } };
    for (char c : s) mulAdd (10, (uint64_t) (c - '0'));
    for (auto& w : big) { if (w-- != 0) break; }          // n - 1
    const auto n0 = big;                                  // times 2654435761000003, as the web version does
    mulAdd (2654435761u, 0); mulAdd (1000000u, 0);
    { uint64_t carry = 0; for (size_t i = 0; i < big.size(); ++i) { const uint64_t t = (uint64_t) n0[i] * 3u + big[i] + carry; big[i] = (uint32_t) t; carry = t >> 32; } }
    auto dig = [&] (uint32_t r) { uint64_t rem = 0; for (int i = (int) big.size() - 1; i >= 0; --i) { const uint64_t t = (rem << 32) | big[(size_t) i]; big[(size_t) i] = (uint32_t) (t / r); rem = t % r; } return (int) rem; };
    const int engines[] { 0,1,2,3,4,6,7 }; const int e = engines[dig (7)];
    auto u = [&] { return dig (64) / 63.0f; };
    Patch p; p.engine = e; p.detune = u() * 0.02f; p.cutoff = 300.0f * std::pow (40.0f, u()); p.res = u() * 0.85f; p.env = u();
    const float a = u(); p.a = 0.002f + a * a * 1.5f; p.d = 0.05f + u() * 2.5f; p.s = 0.2f + u() * 0.8f;
    const float r = u(); p.r = 0.05f + r * r * 3.0f; p.mod = u() * (e == 2 ? 4.0f : 1.0f);
    const float rv = u() * 0.6f, ch = u() * 0.6f, dl = u() * 0.5f;
    out = { "Galaxy #" + s, p, rv, ch, dl }; return true;
}
// Randomize button: same engine, fresh shape and effects. The seed makes it repeatable for project recall.
inline Item vary (Item it, uint32_t seed)
{
    if (seed == 0) return it;
    uint32_t h = seed; auto r = [&] { h = mix (h + 0x9e3779b9u); return (float) (h >> 8) / 16777216.0f; };
    auto m = [&] (float a, float b) { return a * std::pow (b / a, r()); };
    Patch& p = it.patch;
    if (p.engine != 5) {
        p.detune = lim (p.detune * m (0.3f, 3) + r() * 0.004f, 0, 0.025f); p.cutoff = lim (p.cutoff * m (0.35f, 2.8f), 200, 12000);
        p.res = lim (p.res + r() * 0.6f - 0.3f, 0, 0.88f); p.env = lim (p.env + r() * 0.8f - 0.4f, 0, 1);
        p.a = lim (p.a * m (0.3f, 3) + r() * 0.02f, 0.002f, 2); p.d = lim (p.d * m (0.4f, 2.5f), 0.05f, 3);
        p.s = lim (p.s + r() * 0.5f - 0.25f, 0.15f, 1); p.r = lim (p.r * m (0.4f, 2.5f), 0.05f, 4); }
    p.mod = lim (p.mod * m (0.5f, 2), 0, p.engine == 2 ? 4.0f : 1.0f);
    it.reverb = r() * 0.6f; it.chorus = r() * 0.6f; it.delay = r() * 0.4f; it.name += " (randomized)"; return it;
}
inline Item fromTrance (int b, int c, int i)
{
    tr::Ref ref; ref.bank = b; ref.cat = c; ref.idx = i; float v[tr::kNumParams]; tr::presetValues (ref, v);
    const int w = (int) v[tr::pWave]; const int waveEngine[] { 1,4,3,2 };
    Patch p { v[tr::pUnison] > 1 ? 1 : waveEngine[w & 3], v[tr::pDetune] * 0.02f, std::max (200.0f, v[tr::pF1Cut]), std::min (0.9f, v[tr::pF1Res]),
              std::max (0.0f, v[tr::pF1Env]), std::max (0.002f, v[tr::pAtk]), std::max (0.05f, v[tr::pDec]), std::max (0.05f, v[tr::pSus]), std::max (0.05f, v[tr::pRel]), 0.3f };
    return { tr::presetName (ref), p, v[tr::pReverb] * 0.6f, 0.25f, 0.0f };
}
inline Item get (int cat, int64_t idx)
{
    const Cat& c = cats()[(size_t) lim ((float) cat, 0, (float) cats().size() - 1)];
    idx = std::max<int64_t> (0, std::min (idx, c.count - 1)); const int i = (int) std::min<int64_t> (idx, 2000000000);
    if (c.kind == Original) { int64_t n = 0; for (auto& p : presets) if (c.name == p.category && n++ == idx) return { p.name, p.patch, p.reverb, p.chorus, p.delay }; }
    if (c.kind == Galaxy) { Item it; galaxy (std::to_string (idx + 1), it); return it; }
    if (c.kind == MlHand) { int64_t n = 0; for (int k = 0; k < motherland::totalHandPresets; ++k) { const auto& m = motherland::handPreset (k); if (c.name == m.category && n++ == idx) return { m.name, m.patch, m.reverb, m.chorus, m.delay }; } }
    if (c.kind == MlGen) { const auto m = motherland::generateByBank (c.a, idx); return { m.name, m.patch, m.reverb, m.chorus, m.delay }; }
    if (c.kind == Trance) return fromTrance (c.a, c.b, i);
    if (c.kind == Fp) {
        const auto id = fpx::idOf (c.a, i); const auto o = fpx::gen (id);
        const int classic[] { 1,0,2,3,6,7,4,1 }, famEng[] { 1,0,2,2,3,3,1,7,3,6 };
        const int e = c.a < 8 ? classic[c.a] : famEng[o.eng];
        Patch p { e, o.spread * 0.015f, 200.0f * std::pow (60.0f, o.fcut), o.res, o.fenv, std::max (0.002f, o.atk), std::max (0.05f, o.dec * 2), std::max (0.05f, o.sus), std::max (0.05f, o.rel * 3), e == 2 ? o.fa * 3 : o.fa };
        return { fpx::nameOf (id), p, o.rv, o.chor, 0.0f }; }
    if (c.kind == Trinity) {
        const int n = c.a * 25 + i; const float* d = triData[n]; const int engine[] { 2,1,4,3,0,3 }; const int e = engine[(int) d[0]];
        Patch p { e, 0.006f, lim (d[10], 300, 12000), lim ((d[11] - 0.5f) / 4, 0, 0.9f), lim (d[12], 0, 1), lim (d[17], 0.002f, 2), lim (d[18], 0.05f, 3), lim (d[19], 0.15f, 1), lim (d[20], 0.05f, 4), e == 2 || e == 4 ? 1.0f : 0.3f };
        return { triNames[n], p, lim (d[27], 0, 0.6f), lim (d[23], 0, 0.6f), lim (d[24], 0, 0.5f) }; }
    const int id = tmId (c.a, i), v = id < 640 ? id % 20 : id < 16480 ? 20 + (id - 640) % 1980 : (id - 16480) % 500; const auto& r = recipes[c.a];
    static const char* w[] { "Crimson","Chrome","Velvet","Solar","Lunar","Neon","Magic","Royal","Ember","Frost","Cosmic","Shadow","Golden","Electric","Crystal","Storm","Dream","Titan","Ruby","Phantom" };
    static const char* nn[] { "Sky","River","Crown","City","Flame","Wave","Star","Halo","Glass","Desert","Ocean","Engine","Mirage","Pulse","Horizon","Tiger","Comet","Temple","Garden","Signal" };
    std::string name = std::string (w[v % 20]) + " "; if (v >= 20) name += std::string (nn[(v / 20) % 20]) + " "; name += r.cat; if (v >= 400) name += " " + std::to_string (v / 400 + 1); if (id == 320) name = "Default Wide Lead";
    uint32_t h = mix ((uint32_t) id * 7919u + 17u); auto rnd = [&] (float a, float b) { h = mix (h + 0x9e3779b9u); return a + (float) (h >> 8) / 16777216.0f * (b - a); };
    const int waveEngine[] { 1,4,2,3,0,3 };
    Patch p; p.engine = waveEngine[r.wa % 6]; p.detune = rnd (0.002f, 0.012f); p.cutoff = lim (r.cut * rnd (0.7f, 1.5f), 200, 12000); p.res = rnd (0.05f, 0.45f);
    p.env = lim (r.env / 4 * rnd (0.7f, 1.2f), 0, 1); p.a = std::max (0.002f, r.a * rnd (0.7f, 1.4f)); p.d = std::max (0.05f, r.d * rnd (0.7f, 1.4f));
    p.s = std::max (0.05f, r.s); p.r = std::max (0.05f, r.r * rnd (0.7f, 1.4f)); p.mod = 0.3f;
    return { name, p, std::min (0.6f, r.rev), std::min (0.6f, r.chorus * 0.7f), rnd (0, 0.1f) };
}
}
