// Sshaper: the output safety limiter (BUILD.md 1, approved 2026-12-03: "true-peak, fast attack, transparent below
// threshold"; build 2026-12-07b after the audio audit, project files shaper/audit/AUDIT.md item 1).
//
// Until 07a the limiter cut its gain within one sample on the sample peak: on 8-note chords of rich sounds it worked
// 80-99 % of the time and its gain ride added products 31-34 dB under the sound, and the true peak still went over
// 0 dBFS. This one:
//   - measures the true peak: each sample and three points between it and the next, interpolated at 4x
//     (ITU-R BS.1770-4 annex 2: 4x oversampling for true-peak; a 48-tap windowed-sinc interpolator, 12 taps a phase);
//   - looks ahead: the audio is delayed by LIMIT_LATENCY samples, so the gain is already down when a peak arrives;
//   - glides the gain down S-shaped over the look-ahead (a running minimum, then two running means: the gain reaches
//     the needed value exactly as the peak passes, with no corner), and back up over the release (one pole).
// The audio thread never allocates: every buffer is a fixed array.
#pragma once
#include <algorithm>
#include <cmath>

namespace sh {

constexpr int LIMIT_BOX = 46;                      // HAND-PICKED: each running mean 46 samples, the two together
constexpr int LIMIT_WIN = 2 * LIMIT_BOX - 1;       //   91 samples (~1.9 ms at 48 kHz): a gain dive this long is clean
constexpr int TP_TAPS = 12;                        // the interpolator's taps per phase (published: see above)
constexpr int TP_DELAY = TP_TAPS / 2;              // its own delay: between x[n - 6] and x[n - 5]
constexpr int LIMIT_LATENCY = LIMIT_WIN - 1 + TP_DELAY;   // 96 samples, the same at every sample rate (RULEBOOK)
static_assert(LIMIT_LATENCY == 96, "tools/build_device.py reads the latency from the comment above: keep them equal");
constexpr int LIMIT_Q = LIMIT_WIN + 2;                    // the running minimum's queue (room for the window and one more)

class TruePeakLimiter {
public:
    void prepare(double sr, double ceiling, double releaseS) {
        ceil_ = (float)ceiling;
        rel_ = (float)(1 - std::exp(-1 / (releaseS * sr)));
        // the interpolator: phases 1..3 of 4 (phase 0 is the sample itself), windowed sinc (Kaiser beta 8 ~ Blackman)
        constexpr double kPi = 3.14159265358979323846;
        for (int p = 1; p < 4; p++) {
            double sum = 0;
            for (int t = 0; t < TP_TAPS; t++) {
                const double x = (t - (TP_TAPS / 2 - 1)) - p / 4.0;   // tap t holds x[n - 11 + t]; the point sits at n - 6 + p/4
                const double s = std::fabs(x) < 1e-12 ? 1 : std::sin(kPi * x) / (kPi * x);
                const double u = x / (TP_TAPS / 2.0 + 0.5);
                const double w = u * u >= 1 ? 0 : bessel0(8 * std::sqrt(1 - u * u)) / bessel0(8);
                h_[p - 1][t] = (float)(s * w); sum += s * w;
            }
            for (int t = 0; t < TP_TAPS; t++) h_[p - 1][t] = (float)(h_[p - 1][t] / sum);   // unity at DC
        }
        // (CPU, 25b) the same taps turned round: tap t's four points (the sample itself, then the three between), left and right
        for (int t = 0; t < TP_TAPS; t++) for (int c = 0; c < 2; c++) {
            tap_[t][4 * c] = t == TP_TAPS / 2 - 1 ? 1.f : 0.f;
            for (int p = 0; p < 3; p++) tap_[t][4 * c + 1 + p] = h_[p][t];
        }
        reset();
    }
    void reset() {
        for (F8& v : hist_) v = F8{};
        for (float& v : delay_) v = 0;
        for (float& v : delayR_) v = 0;
        for (int i = 0; i < LIMIT_Q; i++) { minQv_[i] = 1; minQi_[i] = 0; }
        for (float& v : box1_) v = 1;
        for (float& v : box2_) v = 1;
        sum1_ = sum2_ = LIMIT_BOX; held_ = 1; gain_ = 1;
        hp_ = dp_ = bp_ = 0; n_ = 0; qh_ = qt_ = qn_ = 0;
    }
    // one sample in, one sample out (LIMIT_LATENCY samples later)
    float process(float x) { float r; return process2(x, x, r); }
    // 11a (WIDTH): two sides, one gain, made from the louder side's true peak; the same left as process() while the
    // two sides are equal
    float process2(float x, float xr, float& yr) {
        // the true peak around x[n - TP_DELAY], both sides at once. (CPU, 25b: the history is kept twice, one copy after the
        // other, so that the last TP_TAPS samples always lie in a row)
        for (int k = 0; k < 4; k++) {
            hist_[hp_][k] = hist_[hp_ + TP_TAPS][k] = x;
            hist_[hp_][4 + k] = hist_[hp_ + TP_TAPS][4 + k] = xr;
        }
        if (++hp_ == TP_TAPS) hp_ = 0;
        const F8* h = hist_ + hp_;
        F8 s = tap_[0] * h[0];
        for (int t = 1; t < TP_TAPS; t++) s += tap_[t] * h[t];
        float pk = 0;
        for (int k = 0; k < 8; k++) pk = std::max(pk, std::fabs(s[k]));
        const float need = pk > ceil_ ? ceil_ / pk : 1.f;
        // the running minimum of the needed gain over the window (a monotonic queue: O(1) a sample)
        while (qn_ > 0) {
            const int l = qt_ ? qt_ - 1 : LIMIT_Q - 1;
            if (!(minQv_[l] >= need)) break;
            qt_ = l; qn_--;
        }
        minQv_[qt_] = need; minQi_[qt_] = n_; if (++qt_ == LIMIT_Q) qt_ = 0;
        qn_++;
        while (minQi_[qh_] + LIMIT_WIN <= n_) { if (++qh_ == LIMIT_Q) qh_ = 0; qn_--; }
        const float mn = minQv_[qh_];
        n_++;
        // the release: down at once to the minimum (the means below make it S-shaped), up by one pole
        held_ = mn < held_ ? mn : held_ + (mn - held_) * rel_;
        // two running means (box filters) of 46: a smooth S down over the window
        sum1_ += held_ - box1_[bp_]; box1_[bp_] = held_;
        const float m1 = (float)(sum1_ / LIMIT_BOX);
        sum2_ += m1 - box2_[bp_]; box2_[bp_] = m1;
        gain_ = (float)(sum2_ / LIMIT_BOX);
        if (++bp_ == LIMIT_BOX) bp_ = 0;
        // the audio, delayed to meet its gain
        const float y = delay_[dp_] * gain_;
        yr = delayR_[dp_] * gain_;
        delay_[dp_] = x; delayR_[dp_] = xr;
        if (++dp_ == LIMIT_LATENCY) dp_ = 0;
        return y;
    }
    float gain() const { return gain_; }

private:
    static double bessel0(double x) { double s = 1, t = 1; for (int k = 1; k < 30; k++) { t *= (x / (2 * k)) * (x / (2 * k)); s += t; } return s; }
    float h_[3][TP_TAPS] = {};
    typedef float F8 __attribute__((vector_size(32), aligned(16)));   // (left's four points, right's four; aligned as any new() gives)
    F8 tap_[TP_TAPS] = {}, hist_[2 * TP_TAPS] = {};
    float delay_[LIMIT_LATENCY] = {}, delayR_[LIMIT_LATENCY] = {};
    float minQv_[LIMIT_Q] = {}; long long minQi_[LIMIT_Q] = {};
    float box1_[LIMIT_BOX] = {}, box2_[LIMIT_BOX] = {};
    double sum1_ = LIMIT_BOX, sum2_ = LIMIT_BOX;
    float ceil_ = 0.89f, rel_ = 0.0003f, held_ = 1, gain_ = 1;
    int hp_ = 0, dp_ = 0, bp_ = 0, qh_ = 0, qt_ = 0, qn_ = 0;
    long long n_ = 0;
};

}  // namespace sh
