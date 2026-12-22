#pragma once
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <algorithm>
// engine: 0 analog, 1 supersaw, 2 FM, 3 wavetable, 4 acid, 5 drum, 6 physical, 7 formant
struct Patch { int engine; float detune, cutoff, res, env, a, d, s, r, mod; };

static inline float blep (double p, double d) { if (p < d) { const double x = p / d; return (float) (x + x - x * x - 1); } if (p > 1 - d) { const double x = (p - 1) / d; return (float) (x * x + x + x + 1); } return 0; }
struct Engine
{
    double inc[7] = {}; float bright = 1;
    Patch p {}; double sr = 44100, f = 220, t = 0, ph[7] = {}, rel = -1; int note = 60, pos = 0, len = 100;
    float z[4] = {}, ks[8192] = {}, relFrom = 0, amp = 0, last = 0;
    static float rnd() { return 2.0f * std::rand() / (float) RAND_MAX - 1.0f; }
    static float sn (double x) { return (float) std::sin (6.283185307 * x); }
    void start (const Patch& patch, int n, double rate)
    {
        p = patch; note = n; sr = rate; f = 440.0 * std::pow (2.0, (n - 69) / 12.0); t = 0; rel = -1; amp = last = 0; pos = 0;
        std::memset (z, 0, sizeof (z)); for (auto& x : ph) x = std::rand() / (double) RAND_MAX;
        len = std::min (8191, std::max (2, (int) (sr / f))); for (int i = 0; i < len; ++i) ks[i] = rnd();
    }
    void release() { if (rel < 0) { rel = t; relFrom = amp; } }
    bool done() const { return p.engine == 5 ? t > 0.8 : (rel >= 0 && t - rel > p.r) || (p.engine == 6 && t > 6); }
    float svf (float in, float* s, float hz, float res, bool band)
    {
        const float g = std::tan (3.14159265f * std::min (hz, (float) sr * 0.45f) / (float) sr), k = 2.0f - 1.9f * res;
        const float v1 = (s[0] + g * (in - s[1])) / (1.0f + g * (g + k)), v2 = s[1] + g * v1;
        s[0] = 2 * v1 - s[0]; s[1] = 2 * v2 - s[1]; return band ? v1 * k : v2;
    }
    float drum()
    {
        const float x = (float) t, n = rnd(), hp = n - last; last = n;
        switch (note % 12)
        {
            case 0: case 1: return sn (45 * t + p.mod * (1 - std::exp (-30 * t))) * std::exp (-x / p.d);
            case 2: case 4: return (0.6f * n + 0.4f * sn (185 * t)) * std::exp (-x / 0.09f);
            case 3: return n * std::exp (-std::fmod (x, 0.012f) / 0.006f) * std::exp (-x / 0.12f);
            case 6: case 8: return 0.5f * hp * std::exp (-x / 0.03f);
            case 10: return 0.5f * hp * std::exp (-x / 0.25f);
            default: return sn ((70 + 8 * (note % 12)) * t) * std::exp (-x / 0.18f);
        }
    }
    float next()
    {
        const double dt = 1.0 / sr; float x = 0;
        const float fe = std::exp (-(float) t / p.d);
        for (int i = 0; i < 7; ++i)
        {
            double mult = 1.0 + p.detune * (i - 3) / 3.0;
            if (p.engine == 2 && i == 1) mult = p.mod;
            inc[i] = f * mult * dt; ph[i] += inc[i]; ph[i] -= std::floor (ph[i]);
        }
        auto saw = [this] (int i) { return (float) (2 * ph[i] - 1) - blep (ph[i], inc[i]); };
        switch (p.engine)
        {
            case 0: x = 0.5f * (saw (3) + ((ph[5] < 0.5 ? 1.0f : -1.0f) + blep (ph[5], inc[5]) - blep (std::fmod (ph[5] + 0.5, 1.0), inc[5]))) * (1 - 0.3f * p.mod) + p.mod * 0.3f * sn (f * 0.5 * t); break;
            case 1: for (int i = 0; i < 7; ++i) x += saw (i) / 3.5f; break;
            case 2: x = sn (ph[3] + (0.1 + p.env * 0.6 * fe) * sn (ph[1])); break;
            case 3: for (int k = 1; k <= 8; ++k) x += sn (k * ph[3]) * (0.5f + 0.5f * std::cos (k * p.mod + (float) t * 1.5f)) / k; break;
            case 4: x = p.mod > 0.5f ? (ph[3] < 0.5 ? 0.8f : -0.8f) : saw (3); break;
            case 5: x = drum(); break;
            case 6: { const int j = (pos + 1) % len; x = ks[pos]; ks[pos] = p.mod * 0.5f * (ks[pos] + ks[j]); pos = j; break; }
            default: x = saw (3); break;
        }
        const float hz = p.cutoff * std::pow (2.0f, p.env * 4 * fe) * bright * (p.a > 0.2f ? 1 + 0.35f * sn (0.2 * t) : 1.0f);
        if (p.engine == 7)
        {
            const float m = 0.5f + 0.5f * sn (0.4 * t);
            x = 1.5f * (svf (x, z, 300 + 500 * m, p.res, true) + svf (x, z + 2, 2200 - 1100 * m, p.res, true));
        }
        else if (p.engine != 5) x = svf (x, z, hz, p.res, false);
        if (rel >= 0) amp = relFrom * std::max (0.0f, 1 - (float) (t - rel) / p.r);
        else if (t < p.a) amp = (float) t / p.a;
        else amp = p.s + (1 - p.s) * std::exp (-(float) (t - p.a) / p.d);
        t += dt;
        return 0.22f * std::tanh (x) * (p.engine == 5 ? 1.0f : amp);
    }
};
