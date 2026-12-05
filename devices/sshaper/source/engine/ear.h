// Sshaper: how much the ear hears a change (build 2026-12-05a, agreed 12-05: "strength as audible change"). A timbre
// is reduced to its loudness per auditory band: the ear's filters are about one ERB wide (Glasberg and Moore 1990:
// ERB-number E(f) = 21.4 log10(4.37 f / 1000 + 1)), and within a band it hears a compressed level (Zwicker: specific
// loudness grows as the band's intensity to the power 0.23). The distance between two timbres is the sum over the
// bands of the difference in that compressed level. So the low harmonics, each alone in its band, count far more
// than many high sines that share a few bands. Judged at the test note (REF_HZ, A2), like the rules' other guards.
#pragma once
#include "model.h"

#include <array>
#include <cmath>
#include <vector>

namespace sh {

constexpr int EAR_BANDS = 42;           // ERB-numbers 0 .. 41 (20 Hz .. 20 kHz spans about 1 .. 39)
constexpr double EAR_EXP = 0.23;        // published: Zwicker's specific loudness exponent (Zwicker and Fastl)
constexpr double EAR_FLOOR = 1e-6;      // HAND-PICKED: -60 dB under the fundamental is an empty band (the rules' level span)

inline int earBand(double hz) {
    const int b = (int)std::floor(21.4 * std::log10(4.37 * hz / 1000 + 1));
    return b < 0 ? 0 : (b >= EAR_BANDS ? EAR_BANDS - 1 : b);
}

struct EarProfile {
    std::array<double, EAR_BANDS> p{};  // intensity per band (the fundamental at 0 dB = 1)
    void add(const Block& b, double sign = 1) {
        const double hz = REF_HZ * b.ratio * std::pow(2.0, b.cents / 1200);
        if (hz < 20 || hz > 20000) return;
        double& x = p[earBand(hz)];
        x = std::max(0.0, x + sign * std::pow(10.0, b.db / 10));
    }
    static EarProfile of(const Timbre& t) { EarProfile e; for (const Block& b : t.blocks) e.add(b); return e; }
    static double n(double x) { return std::pow(x + EAR_FLOOR, EAR_EXP); }
    double dist(const EarProfile& o) const {
        double d = 0;
        for (int i = 0; i < EAR_BANDS; i++) d += std::fabs(n(p[i]) - n(o.p[i]));
        return d;
    }
};

inline double earDistance(const Timbre& a, const Timbre& b) { return EarProfile::of(a).dist(EarProfile::of(b)); }

// a tone's own weight for the movement circle: how loud it is to the ear on its own (its band's compressed level)
inline double earWeight(const Block& b) { return EarProfile::n(std::pow(10.0, b.db / 10)) - EarProfile::n(0); }

// along an arc (0..1) -> how many of the deal's picks: the fewest whose summed audible change (cum[k], k = 0..m,
// cum[0] = 0, never falling) reaches `along` of `top` (at least one pick, at most all)
inline int kForAudible(double along, const std::vector<double>& cum, double top) {
    const int m = (int)cum.size() - 1;
    if (m <= 0) return 0;
    const double want = std::max(0.0, std::min(1.0, along)) * std::min(top, cum[m]);
    for (int k = 1; k <= m; k++) if (cum[k] >= want - 1e-12) return k;
    return m;
}

}  // namespace sh
