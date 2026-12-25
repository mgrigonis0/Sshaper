// Sshaper: the audio engine. Plays chords (8 voices) of the sound the brain's plans describe, sine by sine and band
// by band, each tone with its own wobble. The audio thread runs Engine::process: it never allocates, locks or frees.
//
// Threads (RULEBOOK "C++ engines and threads"):
//   main -> audio: notes (a ring of events), plans (the two lines, the previews, the EQ curve: handed over by pointer
//   in a command ring; the old pointer comes back through the trash ring and is freed on the main thread: collect()),
//   and continuous values as atomics (cursors, preview strength, tempo, the dials).
//   audio -> main: each voice's positions on the three lines (atomics), for the line display.
// 08a (agreed 12-08, mockups v13-v21): a third line, AMP (each tone's slow loudness drift), played like the movement
// line; SPEED scales every wobble's rate; each line its own Seq order; three layer envelopes (harmonic, inharmonic,
// noise: each multiplies its layer, before the AMP envelope).
//
// What a voice hears, every control block (32 samples):
//   a circle is held          -> the preview at the pull's strength, both lines at their cursors (everyone hears
//                                what is being shaped)
//   else, per line (timbre, movement; each has its own mode, build 04d):
//        Drag                 -> the line at its cursor (glided)
//        Road (2+ markers)    -> the line along the markers, from the note's start, each leg in its tempo-synced time
//        Sequence (1+ steps)  -> this note's step: a point, or a short road travelled during the note; one new note
//                                steps both lines (agreed 12-04)
// Then, per tone: the layer's note following (inharmonic and noise, toward the anchor), the harmonic stretch, the
// TONE levels (11a: the three layers'; the tilt is gone), the note's DRIFT (11a: each tone's own few cents, fixed for the
// note), the wobble (each tone's own, mixed with the note's shared motion by SYNC: 11a, one live value for every point),
// the EQ curve, the filter (its cutoff moved by the filter envelope) and the high-pass (11a; both measured from the note
// as far as EQ FOLLOW says), the dominance cap and the missing fundamental (the fundamental steps back by what harmonics
// 2..4 already imply, 05a); per sample the volume envelope (AMP) and (11a) WIDTH: each tone its own fixed place between
// left and right.
// Oscillators are keyed by block id, so a block that carries on (a glide, a commit, a new plan) keeps its phase;
// a block that leaves fades out, one that arrives fades in (levels and cents are smoothed: 5 ms).
#pragma once
#include "brain.h"
#include "limiter.h"
#include "plan.h"
#include "ring.h"
#include "seq.h"
#include "fpmode.h"
#include "vmath.h"

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace sh {

constexpr int VOICES = 8;          // HAND-PICKED: chords of up to 8 notes
constexpr int MAXS = MAX_SINES + 128;   // a voice's sine slots: what it plays at most (plan.h keepLoudest: the quietest beyond are not played),
                                   // and (25a) room for the tones that ring on in MEMORY
constexpr int MAXN = MAX_BANDS;    // noise bands a voice plays at most
constexpr double VOW_AMT_MAX = 2;   // agreed (user 12-15 10:25: "vowel bipolar and -200% to 200%"): VOWEL STRENGTH
constexpr double RATE_LO = 1.0 / 16, RATE_HI = 16;   // (user 12-15 20:29: "x16 both ways"; was 0.25 .. 4) 15d (mockup v5, user 12-15: "a global speed knob for scaling the road/seq intervals")
constexpr int RANDOM_TRIES = 10, RANDOM_N_MAX = 64;   // 15d: RANDOM COMMIT's retries for a stroke that changes nothing; the most of xN
constexpr double FM_AMT_MAX = 2;   // agreed (user 12-15 10:35: "to 200% as a test"): FM STRENGTH's top
constexpr int BLOCK = 64;          // control block, samples (13d, user 12-14 13:13: from 32, for CPU; moving voices every other: 128)
constexpr double SMOOTH_S = 0.005;  // levels and cents glide over ~5 ms (RULEBOOK: fades >= 3 ms)
// 12a: what counts as a jump between two worked-out blocks (0.7 ms apart), so the step is not carried on: HAND-PICKED.
// A road's quickest leg (1/32 at 200 bpm, 75 ms) moves its place 0.009 a block; a POS dial dragged or automated moves it
// far less. The filter envelope's quickest glide (3 ms over its 4 octaves) is about 1 octave a block; 0 ms jumps.
constexpr double CTL_JUMP_POS = 0.02, CTL_JUMP_OCT = 0.25;
constexpr double VOICE_LEVEL = 0.18;   // HAND-PICKED: the fundamental of one note at full velocity, -15 dBFS
constexpr double LIMIT = 0.89, LIMIT_REL_S = 0.08;   // BUILD.md 1 (approved): -1 dBTP ceiling, 80 ms release; the attack is
                                                     // the look-ahead's S over ~2 ms (limiter.h, build 07b)
// GAIN (user 12-08, mockup v20; the dial is not built yet): the player's level before the limiter, dB; off .. +6
constexpr double GAIN_MAX_DB = 18;   // (09e, user 12-09: "gain needs more headroom"; was +6; the -1 dBTP limiter still guards the output)
constexpr double DUCK_S = 0.05;    // agreed (12-04): the fundamental's level glides over 50 ms
// the missing fundamental (agreed 12-05 after the hearing demo, which used these numbers; they replace 04b's ducking):
// harmonics 2..4 at r dB against the fundamental imply it; it steps back (r - MF_FROM) * MF_PER dB, at most MF_MAX
constexpr double MF_FROM = -16, MF_PER = 0.9, MF_MAX = 12;
constexpr double STEP_CHORD_S = 0.015;   // HAND-PICKED: notes within 15 ms are one chord: one sequence step
// 22a (user 12-21, mockup glide_v1): GLIDE, legato only ("always isnt needed"): a note (or chord) played while another
// is still held slides from it in GLIDE's time (constant time, even in semitones); a chord note to note: both chords
// lined up low to high, each new note takes over the matching old voice (no new attack) and slides from its pitch;
// extra new notes slide from the nearest old note; extra old notes stop. A chord = notes within STEP_CHORD_S (as Seq)
constexpr double GLIDE_MAX_S = 2;
// 25a (user 12-25: "for glide, yes, we do that"; replaces the note-to-note takeover): polyphonic portamento: every key is its own
// voice; played while another key is still held, it slides in from the note before (a chord's notes: each from the nearest
// note of the chord before), and the held notes keep sounding
// 25a, the layer levels' bottom is silence (HARMONIC / INHARMONIC / NOISE)
constexpr double LEVEL_OFF = -70;
// 25a, MEMORY (user 12-24 .. 12-25: "just rings on"): after the lanes that make the sound (TIMBRE, REVOICE, VOWEL, FM), per note:
// a tone gets louder at once but quieter only over MEMORY's time (the time to fall by 60 dB); a tone REVOICE moves leaves
// a copy at its old pitch that rings on. AMP, VIBRATO, the levels, the EQ and the filter act after it, on the ringing
// tones too. 0: off; over MEM_HOLD: nothing fades until the note ends
constexpr double MEM_MIN = 0.05, MEM_HOLD = 20;
constexpr int RING_MAX = 96;              // HAND-PICKED: tones a voice rings on at once (the quietest beyond go)
constexpr double RING_REST_S = 0.02;      // HAND-PICKED: a tone at rest this long leaves a copy when REVOICE moves it (one a move)
constexpr float RING_CENTS = 3, SAME_CENTS = 8;   // HAND-PICKED: what counts as moved; two tones this near are one
constexpr double QUIET_DB = 100;          // HAND-PICKED (04f, user: "make sure those are actually too quiet to hear"):
constexpr float QUIET_GAIN = 1e-5f;       //   a tone 100 dB under its voice's loudest is not played sample by sample
constexpr double ENV_MIN_S = 0.003;
constexpr double AMP_TAIL_S = 0.03;       // HAND-PICKED (04f): an AMP end level above silence fades out over 30 ms      // RULEBOOK: every fade at least 3 ms
constexpr double SWELL_LO = 0.15;        // HAND-PICKED: a swell takes a wobble down to 15 % of its depth ("stronger
                                         // over-time dips", user 12-04), then back up to all of it
// the EQ (agreed 12-04): a curve over pitch measured from the played note
constexpr double EQ_LO = -4, EQ_HI = 12;  // octaves from the note the curve table covers
constexpr int EQ_N = 513;                 // table points (1/32 octave)
constexpr double EQ_SHELF_K = 4;          // HAND-PICKED: shelves turn over about one octave (the mockup's curve)
constexpr double EQ_BUMP_W = 0.6;         // HAND-PICKED: a bump is +-0.6 octave wide (1/e), as drawn in the mockup
constexpr double EQ_Q0 = 0.5 / EQ_BUMP_W; // a bump's Q (05a, alt-drag): its width is 0.5 / Q octaves; the default as before
constexpr int EQ_P = 13;                  // the curve's numbers (Controller::setEq)
constexpr double FILTER_SLOPE = 12;       // HAND-PICKED: the filter takes 12 dB per octave above its cutoff (or 24 / 48: the
                                          // slope switch, 05a; 22a, user 12-21: 12 / 24 / 48 everywhere)
// 22a (user 12-21: "12/24 and 48"): every slope (the filter, the high-pass, the layer cuts, the lanes' RANGE) is 12, 24
// or 48 dB per octave: 1, 2 or 4 two-pole stages
inline double slopeOf(double s) { return s > 36 ? 48 : (s > 18 ? 24 : 12); }
inline int slopeStages(double s) { return s > 36 ? 4 : (s > 18 ? 2 : 1); }
constexpr double FILTER_RES_DB = 12;     // HAND-PICKED: full resonance = about a +12 dB peak (08a: filterDb's q)
constexpr double FILTER_OFF = 10;         // a cutoff 10 octaves above the note (or more) = the filter is open
constexpr double FILTER_DEFAULT = 7.09;   // agreed (12-05): 15 kHz at A2 (log2(15000 / 110)), following the note
constexpr double GLUE_TURN = 0.14;        // the shared motion's turn, s: the middle (geometric) of the agreed 0.05-0.4 s
constexpr double SWELL_DB_MAX = 24;      // HAND-PICKED (06c): the old AMP DRIFT knob's top, dB (08a: unused; the AMP line)
constexpr double SPEED_LO = TURN_LO, SPEED_HI = TURN_HI;   // agreed (12-08, mockup v15): SPEED, the wobble's turn in s, over
                                                           // the agreed turn range; GLUE_TURN (0.14 s) = as committed
constexpr int GLUE_SWELL = 1;             // HAND-PICKED: the shared motion swells over SWELLS[1] = 1 bar
// 11a (user 12-11): the high-pass, at HP_OFF octaves under the note or lower it is off (the EQ's left edge); no resonance
constexpr double HP_OFF = -2;
// 11a (user 12-11: "per note drift, yes"): DRIFT, each tone's own random detune for a note, at most this many cents
constexpr double DRIFT_MAX = 50;   // agreed (user 12-13 10:10: "drift up to 50ct"; was 10)
constexpr double PITCH_MAX = 48;   // agreed (user 12-13: "+- 48 of course"): PITCH, semitones either way
// 11a (user 12-11: "Width, yes"): WIDTH spreads a tone by its pitch: none up to PAN_LO octaves over the note (the
// fundamental and the 2nd harmonic stay in the middle), its whole place from PAN_HI octaves (the 16th harmonic) up
constexpr double PAN_LO = 1, PAN_HI = 4;   // HAND-PICKED
// 12h (user 12-12 15:23 "add shimmer with 2 voices"; 12-13 10:10 "both shimmer and drift up to 50ct", 10:11 "noise
// too"; the plan's items agreed): SHIMMER, Wavetable's way: the note played as 2 whole copies that replace it, one panned
// SHIM_PAN left, one right; each copy's pitch (every tone of it alike) wanders on its own smooth random path up to the
// knob's cents, at SHIM_RATE_LO .. SHIM_RATE_HI (each copy its own, new each note); the noise bands are copied too (each
// copy its own noise, the same bands). At 0: no copies, the sound as before. The two copies' level: coherent (no detune)
// they sum to the sound as before; as the knob opens they rise to equal power (up to SHIM_EQ_CT).
constexpr double SHIMMER_MAX = 50;                          // agreed (user 12-13 10:10)
constexpr double SHIM_PAN = 0.6;                            // agreed (the plan, item 5: 60 % left and right)
constexpr double SHIM_RATE_LO = 0.5, SHIM_RATE_HI = 1.5;    // agreed (item 4), Hz; a second cosine 1.4-1.9x for the randomness
constexpr double SHIM_EQ_CT = 10;                           // the level's rise (item 6) is complete from this depth on
// harmonic stretch (agreed 12-04): one dial, +-2 semitones at the 8th harmonic: ratio n -> n^(1 + st / 36)

// the layer cuts (08c, agreed 12-08): off at the ends of their range; each a Butterworth curve's level at a tone's pitch
// (12 dB/oct: 2 poles, 24: 4), so a cut is exact per tone and costs nothing per sample
constexpr double CUT_LO_OFF = 20, CUT_HI_OFF = 20000;
inline double cutPow(double r, float s) {   // r^(4 x stages): a Butterworth of 2, 4 or 8 poles (12 / 24 / 48 dB per octave)
    const double r4 = r * r * r * r;
    return s > 36 ? r4 * r4 * r4 * r4 : (s > 18 ? r4 * r4 : r4);
}
inline float cutGain(double hz, float lo, float loS, float hi, float hiS) {
    double p = 1;   // 1 / |H|^2
    if (lo > CUT_LO_OFF) p *= 1 + cutPow(lo / hz, loS);
    if (hi < CUT_HI_OFF) p *= 1 + cutPow(hz / hi, hiS);
    return p == 1 ? 1.f : (float)(1 / std::sqrt(p));
}

// 25a (user 12-25: "cuts leak in FFT"): FM's side tones are made from a carrier after its level is set, so a cut worked out at
// the carrier's pitch let them through. The FM carriers are summed apart, uncut, and go through HARMONIC's HI and LO cut as a real
// filter (the same Butterworth curves as cutGain: two-pole stages, Simper's form, which stays steady while the cut
// moves). A cut switched on or off, or its slope changed, crosses over CUT_FADE blocks (no click)
constexpr int CUT_FADE = 8;
struct CutFilter {
    struct Chain { int lo = 0, hi = 0; double z[2][8][2] = {}; };   // lo, hi: two-pole stages (0: off); the state: side, stage
    Chain a, b;
    int fade = 0;                                                  // blocks left of the way from a to b
    double fLo = CUT_LO_OFF, fHi = CUT_HI_OFF;
    static double stageK(int n, int i) { return 2 * std::cos(3.14159265358979 * (2 * i + 1) / (4.0 * n)); }   // 1 / Q of stage i of n
    static void run(Chain& c, double gl, double gh, int side, const float* in, float* out, int m) {
        double x[BLOCK];
        for (int j = 0; j < m; j++) x[j] = in[j];
        for (int s = 0; s < c.lo + c.hi; s++) {
            const bool hp = s < c.lo;
            const double g = hp ? gl : gh, k = hp ? stageK(c.lo, s) : stageK(c.hi, s - c.lo), a1 = 1 / (1 + g * (g + k)), a2 = g * a1, a3 = g * a2;
            double z1 = c.z[side][s][0], z2 = c.z[side][s][1];
            for (int j = 0; j < m; j++) {
                const double v3 = x[j] - z2, v1 = a1 * z1 + a2 * v3, v2 = z2 + a2 * z1 + a3 * v3;
                z1 = 2 * v1 - z1; z2 = 2 * v2 - z2;
                x[j] = hp ? x[j] - k * v1 - v2 : v2;
            }
            c.z[side][s][0] = z1; c.z[side][s][1] = z2;
        }
        for (int j = 0; j < m; j++) out[j] = (float)x[j];
    }
    // once a control block: where the cuts are
    void set(float lo, float loS, float hi, float hiS) {
        const int nl = lo > CUT_LO_OFF ? slopeStages(loS) : 0, nh = hi < CUT_HI_OFF ? slopeStages(hiS) : 0;
        if (nl) fLo = lo;
        if (nh) fHi = hi;
        if (fade > 0 && --fade == 0) a = b;
        if (fade == 0 && (nl != a.lo || nh != a.hi)) { b = Chain(); b.lo = nl; b.hi = nh; fade = CUT_FADE; }
    }
    bool on() const { return a.lo || a.hi || fade > 0; }
    void process(float* L, float* R, int m, int at, double sr) {   // at: the place inside the control block
        const double gl = std::tan(3.14159265358979 * std::min(fLo, 0.45 * sr) / sr), gh = std::tan(3.14159265358979 * std::min(fHi, 0.45 * sr) / sr);
        float* io[2] = {L, R};
        for (int side = 0; side < 2; side++) {
            float y[BLOCK], w[BLOCK];
            run(a, gl, gh, side, io[side], y, m);
            if (fade > 0) {
                run(b, gl, gh, side, io[side], w, m);
                for (int j = 0; j < m; j++) { const float u = ((float)(CUT_FADE - fade) + (float)(at + j) / BLOCK) / CUT_FADE; y[j] += (w[j] - y[j]) * u; }
            }
            for (int j = 0; j < m; j++) io[side][j] = y[j];
        }
    }
};

enum Mode { DRAG = 0, ROADM = 1, SEQ = 2 };
enum Order { UP = 0, DOWN = 1, RANDOM = 2 };

struct LanePlay {   // how notes travel one line (the line display's markers and steps)
    int mode = DRAG;
    int order = UP;    // its Seq order (08a, agreed 12-08: each line its own)
    float road[32]; float roadBeats[32]; int nroad = 0;            // markers (positions) and each leg's time
    struct Step { float a, b, beats; } steps[64]; int nsteps = 0;  // b < 0: a point
};
struct PlayData { LanePlay lane[NLANES]; };   // timbre, movement, AMP (12h: and REVOICE, VOWEL, SIEVE); immutable once sent

struct EqTable { float db[EQ_N]; };   // the EQ curve (without the filter), dB at EQ_LO + i / 32 octaves from the note

struct Cmd { int type; void* ptr; };
enum CmdType { SET_LINE = 1, SET_PREVIEW = 2, SET_PLAY = 3, SET_MLINE = 4, SET_MPREVIEW = 5, SET_EQ = 6, SET_ALINE = 7,
               SET_APREVIEW = 8, SET_SHAPE = 9, SET_SPREVIEW = 10, NCMD = 11 };   // (12h: the SHAPE lines, a held SHAPE pull)
constexpr uintptr_t EMPTY = 1;   // a mailbox with nothing new (no real pointer is odd)
// a sound pull's preview: its plan, and (10a) the movement lines played on its two ends (the base, the target)
struct PreviewData { Plan plan; MoveLineData m, a; };
using MovePreviewData = MoveLineData;   // 10a: a movement pull's preview: the way base -> target (n = 2), on every TIMBRE point
// a line's movement for one note: the plans on the TIMBRE point where the sound's way starts (a) and ends (b)
// where a tone's movement is looked up: the timbre's own row (its stand-ins) first, else the line's base
struct MoveSrc {
    const MovePlan* over = nullptr; const MovePlan* base = nullptr;
    bool operator==(const MoveSrc& o) const { return over == o.over && base == o.base; }
    bool any() const { return over || base; }
};
struct MovePair { MoveSrc a, b; };
struct Ev { uint8_t on, note, vel; };

inline float curveAt(uint32_t seed, double u) {   // a tone's fixed smooth random curve, -1..1, a turn per unit
    const double k = std::floor(u), f = u - k;
    auto rnd = [&](int64_t i) { return (float)(hash01(seed, (uint32_t)(i * 2654435761u)) * 2 - 1); };
    const float a = rnd((int64_t)k), b = rnd((int64_t)k + 1);
    const float s = (float)(f * f * (3 - 2 * f));
    return a + (b - a) * s;
}
inline float ss(float x) { return x * x * (3 - 2 * x); }

// an envelope segment's shape (Operator-style, user 12-04, build 04f): c bends it, -1 .. 1 (0: even; above 0 the
// change comes early, below 0 late), and the ends stay S-shaped (RULEBOOK: no corner in a level). The EQ display
// draws the same (eq.h envShape; the display test checks).
inline float envShape(float u, float c) {
    u = u < 0 ? 0 : (u > 1 ? 1 : u);
    const float g = c >= 0 ? 1 - std::pow(1 - u, 1 + 3 * c) : std::pow(u, 1 - 3 * c);
    return ss(g);
}
struct EnvP {   // an envelope's settings: times in samples, levels, the three segments' bends
    float a = 1, d = 1, r = 1, init = 0, peak = 1, sus = 1, end = 0, ca = 0, cd = 0, cr = 0;
    float tail = 0;   // samples: after the release, from the end level down to 0 (the AMP: a note must end; 0: stay)
};
// an envelope (Operator-style, build 04f): from the initial level to the peak (attack), to the sustain (decay), held,
// then to the end level (release); every node a time and a level
struct Env {
    int stage = 4;          // 0 attack, 1 decay, 2 hold, 3 release, 5 tail (to silence), 4 idle
    float u = 0, from = 0, val = 0;
    bool fresh = true;      // a new note starts from the initial level; a retrigger from where it is (no click)
    void on() { stage = 0; u = 0; from = fresh ? -1e30f : val; fresh = false; }
    void off() { stage = 3; u = 0; from = val; }
    // n samples on
    float step(float n, const EnvP& p, float kHold) {
        switch (stage) {
        case 0: {
            if (from < -1e29f) from = p.init;
            if (p.a <= 0) { stage = 1; u = 0; val = p.peak; break; }   // (09d: a 0 ms attack is instant)
            u += n / p.a;
            if (u >= 1) { stage = 1; u = 0; val = p.peak; } else val = from + (p.peak - from) * envShape(u, p.ca);
            break;
        }
        case 1: u += n / p.d; if (u >= 1) { stage = 2; val = p.sus; } else val = p.peak + (p.sus - p.peak) * envShape(u, p.cd); break;
        case 2: val += (p.sus - val) * kHold; break;   // the sustain may move (a dial): it glides
        case 3:
            u += n / p.r;
            if (u >= 1) { val = p.end; if (p.tail > 0 && p.end > 0) { stage = 5; u = 0; from = val; } else stage = 4; }
            else val = from + (p.end - from) * envShape(u, p.cr);
            break;
        case 5: u += n / p.tail; if (u >= 1) { stage = 4; val = 0; } else val = from * (1 - ss(u)); break;
        default: val = p.tail > 0 ? 0 : p.end;
        }
        return val;
    }
};

struct Lane {   // where a voice is on one line (copied at note-on: a later PlayData change does not move a sounding note)
    int src = DRAG;
    float path[32], beats[32]; int npath = 0;
    float stepA = 0, stepB = -1, stepBeats = 1;
};

// CPU (25b): what a voice knows of its plan's tones, as arrays, so a block's maths runs over all of them at once (vmath.h)
// and nothing is looked up again while nothing changes. Four parts, each worked out again only when what it is made from
// does: which entry sits in which oscillator (the plan, the oscillators' places); each tone's movement entries (the
// movement rows); its own level and pitch (the place on the way, the tone settings); its movement's depths and rates (the places).
// A tone's movement has up to two curves (q): a glide between two paired tones carries both
struct Lay {
    static constexpr int N = MAXS + MAXN;
    bool ok = false, moveOk = false, ownOk = false, rateOk = false;
    const Plan* p = nullptr; unsigned planVer = 0;
    MoveSrc ma, mb, aa, ab;
    float ownT = -1, rateT = -1, rateM = -1, rateA = -1; unsigned ownTone = 0; double ownHz = 0;
    int n = 0, nw = 0;               // tones that have an oscillator; entries that wait for one (too quiet yet, or none free)
    int wait[N];                     // (the entry's place in the plan)
    const Entry* e[N];
    int s[N], l[N], harm[N];         // its oscillator, its layer, its harmonic number (HARM; else 0)
    uint8_t kind[N];                 // 1: the fundamental, 2: harmonics 2 .. 4, 0: the rest
    alignas(32) float gain[N], db[N], rv[N], wid[N];   // its own level (the fade's gain, dB), REVOICE's cents, a band's width
    // its entry's numbers (plan.h): at A, and from there to B; the fade: linear, or an equal-power one (ep: 1 out, 2 in)
    alignas(32) float g0[N], g1[N], c0[N], c1[N], d0[N], d1[N], w0[N], w1[N], u0[N], ul[N], lr[N];
    int ep[N]; bool anyEp = false;
    double oct[N];                   // its own pitch, octaves over its layer's base
    // the movement: curve q of tone x. At TIMBRE point a and b (the corners), at each end of the movement line's way
    struct Curve {
        const MEntry* a[N]; const MEntry* b[N]; const MEntry* x[N];   // (x: whose seed and swell it runs on)
        uint8_t w[N], both[N];       // its share: 0 all, 1 the way's start (1 - t), 2 its end (t); both sides move: the turn glides too
        alignas(32) float c[N], d[N], co[N], so[N], c0[N], dc[N], d0[N], dd[N];   // depths (times the share), the swell's own offset, the curves' points
        double inv[N];               // (double: a rounded rate would let the place drift)
        double at[N];                // the curves' unit those points belong to
        int si[N];                   // which of the four shared swells (4: its own rate)
        int nfree = 0; int fr[N];    // those with their own rate
    };
    Curve wob[2], dri[2];            // VIBRATO's, AMP's (AMP uses d; c is its second drift's depth)
    bool two = false, dtwo = false, wOn = false, dOn = false;
    int n2[2] = {0, 0}; int d2[2][N];   // tones with a second AMP drift
    void movedTo(bool band, int from, int to) { for (int x = n - 1; x >= 0; x--) if (s[x] == from && (l[x] == NOISE) == band) { s[x] = to; return; } }   // (an oscillator's place changed)
    int nt = 0, tdep[4 * N];         // the curves that change along the TIMBRE way (tone x 4, + 2: AMP's, + the curve)
};

// CPU (12a): cos of a share of a turn from a table (4096 steps, linear between: within 3e-7 of std::cos), for the curves
// that are not one of the four shared swells (a sweep's own AMP rates, the second drift). Built once at load.
struct CosTable {
    static constexpr int N = 4096;
    float v[N + 1];
    CosTable() { for (int i = 0; i <= N; i++) v[i] = (float)std::cos(2 * kPi * i / N); }
    float operator()(double u) const {
        const double f = (u - std::floor(u)) * N;
        const int i = std::min(N - 1, (int)f);
        const float x = (float)(f - i);
        return v[i] + (v[i + 1] - v[i]) * x;
    }
};
inline const CosTable kCosT;

// 10b (user 12-10: SYNC on AMP keeps each pull's speed and only lines up the timing): a note's one place on every AMP
// drift's curve (a share of 0 .. 1 of a cycle, its cos and sin), the same for all its tones
struct NotePhase { float o = 0, c = 1, s = 0; };

struct Voice {
    // the note
    bool held = false, sounding = false;
    int note = 0;
    float vel = 0;
    float velG = 1, velGPrev = 1, velFm = 1;   // (25a) VELOCITY: LEVEL's gain (glided), FM's share
    uint64_t age = 0, start = 0;   // start: the sample the note began on
    double lt[NLANES] = {0, 0, 0, 0, 0, 0};   // (15d) each lane's time since the note began, samples times RATE (21a: x its own RATE)
    Env amp, filt;                 // the volume envelope (per sample) and the filter's (per control block)
    Env lenv[3];                   // the layer envelopes (08a; per control block): harmonic, inharmonic, noise
    float lg[3] = {1, 1, 1};       // their gains this block
    Lane lane[NLANES];
    float pos[NLANES] = {0, 0, 0, 0, 0, 0}, own[NLANES] = {0, 0, 0, 0, 0, 0};   // (24b) own: before the PAD's push
    // 12h: the SHAPE lines where this note is: VOWEL and SIEVE glided; REVOICE as its two points and the way between
    // (each end snapped to the scale on its own, then glided, as the lab)
    ShapeTable shp[NSHAPE], rvB;
    float rvT = 0;
    // 25b: REVOICE's two points on the two TIMBRE points this note is between, the stand-ins worked out (shape.h standIns):
    // [0, 1] at the one before, [2, 3] at the one after; which harmonics each has; made again when the points change (rvFresh)
    float rvOn[4][SH_N] = {};
    bool rvHas[2][SH_N] = {};
    int rvA = -1;
    bool rvFresh = true;
    // with a SCALE: each harmonic's way to the nearest note, for the key, scale, note and stretch in homeSig
    float home[SH_N] = {}, homeSig[4] = {-1, -1, -1, -1};
    float shpPos[NSHAPE] = {-1, -1, -1};
    unsigned shpVer = 0;
    bool shpAny[NSHAPE] = {false, false, false};
    bool shpDirty = true;          // (the SHAPE tables changed since the targets were last worked out)
    // sines (structure of arrays)
    int ns = 0;
    uint8_t slay[MAXS];            // each sine's layer (HARM / INH: its layer envelope)
    float shg[MAXS];               // (25a) its layer's level without the cuts (an FM carrier's: CutFilter cuts it with its side tones)
    bool sfm[MAXS];                // (25a) it was played as an FM carrier
    uint32_t skey[MAXS]; float sre[MAXS], sim[MAXS], sc[MAXS], ss[MAXS], samp[MAXS], sampT[MAXS], scents[MAXS], sratio[MAXS], scur[MAXS];
    double sph[MAXS];              // each tone's place on its wobble curves (turns)
    float scut[MAXS];              // its layer's LO / HI cuts at its pitch (08c; a gain, 1 = uncut)
    float sBR[MAXS], sSR[MAXS], sBA[MAXS], sSA[MAXS];   // (CPU, 08c) the ratio and level last worked out, and their step a block
    double sw[MAXS], swc_[MAXS], sws_[MAXS];               // (CPU, 08c) the angle a sample sc, ss were made for, its cos and sin (double)
    bool sseen[MAXS];
    float scurUsed[MAXS];          // the ratio sc, ss were made for
    int16_t sharm[MAXS];           // (15b) its harmonic number (HARM layer; 0: none), for FM
    float sfmg[MAXS];              // (15b) its level's movement this block (PITCH MOD and AMP), a gain: an FM depth follows it         // (two: a glide between two paired tones carries both wobbles)
    // 25a, MEMORY: each tone's level as the lanes make it (L) and as it rings (M: up at once, down over MEMORY's time);
    // rest: REVOICE's cents where the tone last stood still, and for how long (s); smv: VIBRATO or AMP moves it (the SPECTRUM)
    float sM[MAXS], srest[MAXS], sstill[MAXS], nM[MAXN];
    bool smv[MAXS], nmv[MAXN], sring[MAXS], nring[MAXN];   // (sring, nring: it only rings on)
    uint8_t nringing = 0;
    bool memFresh = true;          // a new note: nothing rings yet
    uint32_t ringId = 0;
    // noise bands
    int nn = 0;
    uint32_t nkey[MAXN]; float namp[MAXN], nampT[MAXN], ncents[MAXN], nratio[MAXN], ncur[MAXN], nwidth[MAXN];
    float nic[MAXN][4], na1[MAXN], na2[MAXN], na3[MAXN], nk[MAXN], ngain[MAXN];
    double nph[MAXN];
    float ncut[MAXN];              // (08c) the noise layer's cuts at the band's pitch
    float nBR[MAXN], nSR[MAXN], nBA[MAXN], nSA[MAXN];
    bool nseen[MAXN];
    float nwPrev[MAXN], ncurUsed[MAXN];   // the width and ratio the band's coefficients were made for
    Lay lay;                       // (25b) the plan's tones as arrays
    float norm = 1, normPrev = 1;  // the level keeper (normPrev: where the last stretch ended; the gain ramps from there)
    float duck = 0;                // the missing fundamental's step back, dB (glided)
    bool duckFresh = true;         // a new note starts at it (no bump from 0 dB on the attack)
    int snap = 0;                  // 09c: a new note's tones and level keeper start at their levels (the AMP envelope fades in):
                                   // 2 at the note, 1 once its targets are worked out, 0 after its first render
    float h234 = 0;                // the power of harmonics 2..4 (as played) against which the fundamental steps back
    float livePeak = 0;            // (08b) the loudest tone this note has played (the live partials' 0 dB)
    double gph = 0;                // the note's shared motion: its place on its curves (glue, 05a)
    float gst = 0, gFrom = 0;      // (22a) GLIDE: the note's pitch offset now and at the slide's start, semitones
    double gLeft = 0, gLen = 0;    // and the samples left of the slide, of its length
    float gC = 0, gD = 0;          // the shared motion this block (-1 .. 1, times its swell)
    NotePhase np;                  // (10b) the note's own place on the AMP drifts' curves (SYNC's shared timing)
    uint32_t dseed = 1;            // (11a) the note's DRIFT: each tone's detune comes from its key and this
    // (11a) WIDTH: each tone's place between left and right at full width (-1 .. 1, from its key and pitch), and its two
    // gains at the width they were made for (panW; a new tone: -1)
    float span[MAXS], sgl[MAXS], sgr[MAXS], npan[MAXN], ngl[MAXN], ngr[MAXN];
    float panW = -1;
    // (12h) SHIMMER's second copy: each sine's own rotation (sre2, sim2) and coefficients (sc2, ss2; sw2 .. the angle they
    // were made for, in double), each band's own filter states (nic2) and noise; both copies' gains (the first copy
    // uses sgl / sgr, ngl / ngr); shOn: the copies were on last block (panC: when the gains were made)
    float sre2[MAXS], sim2[MAXS], sc2[MAXS], ss2[MAXS], sgl2[MAXS], sgr2[MAXS];
    double sw2[MAXS], swc2_[MAXS], sws2_[MAXS];
    float nic2[MAXN][4], ngl2[MAXN], ngr2[MAXN];
    uint32_t noise2 = 98765;
    bool shOn = false;
    int panC = -1;
    float shA = 0, shB = 0;        // the two copies' cents this block
    uint32_t noise = 12345;
    // reuse (CPU, build 04f): what the targets were worked out from last block; still = nothing wobbled then
    const void* lastPlan = nullptr; const void* lastMPlan = nullptr; const void* lastAPlan = nullptr;
    const void* lastMPlanB = nullptr; const void* lastAPlanB = nullptr; const void* lastMBase = nullptr; const void* lastABase = nullptr;   // (10a: the movement on the way's end point)
    float lastT = -1, lastMT = -1, lastAT = -1, lastFc = 1e9f;
    unsigned lastTone = 0;         // the engine's tone settings' version they were made with
    bool wobbled = true;
    bool ctlOdd = false;           // (CPU, 08c) a wobbling voice's targets: every other block
    bool ctlJump = true;           // (12a) the last worked-out block jumped (a new note, a step): the next is worked out too
    double dtAcc = 0;              // the time since they were last worked out
    int ctlN = 1;                  // and the blocks
    float fundRaw = 0;             // the fundamental's target before its ducking
    // (15b) FM: the carriers this block, by harmonic number (the stand-ins already worked out), each with its modulators
    // and depths; fmo: what the last render played (a depth glides from it over the block; a pair gone fades out)
    struct FmCar { uint8_t c = 0, k = 0; uint8_t m[FM_GLIDE] = {}; float I[FM_GLIDE] = {}; };
    static constexpr int FMC_MAX = 64;
    FmCar fmc[FMC_MAX]; int nfc = 0;
    FmCar fmo[FMC_MAX]; int nfo = 0;
    FmCar fmm[FMC_MAX]; int nfm = 0;   // (25a) MEMORY: the depths as they ring on (I: the lane's own depth)
};

// (15d) REVOICE CURVE: -1 = a step at the start, +1 = a step at the end, 0 = even, curves between
inline float curveT(float t, float c) {
    t = std::max(0.f, std::min(1.f, t));
    if (c <= -0.999f) return t > 0 ? 1.f : 0.f;
    if (c >= 0.999f) return t < 1 ? 0.f : 1.f;
    if (c < 0) return 1.f - std::pow(1.f - t, 1.f / (1.f + c));
    if (c > 0) return std::pow(t, 1.f / (1.f - c));
    return t;
}

// 24b (user 12-23, 12-24, the PAD): how far the dot at x, y (-1 .. 1, the middle 0) pushes a lane, as a share of the whole
// lane (-, + : toward its start, its end). The lane's line points at `turn` degrees (0 right, 90 up); the push is the dot's
// place along it, square on: at the line's end half a lane at FOLLOW 1. CURVE shapes the way out from the middle (curveT).
// Past the line's end (only the square's corners reach there) it goes on evenly
inline float padPush(float x, float y, float turn, float follow, float curve) {
    const double a = turn * 3.14159265358979 / 180;
    const float p = (float)(x * std::cos(a) + y * std::sin(a)), q = std::fabs(p);
    if (q < 1e-6f) return 0;
    const float s = q < 1 ? curveT(q, curve) : q;
    return (p < 0 ? -s : s) * follow * 0.5f;
}

class Engine {
public:
    Ring<Ev, 512> events;
    Ring<Cmd, 64> trash;
    std::atomic<float> cursor{0}, mcursor{0}, acursor{0}, previewT{0}, bpm{120};
    std::atomic<int> cursorJumps{0}, mcursorJumps{0}, acursorJumps{0};   // counted up when a cursor moves by a commit or an undo: no glide then
    // TONE (agreed 12-03, mockup v05; 11a: the harmonic layer's level too; 12d, user 12-12: harmonics 2 and up only, an
    // output level the inner workings do not see; the tilt is gone): the three layers' levels, dB; the harmonic stretch (semitones at the 8th harmonic)
    std::atomic<float> harmDb{0}, inhDb{0}, noiseDb{0}, stretchSt{0};
    // 11a: SYNC, one live value (0 .. TOGETHER_MAX) for every point of PITCH MOD and AMP (was each point's own)
    std::atomic<float> syncAmt{0};
    // 11a: DRIFT (cents, 0 .. DRIFT_MAX) and WIDTH (0 .. 1)
    std::atomic<float> driftCt{0}, width{0};
    // 12c: SHIMMER, cents (0 .. SHIMMER_MAX)
    std::atomic<float> shimmerCt{0};
    std::atomic<float> fmAmt{1};
    std::atomic<float> laneRate{1}, rvCurve{0};   // (15d) RATE: every Road / Seq interval 1 / this; REVOICE CURVE -1 .. 1
    // 21a (the EDIT page, user 12-16): each lane's CURVE (-1 .. 1; REVOICE's is rvCurve), RATE (times the global, not
    // capped) and OFFSET (a share of its Seq, 0 .. 1: the start step), the globals CURVE AMT (a scaler, -1 .. 1) and
    // OFFSET (0 .. 1, added); MUTE (bit l: lane l's effect bypassed; TIMBRE has none); restart: Live's transport started
    std::atomic<float> laneCurve[NLANES] = {{0}, {0}, {0}, {0}, {0}, {0}}, laneRateL[NLANES] = {{1}, {1}, {1}, {1}, {1}, {1}},
                       laneOff[NLANES] = {{0}, {0}, {0}, {0}, {0}, {0}};
    std::atomic<int> laneLen[NLANES] = {{0}, {0}, {0}, {0}, {0}, {0}};   // LENGTH: how many of its Seq steps repeat (0: all; seq.h)
    std::atomic<float> curveAmt{1}, offAll{0};
    std::atomic<int> muteBits{0}, restarts{0};
    // 24b, the PAD: each lane's push, a share of the lane (padPush), on top of its own Drag / Path / Seq place; and for the
    // display each lane's own place and where the push puts it, as shares (the newest note's; none sounding: its last, a
    // Drag lane's cursor)
    std::atomic<float> push[NLANES] = {{0}, {0}, {0}, {0}, {0}, {0}};
    std::atomic<float> ownPos[NLANES] = {{0}, {0}, {0}, {0}, {0}, {0}}, outPos[NLANES] = {{0}, {0}, {0}, {0}, {0}, {0}};
    std::atomic<int> wrapPos[NLANES] = {{0}, {0}, {0}, {0}, {0}, {0}};   // (25a) Loop: 1 pushed on past the lane's end, -1 past its start
    // 22a (user 12-21: "cutoffs that limit what frquencies theyre allowed to modulate ... i'd want to set the cutoffs
    // myself"): each lane's RANGE, a LO and a HI in fixed Hz (CUT_LO_OFF or less / CUT_HI_OFF or more: off) with their
    // slopes (12 / 24 / 48 dB per octave): a tone's share of the lane's effect is the band's level at its pitch, as the
    // layer cuts' (a soft edge, so a tone gliding across does not jump). TIMBRE has none
    std::atomic<float> rangeLo[NLANES], rangeHi[NLANES], rangeLoS[NLANES], rangeHiS[NLANES];
    std::atomic<float> vowAmt{1};  // (15c) VOWEL STRENGTH: -VOW_AMT_MAX .. VOW_AMT_MAX   // (15b) FM STRENGTH: every FM depth times this (0 .. FM_AMT_MAX)
    // 11a: the high-pass, octaves over the note (HP_OFF or less: off), 12 or 24 dB per octave
    std::atomic<float> hpOct{(float)HP_OFF}, hpSlope{12};
    // MOVE AMOUNT (user 12-04, build 04f; replaces the stretch dial): every tone's wobble depth scaled together, 0 .. 2
    std::atomic<float> moveAmount{1};
    // 25a (user 12-25 01:48: "yeah, these three for now"): VELOCITY: LEVEL (0 .. 1: how much of the level a soft key takes away),
    // FILTER ENV and FM (-1 .. 1: how much velocity scales them; below 0 turned over, a soft key the most); MEMORY (s);
    // FUND's mute (the fundamental alone, at the very end); the PAD's Loop (past a lane's end on to its other end)
    std::atomic<float> velLevel{1}, velFenv{0}, velFmAmt{0}, memS{0};
    std::atomic<int> fundMute{0}, padLoop{0};
    std::atomic<float> gainDb{0};     // GAIN (user 12-08, mockup v20): dB before the limiter; -90 or less = off
    std::atomic<float> speedS{(float)GLUE_TURN};   // SPEED (08a): the wobble's turn, s; every tone's rate scaled by GLUE_TURN / it
    // FOLLOW (agreed 12-04): how much the inharmonic and the noise layer follow the note (0.05 .. 1), toward the anchor
    std::atomic<float> followInh{1}, followNoise{1}, anchorHz{110};
    // EQ FOLLOW (agreed 12-05): how far the EQ curve and the filter slide with the note (0 .. 1; 0: fixed where they
    // sit for the anchor note); the filter's slope (12 or 24 dB per octave)
    std::atomic<float> eqFollow{1}, filterSlope{(float)FILTER_SLOPE};
    // the filter (agreed 12-04): its cutoff in octaves above the note (FILTER_OFF: open) and its resonance (0..1); the
    // filter envelope moves the cutoff per note: start and hold in octaves from the cutoff, times in seconds
    std::atomic<float> filterOct{(float)FILTER_DEFAULT}, filterRes{0};
    std::atomic<float> fStart{0}, fHold{0}, fA{0.005f}, fD{0.6f}, fR{0.2f};   // (08b: decay 600 ms)
    std::atomic<float> fPeak{0}, fEnd{0}, fCa{0}, fCd{0}, fCr{0};   // (04f, Operator-style: the peak, the end, the bends)
    // the volume envelope (AMP, agreed 12-04): seconds, and the sustain as a gain (0..1)
    std::atomic<float> aA{0.001f}, aD{0.3f}, aS{1}, aR{0.08f};
    std::atomic<float> aInit{0}, aPeak{1}, aEnd{0}, aCa{0}, aCd{0}, aCr{0};   // (04f: gains 0..1, the bends)
    // the layer envelopes (08a, agreed 12-08: harmonic, inharmonic, noise; 08b: start 0 ms up, full, 2 s down): gains 0..1, seconds, bends
    std::atomic<float> lInit[3], lA[3], lPeak[3], lD[3], lSus[3], lR[3], lEnd[3], lCa[3], lCd[3], lCr[3];
    // the layer cuts (08c, agreed 12-08, mockup v23): a low and a high cut per layer, fixed Hz (CUT_LO_OFF or less / CUT_HI_OFF
    // or more: off), each 12 or 24 dB per octave
    std::atomic<float> cutLo[3], cutHi[3], cutLoS[3], cutHiS[3];
    std::atomic<float> voicePos[VOICES], voiceMPos[VOICES], voiceAPos[VOICES];
    // 12h: the SHAPE lanes' cursors (Drag) and playheads, KEY / SCALE (shape.h), and PITCH (semitones, -48 .. 48, user
    // 12-13: "we need it to be smooth": it glides as the levels do)
    std::atomic<float> scursor[NSHAPE];
    std::atomic<int> scursorJumps[NSHAPE];
    std::atomic<float> voiceSPos[NSHAPE][VOICES];
    std::atomic<int> keyRoot{0}, scaleIdx{0};
    std::atomic<float> pitchSt{0};
    std::atomic<float> glideS{0};   // 22a: GLIDE, s (0: off)
    std::atomic<int> voiceOn[VOICES];
    bool quietSkip = true;
    bool noteFree = true;       // (12c) each note its own place on the swells (tests turn it off for the null test)
    bool glideAll = true;       // (12a: gliding voices every other block too; tests turn it off to measure what it changes)
    bool halveControl = true;   // (CPU, 08c: the engine test turns it off to measure what it changes)   // (the engine test turns it off to hear what the quiet tones' skipping changes)

    Engine() {
        for (int i = 0; i < VOICES; i++) { voicePos[i] = 0; voiceMPos[i] = 0; voiceAPos[i] = 0; voiceOn[i] = 0; voices_[i].noise = 0x1234567u + 77777u * i; }
        for (int l = 0; l < NSHAPE; l++) { scursor[l] = 0; scursorJumps[l] = 0; for (int i = 0; i < VOICES; i++) voiceSPos[l][i] = 0; }
        for (int l = 0; l < NLANES; l++) { rangeLo[l] = (float)CUT_LO_OFF; rangeHi[l] = (float)CUT_HI_OFF; rangeLoS[l] = 12; rangeHiS[l] = 12; }
        for (int l = 0; l < 3; l++) {
            lInit[l] = 0; lPeak[l] = 1; lSus[l] = 1; lEnd[l] = 0; lA[l] = 0; lD[l] = 0.3f; lR[l] = 2;   // (08b: from silence in 0 ms, 2 s down)
            lCa[l] = 0; lCd[l] = 0; lCr[l] = 0;
            cutLo[l] = (float)CUT_LO_OFF; cutHi[l] = (float)CUT_HI_OFF; cutLoS[l] = 12; cutHiS[l] = 12;
        }
    }
    ~Engine() {
        for (int t = 1; t < NCMD; t++) { const uintptr_t m = mail_[t].exchange(EMPTY); if (m != EMPTY && m) dispose(t, (void*)m); }
        collect();
        delete line_; delete preview_; delete play_; delete mline_; delete mpreview_; delete eq_; delete aline_; delete apreview_;
        delete shape_; delete spreview_;   // (15d leak check: the SHAPE lines (12h) were never freed when a device closed)
    }

    void prepare(double sr) {
        sr_ = sr > 0 ? sr : 48000;
        kSmooth_ = (float)(1 - std::exp(-BLOCK / (SMOOTH_S * sr_)));
        kDuck_ = (float)(1 - std::exp(-BLOCK / (DUCK_S * sr_)));
        kHold1_ = (float)(1 - std::exp(-1 / (SMOOTH_S * sr_)));
        kGain_ = (float)(1 - std::exp(-2 / (SMOOTH_S * sr_)));   // (two stages of half the time: about SMOOTH_S in all)
        limiter_.prepare(sr_, LIMIT, LIMIT_REL_S);
    }
    static constexpr int latency() { return LIMIT_LATENCY; }   // samples; the patcher declares it (build_device.py)

    // ---- main thread
    void noteOn(int note, int vel) { events.push({1, (uint8_t)note, (uint8_t)vel}); }
    void noteOff(int note) { events.push({0, (uint8_t)note, 0}); }
    // the newest of each kind wins (a mailbox per kind, not a queue: while audio is stopped nothing piles up, and a
    // "no preview" can never be dropped behind a full ring)
    void send(int type, void* p) {
        const uintptr_t old = mail_[type].exchange((uintptr_t)p);
        if (old != EMPTY && old) dispose(type, (void*)old);   // (never taken by the audio thread: still ours)
    }
    void collect() { Cmd c; while (trash.pop(c)) dispose(c.type, c.ptr); }
    static void dispose(int type, void* p) {
        if (type == SET_LINE) delete (LineData*)p;
        else if (type == SET_PREVIEW) delete (PreviewData*)p;
        else if (type == SET_PLAY) delete (PlayData*)p;
        else if (type == SET_MLINE) delete (MoveLineData*)p;
        else if (type == SET_MPREVIEW || type == SET_APREVIEW) delete (MovePreviewData*)p;
        else if (type == SET_ALINE) delete (MoveLineData*)p;
        else if (type == SET_EQ) delete (EqTable*)p;
        else if (type == SET_SHAPE) delete (ShapeLines*)p;
        else if (type == SET_SPREVIEW) delete (ShapePreview*)p;
    }

    // ---- audio thread
    void process(float* outL, float* outR, int n) {
        const NoDenormals ftz;   // (15f: flush-to-zero while rendering; the host's setting comes back after)
        for (int type = 1; type < NCMD; type++) {
            const uintptr_t got = mail_[type].exchange(EMPTY);
            if (got == EMPTY) continue;
            void* p = (void*)got;
            void* old = nullptr;
            if (type == SET_LINE) { old = line_; line_ = (LineData*)p; }
            else if (type == SET_PREVIEW) { old = preview_; preview_ = (PreviewData*)p; }
            else if (type == SET_PLAY) { old = play_; play_ = (PlayData*)p; for (int& x : seqStep_) x = -1; }
            else if (type == SET_MLINE) { old = mline_; mline_ = (MoveLineData*)p; }
            else if (type == SET_MPREVIEW) { old = mpreview_; mpreview_ = (MovePreviewData*)p; }
            else if (type == SET_ALINE) { old = aline_; aline_ = (MoveLineData*)p; }
            else if (type == SET_APREVIEW) { old = apreview_; apreview_ = (MovePreviewData*)p; }
            else if (type == SET_EQ) { old = eq_; eq_ = (EqTable*)p; }
            else if (type == SET_SHAPE) { old = shape_; shape_ = (ShapeLines*)p; shapeVersion_++; }
            else if (type == SET_SPREVIEW) { old = spreview_; spreview_ = (ShapePreview*)p; shapeVersion_++; }
            if (type == SET_EQ) eqVersion_++; else if (type != SET_PLAY && type != SET_SHAPE && type != SET_SPREVIEW) planVersion_++;
            if (old && !trash.push({type, old})) leaked_++;   // (never: at most 8 a block, drained every 40 ms)
        }
        Ev e;
        bool fresh[VOICES] = {};
        while (events.pop(e)) {
            if (!e.on) { stopNote(e.note); continue; }
            const int vi = startNote(e.note, e.vel);
            if (vi >= 0) fresh[vi] = true;
        }
        // 22a (user 12-21: "make it a true instant start"): a note that starts inside a control block is worked out now
        // (no step on), so it sounds from the block's next sample instead of the next block's (up to BLOCK samples late)
        if (phase_ != 0 && clock_ > 0) for (int vi = 0; vi < VOICES; vi++) if (fresh[vi]) voiceControl(vi, 0, 0.f);
        for (int i = 0; i < n; i++) { outL[i] = 0; outR[i] = 0; }
        if ((clock_ + n) / LIVE_EVERY != clock_ / LIVE_EVERY) publishLive();
        int done = 0;
        while (done < n) {
            if (phase_ == 0) control();
            const int m = std::min(n - done, BLOCK - phase_);
            fmBus_ = false;
            bool anyCp = false;   // (12h: SHIMMER's copies sound on both sides, whatever WIDTH says)
            for (Voice& v : voices_) anyCp |= v.sounding && v.shOn;
            if (widthS_ > 0 || !anyCp) {
                for (Voice& v : voices_) if (v.sounding) render(v, outL + done, outR + done, m);
                if (widthS_ <= 0) std::memcpy(outR + done, outL + done, sizeof(float) * (size_t)m);   // (WIDTH 0: both sides the same)
            } else {   // (WIDTH 0 with copies: a voice without them (it just switched) goes to both sides)
                float mono[BLOCK] = {};
                for (Voice& v : voices_) if (v.sounding) { if (v.shOn) render(v, outL + done, outR + done, m); else render(v, mono, mono, m); }
                for (int j = 0; j < m; j++) { outL[done + j] += mono[j]; outR[done + j] += mono[j]; }
            }
            if (fmBus_ || fmTail_ > 0) {   // (25a) the FM carriers through HARMONIC's cuts (and a moment after the last, for the filter to ring out)
                if (!fmBus_) { fmTail_--; std::memset(fmL_, 0, sizeof fmL_); std::memset(fmR_, 0, sizeof fmR_); } else fmTail_ = (int)(0.2 * sr_ / BLOCK);
                fmCut_.process(fmL_, fmR_, m, phase_, sr_);
                for (int j = 0; j < m; j++) { outL[done + j] += fmL_[j]; outR[done + j] += fmR_[j]; }
            }
            phase_ = (phase_ + m) % BLOCK;
            done += m;
            clock_ += m;
        }
        // the player's GAIN, then the safety limiter (BUILD.md 1; limiter.h). No level follows the number of notes (user
        // 12-08: "dont do this automatically. I can always adjust manually"): like other synths, chords simply add up.
        const float gDb = gainDb.load();
        const float gT = gDb <= -90 ? 0.f : (float)std::pow(10.0, std::min((double)gDb, GAIN_MAX_DB) / 20);
        for (int i = 0; i < n; i++) {
            gainA_ += (gT - gainA_) * kGain_; gainG_ += (gainA_ - gainG_) * kGain_;   // (two one-poles over SMOOTH_S: S-shaped)
            float yr;
            const float y = limiter_.process2(outL[i] * gainG_, outR[i] * gainG_, yr);   // (11a: both sides, one gain)
            outL[i] = y; outR[i] = yr;
        }
    }

    // ---- the live partials (08b, user 12-08: "check if the tones are represented correctly real time"): every
    // LIVE_EVERY samples the audio thread writes what the newest sounding note plays (each sine and noise band: octaves
    // over the note, dB against the loudest this note has played, after the EQ, the filter, TONE, the layer and AMP
    // envelopes; before GAIN and the limiter) under a sequence count (odd while writing); the main thread copies it.
    static constexpr int LIVE_N = MAXS + MAXN, LIVE_FM = 512, LIVE_EVERY = 1024;
    // a copy for the display: false when the audio thread was writing (try again next time); note -1: nothing sounds
    // 25a: with FM's side tones (their own, up to FM_SIDE a side of each pair), through HARMONIC's cuts; and what a tone is
    // (info: layer, a band's width in octaves, 1 moving), 3 numbers a tone, when asked for
    bool readLive(std::vector<double>& out, int& note, std::vector<double>* info = nullptr) const {
        const uint32_t s0 = liveSeq_.load(std::memory_order_acquire);
        if (s0 & 1) return false;
        const int n = liveN_.load(std::memory_order_relaxed);
        note = liveNote_.load(std::memory_order_relaxed);
        out.clear();
        if (info) info->clear();
        for (int i = 0; i < n; i++) {
            out.push_back(liveO_[i].load(std::memory_order_relaxed)); out.push_back(liveDb_[i].load(std::memory_order_relaxed));
            if (info) { const int k = liveK_[i].load(std::memory_order_relaxed); info->push_back(k & 3); info->push_back(liveW_[i].load(std::memory_order_relaxed)); info->push_back(k >> 2); }
        }
        const int nf = liveNF_.load(std::memory_order_relaxed);
        std::vector<SidePair> sp;
        for (int i = 0; i < nf; i++) sp.push_back({liveFc_[i].load(std::memory_order_relaxed), liveFm_[i].load(std::memory_order_relaxed), liveFi_[i].load(std::memory_order_relaxed), liveFa_[i].load(std::memory_order_relaxed)});
        if (nf && note >= 0) sideTones(sp, 440.0 * std::pow(2.0, (note - 69) / 12.0), out, info);
        std::atomic_thread_fence(std::memory_order_acquire);
        return liveSeq_.load(std::memory_order_relaxed) == s0;
    }
    // 25a: FM's side tones: a carrier (its ratio, level in dB before the cuts) pushed by a modulator (its ratio) at depth I sounds at
    // carrier +- k modulators, each at Jk(I); each pair on its own (two modulators' mixed tones are left out: a picture)
    struct SidePair { double c, m, I, db; };
    static constexpr int FM_SIDE = 12;   // HAND-PICKED
    void sideTones(const std::vector<SidePair>& P, double refHz, std::vector<double>& out, std::vector<double>* info) const {
        double J[FM_SIDE + 1];   // (CPU, 25b: the two sides of a pair share their J)
        for (const SidePair& p : P) for (int k = -FM_SIDE; k <= FM_SIDE; k++) {
            if (!k) continue;
            if (k < 0) J[-k] = std::fabs(besselJ(-k, p.I));
            const double r = std::fabs(p.c + k * p.m), g = J[std::abs(k)] * cutGain(r * refHz, cutLo[HARM].load(), cutLoS[HARM].load(), cutHi[HARM].load(), cutHiS[HARM].load());
            if (r < 0.02 || r * refHz > 0.45 * sr_ || g < 1e-4) continue;
            const double db = p.db + 20 * std::log10(g);
            if (db < -60) continue;
            out.push_back(std::log2(r)); out.push_back(db);
            if (info) { info->push_back(HARM); info->push_back(0); info->push_back(0); }
        }
    }
    static double besselJ(int n, double x) {   // (its series; x at most FM_DEPTH_MAX x FM_AMT_MAX)
        double t = 1, s = 0;
        for (int i = 1; i <= n; i++) t *= x / 2 / i;
        for (int k = 0; k < 60; k++) { s += t; t *= -(x * x / 4) / ((k + 1.0) * (k + 1 + n)); if (std::fabs(t) < 1e-12 && k > x) break; }
        return s;
    }
    static float velShare(float a, float vel) { a = std::max(-1.f, std::min(1.f, a)); return a >= 0 ? 1 - a + a * vel : 1 + a * vel; }
    double sampleRate() const { return sr_; }
    float laneCurveOf(int l) const { return l == 3 ? rvCurve.load() : laneCurve[l].load(); }
    int leaked() const { return leaked_; }
    const Voice& voice(int i) const { return voices_[i]; }

    // the EQ curve without the filter (main thread builds it: Controller::setEq)
    // p (EQ_P): low shelf oct, dB; bump 1 oct, dB; bump 2 oct, dB; high shelf oct, dB; bump 3 oct, dB (05a); the
    // three bumps' Q (05a: width 0.5 / Q octaves)
    static float eqDb(double o, const double* p) {
        double d = p[1] / (1 + std::exp(EQ_SHELF_K * (o - p[0])));
        const int B[3][3] = {{2, 3, 10}, {4, 5, 11}, {8, 9, 12}};
        for (const auto& b : B) {
            const double w = 0.5 / std::max(0.05, p[b[2]]), x = (o - p[b[0]]) / w;
            d += p[b[1]] * std::exp(-x * x);
        }
        d += p[7] / (1 + std::exp(-EQ_SHELF_K * (o - p[6])));
        return (float)d;
    }
    // the filter's part at x octaves above its cutoff
    // 08a (user 12-07: "the cutoff is a hard straight line"): a real low-pass response, one (12 dB/oct) or two (24) two-pole
    // stages, each 1 / sqrt((1 - r^2)^2 + (r / q)^2), r = 2^x; the resonance raises q so its peak is about +12 dB at full
    // (as 04d's bump; HAND-PICKED: q = 0.707 * 2^(res * 2.5) for 12, * 2^(res * 1.5) a stage for 24). eq.h draws the same.
    // 22a: 48 dB = four stages; the resonance's q a stage keeps the whole peak about +12 dB: 2^(0.5 + 2 / stages)
    static float filterDb(float x, float res, float slope = (float)FILTER_SLOPE) {
        const float q = filterQ(res, slope), r2 = std::exp2(2 * std::min(x, 14.f));
        const float m = (1 - r2) * (1 - r2) + r2 / (q * q);
        return -10 * std::log10(m) * (float)slopeStages(slope);
    }
    // the same as a gain (CPU, 08c): q worked out once a block (filterQ), no dB round trip; far under the cutoff (8
    // octaves: under 0.0001 dB) exactly 1
    static float filterQ(float res, float slope) {
        const float rr = res < 0 ? 0.f : (res > 1 ? 1.f : res);
        return 0.70710678f * std::exp2(rr * (0.5f + 2.f / (float)slopeStages(slope)));
    }
    static float stagesGain(float m, int st) {   // 1 / sqrt(m) a stage
        return st == 1 ? 1 / std::sqrt(m) : (st == 2 ? 1 / m : 1 / (m * m));
    }
    static float filterGain(float x, float iq2, int st) {
        if (x < -8) return 1.f;
        const float r2 = std::exp2(2 * std::min(x, 14.f));
        const float m = (1 - r2) * (1 - r2) + r2 * iq2;
        return stagesGain(m, st);
    }
    // 11a: the high-pass at x octaves over its cutoff: one (12 dB/oct) or two (24) Butterworth two-pole stages,
    // |H|^2 = r^4 / (1 + r^4) a stage, r = 2^x (no resonance); eq.h draws the same
    // 25a: a layer or master level in dB as a gain (LEVEL_OFF or less: silence)
    static float levelGain(float db) { return db <= (float)LEVEL_OFF ? 0.f : std::exp2(std::min(24.f, db) * 0.16609640f); }
    static float hpDb(float x, float slope = 12) {
        const float m = 1 + std::exp2(-4 * std::max(-14.f, x));
        return -10 * std::log10(m) * (float)slopeStages(slope);
    }
    static float hpGain(float x, int st) {
        if (x > 8) return 1.f;
        const float m = 1 + std::exp2(-4 * std::max(-14.f, x));
        return stagesGain(m, st);
    }
    // 11a: WIDTH, a tone's place at full width: its key's own side, times how far its pitch (lr octaves over the note)
    // lets it go (none up to PAN_LO, all from PAN_HI, an S between)
    static float panOf(uint32_t key, float lr) {
        const float f = std::max(0.f, std::min(1.f, (lr - (float)PAN_LO) / (float)(PAN_HI - PAN_LO)));
        return (float)(hash01(key, 0x5A17u) * 2 - 1) * f * f * (3 - 2 * f);
    }
    // 12h: SHIMMER, a copy's wander at note time ts (-1 .. 1: two slow cosines, its rate and places from the note's seed
    // and the copy)
    static float shimmerPath(uint32_t dseed, int copy, double ts) {
        const uint32_t k = 0x5A11u + 977u * (uint32_t)copy;
        const double r1 = SHIM_RATE_LO + (SHIM_RATE_HI - SHIM_RATE_LO) * hash01(k, dseed ^ 0x51A3u);
        const double r2 = r1 * (1.4 + 0.5 * hash01(k, dseed ^ 0x9E37u));
        return 0.65f * kCosT(r1 * ts + hash01(k, dseed ^ 0x2C1Bu)) + 0.35f * kCosT(r2 * ts + hash01(k, dseed ^ 0x7F4Au));
    }
    // the two copies' amplitude at depth ct: coherent (no detune) they sum to the centre's level, at SHIM_PAN each way;
    // from SHIM_EQ_CT on, equal power
    static float shimLevel(float ct) {
        float l1, r1, l2, r2;
        panGains((float)-SHIM_PAN, 1, l1, r1); panGains((float)SHIM_PAN, 1, l2, r2);
        const float coh = 1 / (l1 + l2), pow_ = 1 / std::sqrt(l1 * l1 + l2 * l2);
        const float f = std::max(0.f, std::min(1.f, ct / (float)SHIM_EQ_CT));
        return coh + (pow_ - coh) * f * f * (3 - 2 * f);
    }
    // its two gains at width w: equal power, 1 and 1 in the middle (so WIDTH 0 is the mono sound)
    static void panGains(float u, float w, float& l, float& r) {
        const float a = (1 + u * w) * 0.78539816f;
        l = 1.41421356f * std::cos(a); r = 1.41421356f * std::sin(a);
    }
    // (22a, the engine test) a voice's note, whether it is held, its GLIDE offset now (semitones)
    int voiceNote(int i) const { return voices_[i].note; }
    bool voiceHeld(int i) const { return voices_[i].held; }
    float voiceGlide(int i) const { return voices_[i].gst; }

private:
    Voice voices_[VOICES];
    std::atomic<uintptr_t> mail_[NCMD] = {{EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}};
    LineData* line_ = nullptr;
    PreviewData* preview_ = nullptr;
    PlayData* play_ = nullptr;
    MoveLineData* mline_ = nullptr;
    MovePreviewData* mpreview_ = nullptr;
    MoveLineData* aline_ = nullptr;          // the AMP line (08a)
    MovePreviewData* apreview_ = nullptr;
    EqTable* eq_ = nullptr;
    ShapeLines* shape_ = nullptr;            // 12h
    ShapePreview* spreview_ = nullptr;
    unsigned shapeVersion_ = 1;
    float pitchS_ = 0;                       // 12h: PITCH this block (glided)
    double refHz_ = 440;                     // 12h: the voice being worked out's key, Hz (its oscillators' ratios are over it)
    double sr_ = 48000, beats_ = 0;
    float swCos_[4] = {1, 1, 1, 1}, swSin_[4] = {0, 0, 0, 0};   // the four swells' phases this block (cos, sin)
    // 10b (user 12-10: "speed should also scale the amp"): the AMP line's own beat clock, run at SPEED times the tempo,
    // and its four swells' phases (at SPEED 1x the same as the tempo's)
    double aBeats_ = 0;
    float aswCos_[4] = {1, 1, 1, 1}, aswSin_[4] = {0, 0, 0, 0};
    // 12c (user 12-12: "random place per note"): the voice being worked out's own swells, the shared ones turned by the
    // note's place (set per voice in control(); the same as the shared ones when notes are not free)
    float vswC_[4] = {1, 1, 1, 1}, vswS_[4] = {0, 0, 0, 0}, vaswC_[4] = {1, 1, 1, 1}, vaswS_[4] = {0, 0, 0, 0};
    double vOff_ = 0;                                          // that place, in turns (for the curves read from the table)
    double gphAll_ = 0;                                        // (12c) the song's one shared motion, for SYNC past 70 %
    float moveAmt_ = 1;                                        // the global movement amount this block
    float widthS_ = 0;                                         // (11a) WIDTH this block (glided)
    float spd_ = 1;                                            // SPEED this block: the rate scale (GLUE_TURN / speedS)
    float rate_ = 1, rvCurveS_ = 0;                            // (15d) RATE and REVOICE CURVE this block
    float curveS_[NLANES] = {}, rateS_[NLANES] = {1, 1, 1, 1, 1, 1};   // (21a) each lane's CURVE (x CURVE AMT) and RATE (x RATE) this block
    int muteS_ = 0, restartsSeen_ = 0;
    EnvP fp_, lp_[3]; float kHoldB_ = 0;   // (22a) the envelopes' settings this control block (voiceControl)
    // (25a) GLIDE: the notes of the chord being played and their voices, the last chord's pitches, whether a key was held as it began
    int curN_[VOICES] = {}, curV_[VOICES] = {}, nCur_ = 0, nPrev_ = 0;
    float prevP_[VOICES] = {};
    bool legato_ = false;
    uint64_t chordAt_ = 0;
    static constexpr int TONE_NSIG = 37 + 4 * NLANES;   // (22a: and the lanes' RANGE)
    // 22a: the lanes' RANGE this block (rngOn_: either edge set)
    float rngLo_[NLANES] = {}, rngHi_[NLANES] = {}, rngLoS_[NLANES] = {}, rngHiS_[NLANES] = {};
    bool rngOn_[NLANES] = {};
    float rangeW(int l, double hz) const { return rngOn_[l] ? cutGain(hz, rngLo_[l], rngLoS_[l], rngHi_[l], rngHiS_[l]) : 1.f; }
    float toneSig_[TONE_NSIG] = {};                                 // the tone settings last block (a change: toneVersion_++)
    unsigned toneVersion_ = 1;
    unsigned eqVersion_ = 0, planVersion_ = 0, seenEq_ = 0, seenPlan_ = 0;                // counted up as a new EQ / line / preview arrives
    float kDuck_ = 0.01f, kHold1_ = 0.004f;
    float kSmooth_ = 0.1f, curS_[NLANES] = {0, 0, 0, 0, 0, 0};
    float pushS_[NLANES] = {0, 0, 0, 0, 0, 0}, ownS_[NLANES] = {0, 0, 0, 0, 0, 0};   // (24b) the PAD's push this block; the lanes' own places
    TruePeakLimiter limiter_;
    CutFilter fmCut_; float fmL_[BLOCK], fmR_[BLOCK]; bool fmBus_ = false; int fmTail_ = 0;   // (25a)
    float memK_ = 0; bool memOn_ = false;   // (25a) MEMORY this block: its decay a second (nepers; 0: hold), on
    float gainA_ = 1, gainG_ = 1, kGain_ = 0.01f;   // GAIN's two glide stages
    int phase_ = 0, leaked_ = 0, seqStep_[NLANES] = {-1, -1, -1, -1, -1, -1}, roadFrom_[NLANES] = {-1, -1, -1, -1, -1, -1}, jumpsSeen_[NLANES] = {0, 0, 0, 0, 0, 0};
    uint64_t clock_ = 0, ages_ = 0, lastStepAt_ = 0;
    uint32_t rnd_ = 0xC0FFEEu;

    std::atomic<uint32_t> liveSeq_{0};
    std::atomic<int> liveN_{0}, liveNote_{-1};
    std::atomic<float> liveO_[LIVE_N], liveDb_[LIVE_N], liveW_[LIVE_N], liveFc_[LIVE_FM], liveFm_[LIVE_FM], liveFi_[LIVE_FM], liveFa_[LIVE_FM];
    std::atomic<int> liveK_[LIVE_N], liveNF_{0};
    void publishLive() {
        const Voice* v = nullptr;
        for (const Voice& x : voices_) if (x.sounding && (!v || x.age > v->age)) v = &x;
        liveSeq_.fetch_add(1, std::memory_order_acq_rel);   // (odd: writing)
        int k = 0;
        if (v) {
            const float env = std::max(0.f, v->amp.val);
            float loud = 0;
            // (25a: an FM carrier's level is kept uncut (CutFilter cuts it): here as it sounds, its own tone at J0 of its depths)
            float fmc[MAXS]; int slotOf[SH_N + 1];
            for (int& x : slotOf) x = -1;
            for (int i = 0; i < v->ns; i++) { fmc[i] = v->sfm[i] && v->shg[i] > 0 ? v->scut[i] / v->shg[i] : 1.f; if (v->sharm[i] >= 1 && v->slay[i] == HARM && (slotOf[v->sharm[i]] < 0 || v->sseen[i])) slotOf[v->sharm[i]] = i; }
            for (int i = 0; i < v->ns; i++) loud = std::max(loud, v->samp[i] * fmc[i]);
            for (int i = 0; i < v->nn; i++) loud = std::max(loud, v->namp[i]);
            Voice* w = const_cast<Voice*>(v);
            w->livePeak = std::max(w->livePeak, loud * env);
            const float ref = std::max(1.f, w->livePeak);   // (25a: 0 dB: the fundamental's own level, or the loudest over it: a tone turned down shows lower)
            int nf = 0;
            for (int f = 0; f < v->nfc; f++) {
                const int c = slotOf[v->fmc[f].c];
                if (c < 0) continue;
                const float a = v->samp[c] * env / ref;
                float J = 1;
                for (int q = 0; q < v->fmc[f].k; q++) {
                    const int m = slotOf[v->fmc[f].m[q]];
                    if (m < 0) continue;
                    J *= (float)besselJ(0, v->fmc[f].I[q]);
                    if (a < 1e-3f || nf >= LIVE_FM) continue;
                    liveFc_[nf].store(v->scur[c], std::memory_order_relaxed); liveFm_[nf].store(v->scur[m], std::memory_order_relaxed);
                    liveFi_[nf].store(v->fmc[f].I[q], std::memory_order_relaxed); liveFa_[nf].store(20 * std::log10(a), std::memory_order_relaxed);
                    nf++;
                }
                fmc[c] *= std::fabs(J);
            }
            liveNF_.store(nf, std::memory_order_relaxed);
            auto put = [&](float ratio, float a, int kind, float width) {
                const float g = a * env / ref;
                if (g < 1e-3f || k >= LIVE_N) return;   // (under -60 dB: not drawn)
                liveO_[k].store(std::log2(std::max(1e-3f, ratio)), std::memory_order_relaxed);
                liveDb_[k].store(20 * std::log10(g), std::memory_order_relaxed);
                liveK_[k].store(kind, std::memory_order_relaxed); liveW_[k].store(width, std::memory_order_relaxed);
                k++;
            };
            const double rhz = 440.0 * std::exp2((v->note - 69) / 12.0);
            for (int i = 0; i < v->ns; i++) if (v->sseen[i] || v->sM[i] > 0) put(v->scur[i], v->samp[i] * fmc[i], v->slay[i] | (v->smv[i] ? 4 : 0), 0);
            for (int i = 0; i < v->nn; i++) if (v->nseen[i] || v->nM[i] > 0) {
                const double hz = rhz * v->ncur[i], bw = std::max(1.0, v->nwidth[i] * noiseMaxWidth(hz));
                put(v->ncur[i], v->namp[i], NOISE | (v->nmv[i] ? 4 : 0), (float)std::log2((hz + bw / 2) / std::max(1.0, hz - bw / 2)));
            }
        } else liveNF_.store(0, std::memory_order_relaxed);
        liveN_.store(k, std::memory_order_relaxed);
        liveNote_.store(v ? v->note : -1, std::memory_order_relaxed);
        liveSeq_.fetch_add(1, std::memory_order_release);
    }
    uint32_t rnd() { rnd_ ^= rnd_ << 13; rnd_ ^= rnd_ >> 17; rnd_ ^= rnd_ << 5; return rnd_; }
    double beatsToSamples(double b) const { const double t = bpm.load(); return b * 60.0 / (t > 1 ? t : 120) * sr_; }
    float secs(float s) const { return (float)(std::max((double)s, ENV_MIN_S) * sr_); }
    // 09d (user 12-09: "on Ableton Operator, can you do 0 ms attack?"): an attack has no least time; 0 is instant (the
    // click is the player's choice; the sines start at a zero crossing, the AMP attack's default is 5 ms)
    float secsA(float s) const { return (float)(std::max(0.0, (double)s) * sr_); }

    // a note on (25a, GLIDE as polyphonic portamento): its own voice always; with another key held it slides in from the note
    // before: the nearest of the last chord's notes (notes within STEP_CHORD_S are one chord), from where that one is now
    int startNote(int note, int vel) {
        const float gl = std::max(0.f, std::min((float)GLIDE_MAX_S, glideS.load()));
        if (nCur_ == 0 || clock_ - chordAt_ > STEP_CHORD_S * sr_) {   // a new chord: the last one is what it slides from
            chordAt_ = clock_; nPrev_ = nCur_; nCur_ = 0; legato_ = false;
            for (int i = 0; i < nPrev_; i++) {
                const Voice& v = voices_[curV_[i]];
                prevP_[i] = curN_[i] + (v.sounding && v.note == curN_[i] ? v.gst : 0.f);
            }
            for (const Voice& v : voices_) legato_ |= v.sounding && v.held;
        }
        const int vi = startVoice(note, vel);
        if (gl > 0 && legato_ && nPrev_ > 0) {
            float from = prevP_[0];
            for (int k = 1; k < nPrev_; k++) if (std::fabs(prevP_[k] - note) < std::fabs(from - note)) from = prevP_[k];
            Voice& v = voices_[vi];
            v.gFrom = v.gst = from - note; v.gLen = v.gLeft = gl * sr_;
        }
        if (nCur_ < VOICES) { curN_[nCur_] = note; curV_[nCur_] = vi; nCur_++; }
        return vi;
    }
    void release(Voice& v) { v.held = false; v.amp.off(); v.filt.off(); for (Env& e : v.lenv) e.off(); }
    int startVoice(int note, int vel) {   // (22a: its voice's index)
        Voice* v = nullptr;
        for (Voice& x : voices_) if (x.sounding && x.note == note) { v = &x; break; }       // the same note again
        if (!v) for (Voice& x : voices_) if (!x.sounding) { v = &x; break; }
        if (!v) { for (Voice& x : voices_) if (!x.held && (!v || x.age < v->age)) v = &x; }  // the oldest released
        if (!v) { for (Voice& x : voices_) if (!v || x.age < v->age) v = &x; }               // the oldest
        if (!v->sounding) {
            v->ns = 0; v->nn = 0; v->duckFresh = true; v->livePeak = 0; v->snap = 2;
            v->lay.ok = false;
            v->amp = Env(); v->amp.val = 0;
            v->filt = Env(); v->filt.val = fStart.load();
            v->amp.fresh = true; v->filt.fresh = true;
            for (int l = 0; l < 3; l++) { v->lenv[l] = Env(); v->lenv[l].val = lInit[l].load(); v->lenv[l].fresh = true; }
        }
        v->amp.on(); v->filt.on();
        for (Env& e : v->lenv) e.on();
        v->lastPlan = nullptr; v->wobbled = true; v->dtAcc = 0; v->ctlOdd = false; v->ctlN = 1; v->ctlJump = true;   // (work its targets out again)
        v->held = true; v->sounding = true; v->note = note; v->vel = vel / 127.f; v->velG = v->velGPrev = velGain(v->vel); v->memFresh = true; v->age = ++ages_; v->start = clock_; for (double& t : v->lt) t = 0;
        v->dseed = (uint32_t)(v->age * 2246822519u) ^ 0x5BD1E995u;   // (11a: a new note, a new DRIFT)
        v->gst = v->gFrom = 0; v->gLeft = v->gLen = 0;   // (22a: no slide unless GLIDE gives one)
        const PlayData* pd = play_;
        // one new note (not the same chord) steps every line that is in Seq (agreed 12-04: Seq steps both)
        const bool newStep = clock_ - lastStepAt_ > STEP_CHORD_S * sr_ || (seqStep_[0] < 0 && seqStep_[1] < 0 && seqStep_[2] < 0 && seqStep_[3] < 0 && seqStep_[4] < 0 && seqStep_[5] < 0);
        if (newStep) lastStepAt_ = clock_;
        v->shpDirty = true; v->shpVer = 0;
        for (int l = 0; l < NLANES; l++) {
            Lane& ln = v->lane[l];
            ln.src = DRAG; ln.npath = 0;
            if (!pd) continue;
            const LanePlay& lp = pd->lane[l];
            if (lp.mode == ROADM && lp.nroad >= 1) {
                // its ORDER (agreed 12-08, build 08c): up = first marker to last; down = last to first, each leg its
                // own time still; random = each note from a random marker, on to the last
                const int n = lp.nroad;
                ln.src = ROADM;
                if (lp.order == DOWN) {
                    ln.npath = n;
                    for (int i = 0; i < n; i++) ln.path[i] = lp.road[n - 1 - i];
                    for (int i = 0; i + 1 < n; i++) ln.beats[i] = lp.roadBeats[n - 2 - i];
                } else {
                    int k = 0;
                    if (lp.order == RANDOM && n > 1) { k = (int)(rnd() % n); if (k == roadFrom_[l]) k = (k + 1) % n; }
                    roadFrom_[l] = k;
                    ln.npath = n - k;
                    for (int i = k; i < n; i++) { ln.path[i - k] = lp.road[i]; ln.beats[i - k] = lp.roadBeats[i]; }
                }
            } else if (lp.mode == SEQ && lp.nsteps >= 1) {
                int& st = seqStep_[l];
                const int all = lp.nsteps, n = seqCount(laneLen[l].load(), all);   // (LENGTH: the steps that repeat, st one of them)
                if (st >= n) st = -1;
                if (newStep || st < 0 || lp.order == RANDOM) {   // (Random: every note of a chord its own step, user 12-05)
                    if (lp.order == UP) st = st < 0 ? 0 : (st + 1) % n;
                    else if (lp.order == DOWN) st = st < 0 ? n - 1 : (st + n - 1) % n;
                    else { int s = (int)(rnd() % n); if (n > 1 && s == st) s = (s + 1) % n; st = s; }
                }
                ln.src = SEQ;
                // 21a: OFFSET (the lane's own plus the global, a share of its steps, around): the step it starts from
                const int si = (st + seqStart(laneOff[l].load() + offAll.load(), all)) % all;
                ln.stepA = lp.steps[si].a; ln.stepB = lp.steps[si].b; ln.stepBeats = lp.steps[si].beats;
            }
        }
        return (int)(v - voices_);
    }
    // 25a, VELOCITY: LEVEL's gain; how much of an amount a key's velocity leaves (FILTER ENV, FM; below 0 turned over)
    float velGain(float vel) const { const float a = std::max(0.f, std::min(1.f, velLevel.load())); return 1 - a + a * vel; }
    void stopNote(int note) {
        for (Voice& v : voices_) if (v.held && v.note == note) release(v);
    }

    // 21a: a lane's CURVE on its way from one point to the next (25a, user 12-25: "why not on Drag": Drag too, playedAt): the
    // place p between two points k .. k + 1 eased by the curve, in the way's direction (going down: mirrored)
    float curved(float p, int l, bool down) const {
        const float c = curveS_[l];
        if (c == 0) return p;
        const float k = std::floor(p), t = p - k;
        if (t <= 0) return p;
        return k + (down ? 1.f - curveT(1.f - t, c) : curveT(t, c));
    }
    float positionOf(const Voice& v, int l) const {
        const Lane& ln = v.lane[l];
        if (ln.src == ROADM) {
            if (ln.npath == 1) return ln.path[0];
            double e = v.lt[l];
            for (int i = 0; i + 1 < ln.npath; i++) {
                const double leg = beatsToSamples(ln.beats[i]);
                if (e < leg) return curved(ln.path[i] + (ln.path[i + 1] - ln.path[i]) * (float)(e / leg), l, ln.path[i + 1] < ln.path[i]);
                e -= leg;
            }
            return ln.path[ln.npath - 1];
        }
        if (ln.src == SEQ) {
            if (ln.stepB < 0) return ln.stepA;
            const double leg = beatsToSamples(ln.stepBeats);
            const double f = std::min(1.0, v.lt[l] / leg);
            return curved(ln.stepA + (ln.stepB - ln.stepA) * (float)f, l, ln.stepB < ln.stepA);
        }
        return curS_[l];
    }

    // 25a: where a lane plays from its own place: a Drag place eased by the lane's CURVE, then the PAD's push
    float playedAt(float own, int l, bool drag, int* wrap = nullptr) const { return pushed(drag ? curved(own, l, false) : own, l, wrap); }
    void control() {
        std::atomic<float>* cur[NLANES] = {&cursor, &mcursor, &acursor, &scursor[0], &scursor[1], &scursor[2]};
        std::atomic<int>* jumps[NLANES] = {&cursorJumps, &mcursorJumps, &acursorJumps, &scursorJumps[0], &scursorJumps[1], &scursorJumps[2]};
        for (int l = 0; l < NLANES; l++) {
            const int j = jumps[l]->load();
            if (j != jumpsSeen_[l]) { jumpsSeen_[l] = j; curS_[l] = cur[l]->load(); }   // a commit: straight there (a glide
            // from the old place would sweep through the line in 5 ms: a click)
            curS_[l] += (cur[l]->load() - curS_[l]) * kSmooth_;   // the dragged cursor glides
            const float pt = push[l].load();   // (24b) the PAD's push glides as it does, and lands exactly (0: as without the PAD)
            pushS_[l] += (pt - pushS_[l]) * kSmooth_;
            if (std::fabs(pt - pushS_[l]) < 1e-5f) pushS_[l] = pt;
        }
        rate_ = std::max((float)RATE_LO, std::min((float)RATE_HI, laneRate.load()));
        {   const float c = std::max(-1.f, std::min(1.f, rvCurve.load()));
            if (c != rvCurveS_) { rvCurveS_ = c; shapeVersion_++; } }
        {   // 21a: the lanes' CURVE (REVOICE's is rvCurve) times CURVE AMT, their RATE times RATE; MUTE; play pressed
            const float amt = std::max(-1.f, std::min(1.f, curveAmt.load()));
            for (int l = 0; l < NLANES; l++) {
                const float c = l == REVOICE + 3 ? rvCurveS_ : std::max(-1.f, std::min(1.f, laneCurve[l].load()));
                curveS_[l] = std::max(-1.f, std::min(1.f, c * amt));
                rateS_[l] = rate_ * std::max((float)RATE_LO, std::min((float)RATE_HI, laneRateL[l].load()));
            }
            const int m = muteBits.load() & ~1;
            if (m != muteS_) { muteS_ = m; shapeVersion_++; }
            for (int l = 0; l < NLANES; l++) {   // 22a: RANGE (TIMBRE: none)
                rngLo_[l] = rangeLo[l].load(); rngHi_[l] = rangeHi[l].load(); rngLoS_[l] = rangeLoS[l].load(); rngHiS_[l] = rangeHiS[l].load();
                rngOn_[l] = l != 0 && (rngLo_[l] > (float)CUT_LO_OFF || rngHi_[l] < (float)CUT_HI_OFF);
            }
            const int r = restarts.load();
            if (r != restartsSeen_) { restartsSeen_ = r; for (int& x : seqStep_) x = -1; for (int& x : roadFrom_) x = -1; }
        }
        const double dt = BLOCK / sr_;
        fmCut_.set(cutLo[HARM].load(), cutLoS[HARM].load(), cutHi[HARM].load(), cutHiS[HARM].load());
        {   // 25a: MEMORY: its time is a fall of 60 dB
            const double T = memS.load();
            memOn_ = T >= MEM_MIN; memK_ = T > MEM_HOLD ? 0.f : (float)(std::log(1000.0) / std::max(MEM_MIN, T));
        }
        moveAmt_ = std::max(0.f, std::min(2.f, moveAmount.load()));
        {   // 12h: PITCH glides like the levels and lands exactly
            const float pt = std::max((float)-PITCH_MAX, std::min((float)PITCH_MAX, pitchSt.load()));
            pitchS_ += (pt - pitchS_) * kSmooth_;
            if (std::fabs(pt - pitchS_) < 1e-4f) pitchS_ = pt;
        }
        {   // (11a) WIDTH glides like the levels; it lands exactly (0: the mono path again)
            const float w = std::max(0.f, std::min(1.f, width.load()));
            widthS_ += (w - widthS_) * kSmooth_;
            if (std::fabs(w - widthS_) < 1e-4f) widthS_ = w;
        }
        spd_ = (float)GLUE_TURN / std::max((float)SPEED_LO, std::min((float)SPEED_HI, speedS.load()));
        { const double t = bpm.load(); beats_ += dt * (t > 1 ? t : 120) / 60; aBeats_ += dt * (t > 1 ? t : 120) / 60 * spd_; }
        for (int i = 0; i < 4; i++) { const double a = 2 * kPi * (beats_ / (4.0 * SWELLS[i]) - std::floor(beats_ / (4.0 * SWELLS[i]))); swCos_[i] = (float)std::cos(a); swSin_[i] = (float)std::sin(a); }
        for (int i = 0; i < 4; i++) { const double a = 2 * kPi * (aBeats_ / (4.0 * SWELLS[i]) - std::floor(aBeats_ / (4.0 * SWELLS[i]))); aswCos_[i] = (float)std::cos(a); aswSin_[i] = (float)std::sin(a); }
        {   // the tone settings: any change and every voice works its targets out again
            const float sig[TONE_NSIG] = {inhDb.load(), noiseDb.load(), harmDb.load(), stretchSt.load(), followInh.load(), followNoise.load(),
                                   anchorHz.load(), filterOct.load(), filterRes.load(), moveAmt_, eqFollow.load(), filterSlope.load(),
                                   cutLo[0].load(), cutLo[1].load(), cutLo[2].load(), cutHi[0].load(), cutHi[1].load(), cutHi[2].load(),
                                   cutLoS[0].load(), cutLoS[1].load(), cutLoS[2].load(), cutHiS[0].load(), cutHiS[1].load(), cutHiS[2].load(),
                                   driftCt.load(), hpOct.load(), hpSlope.load(), syncAmt.load(), shimmerCt.load(),
                                   pitchS_, (float)keyRoot.load(), (float)scaleIdx.load(), fmAmt.load(), vowAmt.load(),
                                   velFmAmt.load(), memS.load(), (float)fundMute.load(),
                                   rngLo_[0], rngLo_[1], rngLo_[2], rngLo_[3], rngLo_[4], rngLo_[5], rngHi_[0], rngHi_[1], rngHi_[2], rngHi_[3], rngHi_[4], rngHi_[5],
                                   rngLoS_[0], rngLoS_[1], rngLoS_[2], rngLoS_[3], rngLoS_[4], rngLoS_[5], rngHiS_[0], rngHiS_[1], rngHiS_[2], rngHiS_[3], rngHiS_[4], rngHiS_[5]};
            // (SPEED needs no entry: a moving tone is worked out every block anyway)
            bool same = true;
            for (int i = 0; i < TONE_NSIG; i++) if (sig[i] != toneSig_[i]) { same = false; toneSig_[i] = sig[i]; }
            if (eqVersion_ != seenEq_ || planVersion_ != seenPlan_) { same = false; seenEq_ = eqVersion_; seenPlan_ = planVersion_; }
            if (!same) toneVersion_++;
        }
        EnvP& fp = fp_;
        fp.a = secsA(fA.load()); fp.d = secs(fD.load()); fp.r = secs(fR.load());
        fp.init = fStart.load(); fp.peak = fPeak.load(); fp.sus = fHold.load(); fp.end = fEnd.load();
        fp.ca = fCa.load(); fp.cd = fCd.load(); fp.cr = fCr.load();
        kHoldB_ = (float)(1 - std::exp(-BLOCK / (SMOOTH_S * sr_)));
        EnvP* lp = lp_;
        auto g01 = [](float x) { return std::max(0.f, std::min(1.f, x)); };
        for (int l = 0; l < 3; l++) {
            lp[l].a = secs(lA[l].load()); lp[l].d = secs(lD[l].load()); lp[l].r = secs(lR[l].load());
            lp[l].init = g01(lInit[l].load()); lp[l].peak = g01(lPeak[l].load()); lp[l].sus = g01(lSus[l].load());
            lp[l].end = g01(lEnd[l].load()); lp[l].ca = lCa[l].load(); lp[l].cd = lCd[l].load(); lp[l].cr = lCr[l].load();
            if (lA[l].load() <= 0) lp[l].init = lp[l].peak;   // (08b) a 0 ms attack is a jump (the master's attack keeps it
                                                              // click-free), not ENV_MIN_S: the default leaves the sound as it was
        }
        gphAll_ += dt / GLUE_TURN * spd_;   // (12c)
        for (int vi = 0; vi < VOICES; vi++) voiceControl(vi, dt, (float)BLOCK);
        const Voice* nv = nullptr;
        for (const Voice& x : voices_) if (x.sounding && (!nv || x.age > nv->age)) nv = &x;
        for (int l = 0; l < NLANES; l++) {   // (24b) the PAD's bars
            const int n = laneN(l);
            if (nv) ownS_[l] = nv->own[l]; else if (!play_ || play_->lane[l].mode == DRAG) ownS_[l] = curS_[l];
            const float own = n > 1 ? std::max(0.f, std::min(1.f, ownS_[l] / (n - 1))) : 0.f;
            int wrap = 0;
            const bool drag = nv ? nv->lane[l].src == DRAG : (!play_ || play_->lane[l].mode == DRAG);
            ownPos[l] = own; outPos[l] = n > 1 ? std::max(0.f, std::min(1.f, shownAt(playedAt(ownS_[l], l, drag, &wrap), l) / (n - 1))) : own;
            wrapPos[l] = wrap;
        }
    }
    // (24b) how many points lane l has here; where the PAD's push puts a place on it (it stops at the lane's ends)
    int laneN(int l) const {
        if (l == 0) return line_ ? line_->n : 1;
        if (l < 3) { const MoveLineData* m = l == 1 ? mline_ : aline_; return m ? m->n : 1; }
        return shape_ && !shape_->line[l - 3].empty() ? (int)shape_->line[l - 3].size() : 1;
    }
    // 25a (user 12-25: the PAD's Stop / Loop): with Loop a lane is a closed ring: past its last point it glides on into the first
    // (the closing way is n - 1 .. n), once the lane has that way (Brain::setLoop)
    bool ringOn(int l) const {
        if (!padLoop.load()) return false;
        if (l == 0) return line_ && line_->n > 1 && (int)line_->segs.size() == line_->n;
        if (l < 3) { const MoveLineData* m = l == 1 ? mline_ : aline_; return m && m->n > 1 && m->nsegs == m->n; }
        return laneN(l) > 1;
    }
    float pushed(float p, int l, int* wrap = nullptr) const {
        if (pushS_[l] == 0) return p;
        const int n = laneN(l);
        if (ringOn(l)) {
            float q = p + pushS_[l] * n;
            const float k = std::floor(q / n);
            q -= k * n;
            if (q >= n || q < 0) q = 0;   // (a rounding at the seam)
            if (wrap) *wrap = k > 0 ? 1 : k < 0 ? -1 : 0;
            return q;
        }
        const float top = (float)std::max(0, n - 1);
        return std::max(0.f, std::min(top, p + pushS_[l] * top));
    }
    // a place as the displays draw it: on the closing way it runs back along the lane from its end to its start
    float shownAt(float p, int l) const { const float top = (float)(laneN(l) - 1); return p <= top ? p : top * std::max(0.f, 1 - (p - top)); }
    // one voice's control block (stepN samples on: BLOCK; 22a: 0 for a note that starts inside a block, worked out at
    // once so it sounds from its first sample, user 12-21 "make it a true instant start")
    void voiceControl(int vi, double dt, float stepN) {
        const PreviewData* pv = preview_;
        const MovePreviewData* mv = mpreview_;
        const MovePreviewData* av = apreview_;
        const EnvP& fp = fp_;
        const EnvP* lp = lp_;
        const float kHoldB = kHoldB_;
        Voice& v = voices_[vi];
        voiceOn[vi] = v.sounding ? 1 : 0;
        if (!v.sounding) return;
        if (v.gLeft > 0) {   // 22a: GLIDE, even in semitones over its time
            v.gLeft = std::max(0.0, v.gLeft - stepN);
            v.gst = v.gLen > 0 ? (float)(v.gFrom * (v.gLeft / v.gLen)) : 0.f;
            v.wobbled = true;   // (its targets worked out again each block while it slides)
        }
        v.filt.step(stepN, fp, kHoldB);   // the filter envelope: octaves from the cutoff
        v.velG += (velGain(v.vel) - v.velG) * (stepN > 0 ? kSmooth_ : 0.f);   // (25a: LEVEL turned while the note sounds glides)
        v.velFm = velShare(velFmAmt.load(), v.vel);
        for (int l = 0; l < 3; l++) v.lg[l] = v.lenv[l].step(stepN, lp[l], kHoldB);   // the layer envelopes
        {   // the note's shared motion (glue): one curve for pitch, one for level, its own place per note
            // 12c (user 12-12): SYNC past TOGETHER_MAX pulls the notes onto one shared timing: lock 0 at 70 %, 1 at 100 %;
            // the note's place on the swells shrinks to 0 and its shared curve becomes the song's
            const float lock = std::max(0.f, std::min(1.f, (syncAmt.load() - (float)TOGETHER_MAX) / (float)(SYNC_MAX - TOGETHER_MAX)));
            v.gph += dt / GLUE_TURN * spd_;
            const uint32_t sd = (uint32_t)(v.age * 2654435761u) | 1u;
            v.np.o = (float)((1 - lock) * hash01(sd, 91)); v.np.c = (float)std::cos(2 * kPi * v.np.o); v.np.s = (float)std::sin(2 * kPi * v.np.o);
            const float nc = noteFree ? v.np.c : 1.f, ns = noteFree ? v.np.s : 0.f;
            vOff_ = noteFree ? v.np.o : 0.0;
            for (int i = 0; i < 4; i++) {
                vswC_[i] = swCos_[i] * nc - swSin_[i] * ns; vswS_[i] = swSin_[i] * nc + swCos_[i] * ns;
                vaswC_[i] = aswCos_[i] * nc - aswSin_[i] * ns; vaswS_[i] = aswSin_[i] * nc + aswCos_[i] * ns;
            }
            const float sw = (float)SWELL_LO + (1 - (float)SWELL_LO) * (0.5f - 0.5f * vswC_[GLUE_SWELL]);
            float gc = curveAt(sd, v.gph), gd = curveAt(sd * 2246822519u + 1, v.gph);
            if (lock > 0) { gc += (curveAt(0x5A5Cu, gphAll_) - gc) * lock; gd += (curveAt(0x5A5Du, gphAll_) - gd) * lock; }
            v.gC = gc * sw; v.gD = gd * sw;
        }
        const ShapePreview* sp = spreview_;
        const bool shaping = pv || mv || av || sp;
        for (int l = 0; l < NLANES; l++) { v.own[l] = shaping ? curS_[l] : positionOf(v, l); v.pos[l] = shaping ? curS_[l] : playedAt(v.own[l], l, v.lane[l].src == DRAG); }   // (24b: a held tool is heard at the cursor, where it lands: no push)
        for (int l = 0; l < NLANES; l++) v.lt[l] += stepN * rateS_[l];   // (15d: RATE moves the lanes' clocks; changing it mid-note keeps the place; 21a: each lane its own)
        shapeVoice(v, sp);
        const Plan* plan = nullptr;
        float t = 0;
        int ti = 0;   // (10a) the TIMBRE point where the sound's way starts (a sound preview: 0 = its base, 1 = its target)
        if (pv) { plan = &pv->plan; t = previewT.load(); }
        else if (line_ && !line_->segs.empty()) segOf(line_->n, (int)line_->segs.size(), v.pos[0], t, [&](int s) { plan = &line_->segs[s]; ti = s; });
        // the movement lines, played on the way's two TIMBRE points (10a, pulls.h)
        auto moveOf = [&](const MoveLineData* prev, const MoveLineData* line, const MoveLineData* inPv, float pos, float& mt) {
            MovePair r;
            const MoveLineData* L = prev ? prev : (inPv && !inPv->segs.empty() ? inPv : line);
            if (!L || L->base.empty()) return r;
            int ms = 0;
            if (prev) mt = previewT.load();
            else segOf(L->n, L->nsegs, pos, mt, [&](int s) { ms = s; });
            r.a = {L->at(ti, ms), L->baseAt(ms)}; r.b = {L->at(ti + 1 < L->nt ? ti + 1 : 0, ms), L->baseAt(ms)};   // (25a: a ring's way back to the first point)
            return r;
        };
        float mt = 0, at = 0;
        // 21a: a muted PITCH MOD / AMP: no movement (its place still runs on)
        const MovePair mplan = (muteS_ >> 1 & 1) ? MovePair() : moveOf(mv, mline_, pv ? &pv->m : nullptr, v.pos[1], mt);
        const MovePair aplan = (muteS_ >> 2 & 1) ? MovePair() : moveOf(av, aline_, pv ? &pv->a : nullptr, v.pos[2], at);
        voicePos[vi] = shownAt(v.pos[0], 0); voiceMPos[vi] = shownAt(v.pos[1], 1); voiceAPos[vi] = shownAt(v.pos[2], 2);
        for (int l = 0; l < NSHAPE; l++) voiceSPos[l][vi] = shownAt(v.pos[3 + l], 3 + l);
        if (plan) target(v, *plan, t, mplan, mt, aplan, at, dt);
        else { for (int i = 0; i < v.ns; i++) v.sampT[i] = 0; for (int i = 0; i < v.nn; i++) v.nampT[i] = 0; v.lastPlan = nullptr; }
        smooth(v);
    }
    // 12h: the SHAPE tables where this note is on the three SHAPE lines (a held SHAPE pull: its target on its line)
    void shapeVoice(Voice& v, const ShapePreview* sp) {
        const ShapeLines* S = shape_;
        if (v.shpVer == shapeVersion_ && v.shpPos[0] == v.pos[3] && v.shpPos[1] == v.pos[4] && v.shpPos[2] == v.pos[5]) return;
        if (v.shpVer != shapeVersion_) v.rvFresh = true;
        v.shpVer = shapeVersion_;
        for (int l = 0; l < NSHAPE; l++) {
            float& p = v.pos[3 + l];
            v.shpPos[l] = p;
            if (sp && sp->line == l) { v.shp[l] = sp->t; if (l == REVOICE) { v.rvB = sp->t; v.rvT = 0; } }
            else if (!S || S->line[l].empty() || (muteS_ >> (3 + l) & 1)) { v.shp[l] = ShapeTable(); if (l == REVOICE) { v.rvB = v.shp[l]; v.rvT = 0; } }   // (21a: muted: as no line)
            else if (l == REVOICE) {   // (its two points: each end snapped on its own)
                const int n = (int)S->line[l].size();
                const bool ring = ringOn(3 + l);
                p = std::max(0.f, std::min(p, (float)(ring ? n : n - 1)));
                const int a = std::min(n - 1, (int)p), b = a + 1 < n ? a + 1 : (ring ? 0 : n - 1);
                if (a != v.rvA) { v.rvA = a; v.rvFresh = true; }
                v.shp[l] = S->line[l][a]; v.rvB = S->line[l][b]; v.rvT = p - a;   // (15d: CURVE; 21a: positionOf curves every lane's way)
            } else shapeAt(S->line[l], p, v.shp[l], ringOn(3 + l));
            v.shpAny[l] = !zeroTable(v.shp[l]) || (l == REVOICE && !zeroTable(v.rvB));
        }
        v.shpDirty = true;
    }
    template <typename F> static void segOf(int n, int nsegs, float& p, float& t, F use) {
        p = std::max(0.f, std::min(p, (float)(n > 1 && nsegs == n ? n : n - 1)));   // (25a: a ring's closing way)
        int seg = (int)std::floor(p);
        if (seg > nsegs - 1) seg = nsegs - 1;
        if (n > 1 && p <= (float)(n - 1) && seg > n - 2) seg = n - 2;   // (on the last point itself: the way into it, as without the ring)
        t = n == 1 ? 0 : std::min(1.f, std::max(0.f, p - seg));
        use(seg);
    }

    // a tone's entry (10a: in its timbre's row, else in the line's base)
    static const MEntry* findE(const MoveSrc& s, uint32_t id) {
        const MEntry* m = s.over && !s.over->e.empty() ? findMove(*s.over, id) : nullptr;
        return !m && s.base && !s.base->e.empty() ? findMove(*s.base, id) : m;
    }
    static bool movesE(const MEntry& m) { return m.cA > 0 || m.cB > 0 || m.dA > 0 || m.dB > 0; }
    static bool sameE(const MEntry* a, const MEntry* b) { return a && b && std::memcmp(a, b, sizeof(MEntry)) == 0; }
    // one curve of tone x: between its entries at the TIMBRE way's two points (a, b; none: still there), running on m's seed
    static void setCurve(Lay::Curve& C, int x, const MEntry* a, const MEntry* b, const MEntry* m, int w, bool both) {
        C.a[x] = a; C.b[x] = b; C.x[x] = m; C.w[x] = (uint8_t)w; C.both[x] = both;
        C.at[x] = -1e300; C.co[x] = 1; C.so[x] = 0; C.si[x] = 0; C.c0[x] = C.dc[x] = C.d0[x] = C.dd[x] = 0;
        if (!m) return;
        C.co[x] = m->co; C.so[x] = m->so; C.si[x] = m->si;   // (the swell's own offset)
    }
    // 10a: which curves move tone x. A tone that sits on both TIMBRE points of the way may move differently on them (a
    // stand-in on one): the same on both, as one; one side still or both on one curve, one curve whose depth and turn
    // glide along the way; two different curves, both, each by its share (as a glide between two paired tones). (Each
    // end's movement comes from its own TIMBRE point: A's from the way's start, B's from its end)
    static void moveOfTone(Lay& T, int x) {
        const Entry& en = *T.e[x];
        for (int k = 0; k < 2; k++) {   // VIBRATO, AMP
            const MoveSrc& A = k ? T.aa : T.ma; const MoveSrc& B = k ? T.ab : T.mb;
            Lay::Curve* C = k ? T.dri : T.wob;
            const MEntry *a = nullptr, *b = nullptr;
            int two = 0;   // 0: one curve all the way (a), 1: one that glides from a to b, 2: both, each by its share
            if (en.idA && en.idB && en.idA != en.idB) { a = findE(A, en.idA); b = findE(B, en.idB); two = 2; }
            else if (en.idA && en.idB) {
                a = findE(A, en.idA);
                if (!(A == B) && B.any()) { b = findE(B, en.idA); two = sameE(a, b) || (!a && !b) ? 0 : 1; }
                if (two && k) two = 2;   // (an AMP drift has no place of its own to keep: each by its share is exact)
                if (two && !k && a && b && movesE(*a) && movesE(*b) && (a->seed != b->seed || a->swell != b->swell)) two = 2;
            } else if (en.idA) a = findE(A, en.idA);
            else a = findE(B, en.idB);
            if (two == 0) setCurve(C[0], x, a, a, a, 0, true);
            else if (two == 1) { const bool ma = a && movesE(*a), mb = b && movesE(*b); setCurve(C[0], x, a, b, ma || !b ? a : b, 0, ma && mb); }
            else setCurve(C[0], x, a, a, a, 1, true);
            if (two == 2) setCurve(C[1], x, b, b, b, 2, true); else setCurve(C[1], x, nullptr, nullptr, nullptr, 0, true);
            if (two == 2) (k ? T.dtwo : T.two) = true;
        }
    }
    // the movement's depths and rates where the lines stand (t: the TIMBRE way, mt, at: the movement lines' ways). With only t
    // moved (tOnly): only the curves that change along the TIMBRE way
    static void moveRates(Lay& T, float t, float mt, float at, bool tOnly) {
        if (!tOnly) T.nt = 0;
        auto wobbleOf = [&](Lay::Curve& C, int x) {
            const MEntry *a = C.a[x], *b = C.b[x], *m = C.x[x];
            C.c[x] = C.d[x] = 0; C.inv[x] = 0;
            const float w = C.w[x] == 0 ? 1.f : C.w[x] == 1 ? 1 - t : t;
            if (!m || w <= 0) return;
            float cA, cB, dA, dB, tA = m->tA, tB = m->tB;
            if (a == b) { cA = a->cA; cB = a->cB; dA = a->dA; dB = a->dB; }
            else {
                auto L = [&](float MEntry::*f) { const float u = a ? a->*f : 0.f; return u + ((b ? b->*f : 0.f) - u) * t; };
                cA = L(&MEntry::cA); cB = L(&MEntry::cB); dA = L(&MEntry::dA); dB = L(&MEntry::dB);
                if (C.both[x]) { tA = a->tA * std::pow(b->tA / a->tA, t); tB = a->tB * std::pow(b->tB / a->tB, t); }
            }
            const float rc = cA + (cB - cA) * mt, rd = dA + (dB - dA) * mt;
            if (rc <= 0 && rd <= 0) return;
            const float turn = tA == tB ? tA : tA * std::pow(tB / tA, mt);
            C.c[x] = rc * w; C.d[x] = rd * w; C.inv[x] = (double)w / std::max(0.01f, turn);
        };
        auto driftOf = [&](Lay::Curve& D, int x) {
            const MEntry* m = D.x[x];
            D.c[x] = D.d[x] = 0;
            const float w = D.w[x] == 0 ? 1.f : D.w[x] == 1 ? 1 - t : t;
            if (!m || w <= 0) return;
            D.d[x] = std::max(0.f, m->dA + (m->dB - m->dA) * at) * w; D.c[x] = std::max(0.f, m->d2A + (m->d2B - m->d2A) * at) * w;
        };
        if (tOnly) for (int i = 0; i < T.nt; i++) { const int x = T.tdep[i] >> 2, q = T.tdep[i] & 1; if (T.tdep[i] & 2) driftOf(T.dri[q], x); else wobbleOf(T.wob[q], x); }
        else for (int q = 0; q < 2; q++) for (int x = 0; x < T.n; x++) {
            Lay::Curve& C = T.wob[q]; Lay::Curve& D = T.dri[q];
            wobbleOf(C, x); driftOf(D, x);
            if (C.x[x] && (C.w[x] || C.a[x] != C.b[x])) T.tdep[T.nt++] = x << 2 | q;
            if (D.x[x] && D.w[x]) T.tdep[T.nt++] = x << 2 | 2 | q;
        }
        if (tOnly && !T.nt) return;
        T.wOn = T.dOn = false;
        for (int q = 0; q < 2; q++) {
            Lay::Curve& C = T.wob[q]; Lay::Curve& D = T.dri[q];
            C.nfree = D.nfree = 0; T.n2[q] = 0;
            for (int x = 0; x < T.n; x++) {
                if (C.inv[x] > 0) { T.wOn = true; if (C.si[x] == 4) C.fr[C.nfree++] = x; }
                if (D.d[x] > 0) { T.dOn = true; if (D.si[x] == 4) D.fr[D.nfree++] = x; }
                if (D.c[x] > 0) { T.dOn = true; T.d2[q][T.n2[q]++] = x; }
            }
        }
    }
    // every tone's wobble (cents, dB) this block, its place on the curves moved on by its own time dt; true when anything moves.
    // The same numbers as curveAt and the swell's cosine: the curves' random points are drawn only when a tone passes into
    // a new unit, and the swell's cosine comes from the four swells' phases (worked out once a block) turned by the tone's own offset.
    // Glue (05a): g of the motion is the note's shared motion (v.gC, v.gD: the same for every tone), 1 - g the tone's own.
    // AMP drift (08a): the tone's loudness dips by up to its depth while its slow swell is high: quiet, then loud. 10b (user
    // 12-10): MOVE scales it like VIBRATO, SPEED its rate (its own beat clock, aBeats_); SYNC's shared part runs at the drift's
    // own rate, all of the note's tones at one timing. 09a: a second drift, at its own rate, glued like the first
    static float swellOf(const float* C, const float* S, int si, float co, float so) {   // cos(a shared swell + the tone's own offset)
        const float c = si == 0 ? C[0] : si == 1 ? C[1] : si == 2 ? C[2] : C[3], s = si == 0 ? S[0] : si == 1 ? S[1] : si == 2 ? S[2] : S[3];
        return c * co - s * so;
    }
    bool moveTones(Voice& v, float t, float g, const double* dt, float* wc, float* wd, float* wa) const {
        Lay& T = v.lay;
        const int n = T.n;
        const float a = moveAmt_;
        for (int x = 0; x < n; x++) wc[x] = wd[x] = wa[x] = 0;
        float cs[Lay::N], sh[Lay::N], f[Lay::N];
        if (T.wOn) {
            double ph[2][Lay::N], fl[Lay::N];
            for (int x = 0; x < n; x++) ph[0][x] = ph[1][x] = T.l[x] == NOISE ? v.nph[T.s[x]] : v.sph[T.s[x]];
            const float gC = g * v.gC, gD = g * v.gD, own = 1 - g;
            float vc[4], vs[4];
            for (int i = 0; i < 4; i++) { vc[i] = vswC_[i]; vs[i] = vswS_[i]; }
            for (int q = 0; q < (T.two ? 2 : 1); q++) {
                Lay::Curve& C = T.wob[q];
                double* P = ph[q];
                for (int x = 0; x < n; x++) { P[x] += dt[x] * C.inv[x] * spd_; fl[x] = std::floor(P[x]); f[x] = (float)(P[x] - fl[x]); }
                for (int x = 0; x < n; x++) if (fl[x] != C.at[x] && C.inv[x] > 0) {
                    const int64_t u = (int64_t)fl[x];
                    const uint32_t s1 = C.x[x]->seed, s2 = s1 * 2246822519u + 1;
                    auto rnd = [](uint32_t sd, int64_t i) { return (float)(hash01(sd, (uint32_t)(i * 2654435761u)) * 2 - 1); };
                    C.c0[x] = rnd(s1, u); C.dc[x] = rnd(s1, u + 1) - C.c0[x]; C.d0[x] = rnd(s2, u); C.dd[x] = rnd(s2, u + 1) - C.d0[x];
                    C.at[x] = fl[x];
                }
                for (int x = 0; x < n; x++) cs[x] = swellOf(vc, vs, C.si[x], C.co[x], C.so[x]);   // (12c: the note's own place in vc, vs)
                for (int i = 0; i < C.nfree; i++) { const int x = C.fr[i]; cs[x] = kCosT(beats_ / (4.0 * C.x[x]->swell) + hash01(C.x[x]->seed, 77) + vOff_); }
                for (int x = 0; x < n; x++) {
                    const float sw = (float)SWELL_LO + (1 - (float)SWELL_LO) * (0.5f - 0.5f * cs[x]), sm = f[x] * f[x] * (3 - 2 * f[x]);
                    wc[x] += (own * (C.c0[x] + C.dc[x] * sm) * sw + gC) * C.c[x] * a;
                    wd[x] += (own * (C.d0[x] + C.dd[x] * sm) * sw + gD) * C.d[x] * a;
                }
            }
            const bool second = T.two && t >= 0.5f;
            for (int x = 0; x < n; x++) {
                const double p = second && T.wob[0].w[x] ? ph[1][x] : ph[0][x];   // (w: a tone with two curves)
                if (T.l[x] == NOISE) v.nph[T.s[x]] = p; else v.sph[T.s[x]] = p;
            }
        }
        if (T.dOn) {
            float vc[4], vs[4], sha[5] = {0, 0, 0, 0, 0};
            for (int i = 0; i < 4; i++) { vc[i] = vaswC_[i]; vs[i] = vaswS_[i]; if (g > 0) sha[i] = aswCos_[i] * v.np.c - aswSin_[i] * v.np.s; }
            for (int q = 0; q < (T.dtwo ? 2 : 1); q++) {
                Lay::Curve& D = T.dri[q];
                for (int x = 0; x < n; x++) {
                    cs[x] = swellOf(vc, vs, D.si[x], D.co[x], D.so[x]);
                    sh[x] = D.si[x] == 0 ? sha[0] : D.si[x] == 1 ? sha[1] : D.si[x] == 2 ? sha[2] : sha[3];
                }
                for (int i = 0; i < D.nfree; i++) {
                    const int x = D.fr[i];
                    const double u = aBeats_ / (4.0 * std::max(0.01f, D.x[x]->swell));
                    cs[x] = kCosT(u + hash01(D.x[x]->seed, 77) + vOff_); sh[x] = g > 0 ? kCosT(u + v.np.o) : 0.f;
                }
                for (int x = 0; x < n; x++) wa[x] -= D.d[x] * (0.5f + 0.5f * ((1 - g) * cs[x] + g * sh[x])) * a;
                for (int i = 0; i < T.n2[q]; i++) {
                    const int x = T.d2[q][i];
                    const double u2 = aBeats_ / (4.0 * std::max(0.01f, D.x[x]->swell2));
                    const float c2 = kCosT(u2 + (double)D.x[x]->off2 + vOff_), s2 = g > 0 ? kCosT(u2 + v.np.o) : 0.f;
                    wa[x] -= D.c[x] * (0.5f + 0.5f * ((1 - g) * c2 + g * s2)) * a;
                }
            }
        }
        return (T.wOn && a > 0) || T.dOn;
    }

    // the plans at t -> the voice's oscillators' targets
    void target(Voice& v, const Plan& p, float t, const MovePair& mp, float mt, const MovePair& ap, float at, double dt) {
        // 12h: PITCH moves the whole note (the tones, the filter and the EQ as a note played there); the oscillators'
        // ratios stay measured from the key played (refHz_), so a PITCH change reaches them as a ratio change and glides
        refHz_ = 440.0 * std::pow(2.0, (v.note - 69) / 12.0);
        const double noteHz = refHz_ * std::exp2((pitchS_ + v.gst) / 12.0);   // (22a: and GLIDE's offset)
        // the layers' own base frequency: the harmonics follow the note; the inharmonic and the noise layer follow it by
        // their FOLLOW amount, leaning toward the anchor (on a log scale)
        const double anc = std::max(8.f, anchorHz.load());
        const float fI = std::max(0.f, std::min(1.f, followInh.load())), fN = std::max(0.f, std::min(1.f, followNoise.load()));
        double base[3];
        base[HARM] = noteHz;
        base[INH] = anc * std::pow(noteHz / anc, (double)fI);
        base[NOISE] = anc * std::pow(noteHz / anc, (double)fN);
        float off[3];   // octaves from the note (the EQ is measured from the note)
        for (int l = 0; l < 3; l++) off[l] = (float)std::log2(base[l] / noteHz);
        const float fRes = std::max(0.f, std::min(1.f, filterRes.load()));
        // EQ FOLLOW (05a): the curve and the filter slide with the note by eqFollow; the rest of the way they stay where
        // they sit for the anchor note
        const float eqShift = (1 - std::max(0.f, std::min(1.f, eqFollow.load()))) * (float)std::log2(noteHz / anc);
        const float fOct = filterOct.load();
        const bool filterOn = fOct < (float)FILTER_OFF - 1e-3f;
        const float fc = fOct + v.filt.val * velShare(velFenv.load(), v.vel);   // (25a: VELOCITY's FILTER ENV)
        // reuse (CPU, build 04f): nothing moved since last block (the same plans at the same places, the same settings,
        // the filter envelope settled, no tone wobbling): last block's targets stand
        const bool shape = v.lastPlan == &p && v.lastMPlan == mp.a.over && v.lastMPlanB == mp.b.over && v.lastMBase == mp.a.base &&
                           v.lastAPlan == ap.a.over && v.lastAPlanB == ap.b.over && v.lastABase == ap.a.base && v.lastTone == toneVersion_ && !v.shpDirty;
        const bool same = shape && v.lastT == t && v.lastMT == mt && v.lastAT == at && (!filterOn || v.lastFc == fc);
        const bool still = !v.wobbled && same;
        // CPU (08c): a voice that only wobbles works its targets out every other block (a wobble's turn is 50 ms or more,
        // a block 0.7 ms; its ratios and levels still glide every block). 12a (user 12-12, "go"): also a voice whose places
        // glide (a road or a POS dial moving t, mt, at; the filter envelope moving fc), as long as the last worked-out
        // step was a glide, not a jump (CTL_JUMP_*: a step carried on for one more block would overshoot a jump by its
        // whole size). A new plan, a tone setting, a jump: at once.
        const bool glide = std::fabs(t - v.lastT) < (float)CTL_JUMP_POS && std::fabs(mt - v.lastMT) < (float)CTL_JUMP_POS &&
                           std::fabs(at - v.lastAT) < (float)CTL_JUMP_POS && (!filterOn || std::fabs(fc - v.lastFc) < (float)CTL_JUMP_OCT);
        const bool skip = !still && shape && (same || (glideAll && glide && !v.ctlJump)) && halveControl && (v.ctlOdd = !v.ctlOdd);
        v.dtAcc += dt;
        if (still) { v.dtAcc = 0; v.ctlN = 1; }
        else if (skip) {   // the block between: each ratio and level carries on by its last step (where it was heading)
            for (int i = 0; i < v.ns; i++) if (v.sseen[i]) { v.sratio[i] = v.sBR[i] + v.sSR[i]; v.sampT[i] = std::max(0.f, v.sBA[i] + v.sSA[i]); }
            for (int i = 0; i < v.nn; i++) if (v.nseen[i]) { v.nratio[i] = v.nBR[i] + v.nSR[i]; v.nampT[i] = std::max(0.f, v.nBA[i] + v.nSA[i]); }
            v.ctlN++;
        } else {
            v.ctlJump = !glide;   // (a jump: the next block is worked out too, so no step carries it on)
            targets(v, p, t, mp, mt, ap, at, v.dtAcc, noteHz, base, off, fc, filterOn, fRes, eqShift);
            const float k = 1.f / (float)v.ctlN;
            for (int i = 0; i < v.ns; i++) {
                if (v.sBR[i] < 0) { v.sSR[i] = 0; v.sSA[i] = 0; }   // (a new tone: no step yet)
                else { v.sSR[i] = (v.sratio[i] - v.sBR[i]) * k; v.sSA[i] = (v.sampT[i] - v.sBA[i]) * k; }
                v.sBR[i] = v.sratio[i]; v.sBA[i] = v.sampT[i];
            }
            for (int i = 0; i < v.nn; i++) {
                if (v.nBR[i] < 0) { v.nSR[i] = 0; v.nSA[i] = 0; }
                else { v.nSR[i] = (v.nratio[i] - v.nBR[i]) * k; v.nSA[i] = (v.nampT[i] - v.nBA[i]) * k; }
                v.nBR[i] = v.nratio[i]; v.nBA[i] = v.nampT[i];
            }
            v.dtAcc = 0; v.ctlN = 1;
        }
        v.shpDirty = false;
        v.lastPlan = &p; v.lastMPlan = mp.a.over; v.lastMPlanB = mp.b.over; v.lastAPlanB = ap.b.over; v.lastMBase = mp.a.base; v.lastABase = ap.a.base; v.lastT = t; v.lastMT = mt; v.lastAPlan = ap.a.over; v.lastAT = at; v.lastTone = toneVersion_; v.lastFc = fc;
        finish(v, refHz_);
    }
    // CPU (25b): what targets() works out for every tone alike, as arrays (vmath.h): from each tone's pitch (oct, o), its own
    // level (gain, lane in dB) and its movement (wd, dB) to its frequency, ratio, level and cuts. The EQ's and VOWEL's curves are
    // look-ups, one tone at a time
    struct Tones {
        static constexpr int N = MAXS + MAXN;
        double oct[N];
        alignas(32) float lane[N], wd[N], o[N], hz[N], ratio[N], eqD[N], vdb[N], mv[N], ext[N], cut[N], lo[N], hi[N], loN[N], hiN[N];
    };
    Tones tones_;
    void tonesMaths(const Voice& v, Tones& T, const double* base, float fc, bool filterOn, float iq2, int two, bool hpOn, float hpO,
                    int hp2, float vowK, const float* cLo, const float* cLoS, const float* cHi, const float* cHiS) const {
        const double ir = 1 / refHz_;
        const int n = v.lay.n;
        const int* L = v.lay.l;
        double bs[Tones::N];
        const bool vow = v.shpAny[VOWEL];
        const EqTable* eq = eq_;
        bool cuts = false;
        float lo[3], ih[3], ln[3], hn[3];   // (a cut that is off: 0, so its part below is 1)
        for (int l = 0; l < 3; l++) {
            lo[l] = cLo[l] > (float)CUT_LO_OFF ? cLo[l] : 0.f; ih[l] = cHi[l] < (float)CUT_HI_OFF ? 1 / cHi[l] : 0.f;
            ln[l] = (float)slopeStages(cLoS[l]); hn[l] = (float)slopeStages(cHiS[l]);
            cuts |= lo[l] > 0 || ih[l] > 0;
        }
        for (int i = 0; i < n; i++) bs[i] = base[L[i]];
        for (int i = 0; i < n; i++) {
            const double h = bs[i] * exp2Fast(T.oct[i]);
            T.hz[i] = (float)h; T.ratio[i] = (float)(h * ir);
        }
        if (vow) for (int i = 0; i < n; i++) {
            float d = vowelDb(v.shp[VOWEL], T.hz[i]) * rangeW(3 + VOWEL, T.hz[i]);   // (22a: its RANGE)
            if (vowK != 1.f) d = vowK >= 0 ? d * vowK : ((float)-VOW_DB - d) * -vowK;   // (15c: VOWEL STRENGTH; below 0 turned over)
            T.vdb[i] = d;   // 12h: VOWEL, in fixed Hz over every tone
        } else for (int i = 0; i < n; i++) T.vdb[i] = 0;
        if (eq) for (int i = 0; i < n; i++) {
            const float x = (T.o[i] - (float)EQ_LO) * 32;
            const int i0 = std::max(0, std::min(EQ_N - 2, (int)x));
            const float f = std::max(0.f, std::min(1.f, x - i0));
            T.eqD[i] = eq->db[i0] + (eq->db[i0 + 1] - eq->db[i0]) * f;
        } else for (int i = 0; i < n; i++) T.eqD[i] = 0;
        constexpr float K = 0.16609640f;   // (10^(dB/20))
        for (int i = 0; i < n; i++) {
            T.ext[i] = exp2Fast((T.wd[i] + T.eqD[i]) * K);
            T.lane[i] = v.lay.gain[i] * exp2Fast((T.lane[i] + T.vdb[i]) * K);
        }
        if (v.shpAny[FM] || v.nfm) for (int i = 0; i < n; i++) T.mv[i] = exp2Fast(std::max(-60.f, std::min(24.f, T.wd[i])) * K);   // (FM's depths follow it)
        else for (int i = 0; i < n; i++) T.mv[i] = 1;
        if (filterOn) for (int i = 0; i < n; i++) {   // (filterGain)
            const float x = T.o[i] - fc, r2 = exp2Fast(2 * std::min(x, 14.f)), m = (1 - r2) * (1 - r2) + r2 * iq2;
            T.ext[i] *= x < -8 ? 1.f : stagesGain(m, two);
        }
        if (hpOn) for (int i = 0; i < n; i++) {       // (hpGain)
            const float x = T.o[i] - hpO, m = 1 + exp2Fast(-4 * std::max(-14.f, x));
            T.ext[i] *= x > 8 ? 1.f : stagesGain(m, hp2);
        }
        if (cuts) {                                   // (cutGain)
            for (int i = 0; i < n; i++) { T.lo[i] = lo[L[i]]; T.hi[i] = ih[L[i]]; T.loN[i] = ln[L[i]]; T.hiN[i] = hn[L[i]]; }
            auto pw = [](float r, float st) { const float r2 = r * r, r4 = r2 * r2, r8 = r4 * r4, r16 = r8 * r8; return st > 3 ? r16 : (st > 1 ? r8 : r4); };
            for (int i = 0; i < n; i++) T.cut[i] = 1 / std::sqrt((1 + pw(T.lo[i] / T.hz[i], T.loN[i])) * (1 + pw(T.hz[i] * T.hi[i], T.hiN[i])));
        } else for (int i = 0; i < n; i++) T.cut[i] = 1;
    }
    static int harmOf(const Entry& en) { return en.layer == HARM && en.ratio < SH_N + 0.5f ? std::max(0, (int)(en.ratio + 0.5f)) : 0; }   // its harmonic number (0: none here)
    static void layTone(Lay& Y, const Entry& en, int s) {
        const int x = Y.n++;
        Y.e[x] = &en; Y.s[x] = s; Y.l[x] = en.layer; Y.harm[x] = en.layer == HARM ? std::max(0, std::min(SH_N, (int)(en.ratio + 0.5f))) : 0;
        Y.g0[x] = en.ga; Y.g1[x] = en.gb - en.ga; Y.c0[x] = en.centsA; Y.c1[x] = en.centsB - en.centsA; Y.d0[x] = en.dbA; Y.d1[x] = en.dbB - en.dbA;
        Y.w0[x] = en.wA; Y.w1[x] = en.wB - en.wA; Y.u0[x] = en.u0; Y.ul[x] = en.len > 1e-6f ? en.len : 0.f; Y.lr[x] = en.lr;
        Y.ep[x] = en.kind == A_EP ? 1 : en.kind == B_EP ? 2 : 0; Y.anyEp |= Y.ep[x] != 0;
        Y.kind[x] = en.key == 1 ? 1 : en.layer == HARM && en.ratio > 1.5f && en.ratio < 4.5f ? 2 : 0;
    }
    // the plan's entries that sound (keep: among the loudest a voice plays, plan.h keepLoudest), each in the oscillator that
    // has its key; the rest wait
    void layTones(Voice& v, const Plan& p) const {
        Lay& Y = v.lay;
        constexpr int H = 1024;   // (a table from key to oscillator: at most MAXS + MAXN keys in it)
        int16_t at[H]; uint32_t key[H];
        for (int16_t& x : at) x = -1;
        auto put = [&](uint32_t k, int s, uint32_t salt) { uint32_t h = (k ^ salt) * 2654435761u >> 22; while (at[h] >= 0) h = (h + 1) % H; at[h] = (int16_t)s; key[h] = k ^ salt; };
        constexpr uint32_t NS = 0x80000000u;   // (bands apart from sines)
        for (int i = 0; i < v.ns; i++) put(v.skey[i], i, 0);
        for (int i = 0; i < v.nn; i++) put(v.nkey[i], i, NS);
        Y.n = Y.nw = 0; Y.anyEp = false;
        for (int ei = 0; ei < (int)p.e.size() && Y.n + Y.nw < Lay::N; ei++) {
            const Entry& en = p.e[ei];
            if (!en.keep) continue;
            const uint32_t k = en.key ^ (en.layer == NOISE ? NS : 0);
            int s = -1;
            for (uint32_t h = k * 2654435761u >> 22; at[h] >= 0; h = (h + 1) % H) if (key[h] == k) { s = at[h]; break; }
            if (s >= 0) layTone(Y, en, s); else Y.wait[Y.nw++] = ei;
        }
        Y.p = &p; Y.planVer = planVersion_;
        Y.ok = true; Y.moveOk = Y.ownOk = Y.rateOk = false;
    }
    void targets(Voice& v, const Plan& p, float t, const MovePair& mp, float mt, const MovePair& ap, float at, double dt, double noteHz, const double* base,
                 const float* off, float fc, bool filterOn, float fRes, float eqShift) {
        for (int i = 0; i < v.ns; i++) v.sseen[i] = false;
        for (int i = 0; i < v.nn; i++) v.nseen[i] = false;
        float fundAmp = 0;
        double h234 = 0;
        double vowW = 0, vowN = 0;   // 13d: the tones' power with VOWEL and without it (its make-up gain)
        float fundOwn = 0;           // 13d: the fundamental without VOWEL (the dominance cap's measure)
        const float vowK = std::max((float)-VOW_AMT_MAX, std::min((float)VOW_AMT_MAX, vowAmt.load()));
        const float slope = (float)slopeOf(filterSlope.load());
        const float fq = filterQ(fRes, slope), iq2 = 1 / (fq * fq);
        const int two = slopeStages(slope);   // (22a: the stages, 1 / 2 / 4)
        // 11a (user 12-10: "yes, make sync global"): SYNC is one live value; a point's own "together" is no longer heard
        const float glue = std::max(0.f, std::min((float)TOGETHER_MAX, syncAmt.load()));   // (12c: past it, SYNC locks the notes)
        // (25a, user 12-25: "hi lo - good": a cut stands at its own Hz whatever the note; 12c moved it with the note)
        const float inhG = levelGain(this->inhDb.load()), noiseG = levelGain(this->noiseDb.load());   // (25a: the bottom is silence)
        // 12d: HARMONIC, a plain output level for harmonics 2 and up (the fundamental is never touched): applied with the
        // layer envelope and the cuts, so the dominance cap, the level keeper and the missing fundamental do not see it
        const float harmG = levelGain(this->harmDb.load());
        const float fundG = fundMute.load() ? 0.f : 1.f;   // (25a: FUND's mute: the fundamental alone, as an output level too)
        // 11b (user 12-11: "I expect a 10ct randomised to be heard pretty clearly when triggering a note"): DRIFT detunes the
        // whole note by one random amount, -DRIFT .. +DRIFT, new each note (11a gave each tone its own, which mostly cancelled
        // out to the ear: the note's pitch hardly moved)
        const float noteDrift = std::max(0.f, std::min((float)DRIFT_MAX, driftCt.load())) * (float)(hash01(0xD41F7u, v.dseed) * 2 - 1);
        const float hpO = hpOct.load();
        const int key = ((keyRoot.load() % 12) + 12) % 12, scale = std::max(0, std::min(NSCALES - 1, scaleIdx.load()));
        const bool hpOn = hpO > (float)HP_OFF + 1e-3f; const int hp2 = slopeStages(hpSlope.load());
        const float stretch = 1 + this->stretchSt.load() / 36.f;
        const EqTable* eq = eq_;
        float cLo[3], cLoS[3], cHi[3], cHiS[3];
        for (int l = 0; l < 3; l++) { cLo[l] = cutLo[l].load(); cLoS[l] = cutLoS[l].load(); cHi[l] = cutHi[l].load(); cHiS[l] = cutHiS[l].load(); }
        bool wobbled = false, starved = false;
        Tones& T = tones_;
        Lay& Y = v.lay;
        const float pf = pitchS_ + v.gst != 0 ? (float)std::exp2((pitchS_ + v.gst) / 12.0) : 1.f;
        // which entry sits in which oscillator (again when the plan came anew or the oscillators moved)
        if (!Y.ok || Y.p != &p || Y.planVer != planVersion_) {
            layTones(v, p);
            v.rvFresh = true;
            Y.ma = mp.a; Y.mb = mp.b; Y.aa = ap.a; Y.ab = ap.b;
        } else if (!(Y.ma == mp.a && Y.mb == mp.b && Y.aa == ap.a && Y.ab == ap.b)) { Y.ma = mp.a; Y.mb = mp.b; Y.aa = ap.a; Y.ab = ap.b; Y.moveOk = false; }
        double dts[Lay::N];   // (the time each tone's wobble moves on: since the targets were last worked out)
        for (int x = 0; x < Y.n; x++) dts[x] = dt;
        // a tone's own cents, without REVOICE (its DRIFT: every tone the same, so the whole note moves), its octaves over
        // the note (the stretch: harmonics, and the noise follows), and REVOICE's cents (12h: harmonic n, never the
        // fundamental, moved by its semitones; with a SCALE, each end of the way snapped to a note of the KEY / SCALE, then glided)
        auto centsOf = [&](const Entry& en) { return en.centsA + (en.centsB - en.centsA) * t + noteDrift; };
        auto lrOf = [&](const Entry& en) { return en.layer == INH ? en.lr : en.lr * stretch; };
        // 25b: with a SCALE every harmonic lands on a note, moved or not, REVOICE muted or not (the fundamental and the INHARMONIC
        // stay); a moved one that a TIMBRE point does not have is played by the nearest there. The notes are found for the key
        // played with PITCH's whole semitones, so GLIDE and a PITCH between two semitones carry all of the note's tones alike
        const bool revoiced = v.shpAny[REVOICE], rvAll = revoiced || scale > 0;
        const double keyMidi = v.note + std::round((double)pitchS_);
        if (rvAll && v.rvFresh) {
            v.rvFresh = false;
            for (int s = 0; s < 2; s++) { std::copy(p.harm[s], p.harm[s] + SH_N, v.rvHas[s]); standIns(v.shp[REVOICE].v, v.rvHas[s], v.rvOn[2 * s]); standIns(v.rvB.v, v.rvHas[s], v.rvOn[2 * s + 1]); }
        }
        if (scale > 0) {
            const float sig[4] = {(float)key, (float)scale, (float)keyMidi, stretch};
            if (!std::equal(sig, sig + 4, v.homeSig)) {
                std::copy(sig, sig + 4, v.homeSig);
                for (int n = 2; n <= SH_N; n++) v.home[n - 1] = snapHome(keyMidi + 12 * std::log2((double)n) * stretch, key, scale);
            }
        }
        auto revoice = [&](const Entry& en, float cents) {
            if (!rvAll || en.layer != HARM || en.key == 1) return 0.f;
            const int n = harmOf(en);
            if (n < 2) return 0.f;
            const double oc = (double)lrOf(en) + cents / 1200.0;
            // (22a: REVOICE's RANGE, at the harmonic's pitch before the move; 25b: before the snap, so it stays in key)
            const float rw = revoiced && rngOn_[3 + REVOICE] ? rangeW(3 + REVOICE, base[HARM] * exp2Fast(oc)) : 1.f;
            auto place = [&](float st) {
                if (scale <= 0) return st;
                st *= rw;
                return std::fabs(st) < REV_STILL ? v.home[n - 1] : snapMove(keyMidi + 12 * oc, st, key, scale);
            };
            auto side = [&](int s) { const float a = place(v.rvOn[2 * s][n - 1]), b = place(v.rvOn[2 * s + 1][n - 1]); return a + (b - a) * v.rvT; };
            const bool A = v.rvHas[0][n - 1], B = v.rvHas[1][n - 1];
            float st = side(A ? 0 : 1);
            if (A && B && (v.rvOn[0][n - 1] != v.rvOn[2][n - 1] || v.rvOn[1][n - 1] != v.rvOn[3][n - 1])) st += (side(1) - st) * t;
            return 100 * st * (scale > 0 ? 1.f : rw);
        };
        if (Y.nw) {   // the entries without an oscillator: born once they can be heard
            int left = 0;
            for (int i = 0; i < Y.nw; i++) {
                const Entry& en = p.e[Y.wait[i]];
                const bool isN = en.layer == NOISE;
                float cents = 0, rvC = 0;
                const float lr = lrOf(en);
                bool born = entryGain(en, t) >= 1e-6f;
                double hz0 = 0;
                if (born) {
                    cents = centsOf(en); rvC = revoice(en, cents); cents += rvC;
                    hz0 = base[en.layer] * std::exp2((double)lr + cents / 1200.0);
                    born = hz0 < 0.45 * sr_ && hz0 > 10;
                }
                if (born && (isN ? v.nn >= MAXN : v.ns >= MAXS)) { starved = true; born = false; }   // (it waits for an oscillator to fade out and free)
                if (!born) { Y.wait[left++] = Y.wait[i]; continue; }
                int s = memOn_ && !v.memFresh ? ringingAt(v, isN, en.layer, hz0) : -1;
                if (s >= 0) {   // (25a: a tone at this very pitch still rings: it is this one again)
                    if (isN) { v.nkey[s] = en.key; v.nseen[s] = true; } else { v.skey[s] = en.key; v.sseen[s] = true; v.slay[s] = en.layer; v.srest[s] = rvC; v.sstill[s] = 0; }
                } else {
                    const double ph0 = hash01(en.key, (uint32_t)(v.age * 2654435761u)) * 1000;   // each voice its own place
                    if (isN) { s = v.nn++; initN(v, s, en.key, cents, lr); v.nph[s] = ph0; }
                    else { s = v.ns++; initS(v, s, en.key, cents, lr); v.sph[s] = ph0; v.slay[s] = en.layer; }
                    // (12h: a tone born under PITCH starts there, not at the key's pitch; 22a: GLIDE too)
                    if (isN) { v.nratio[s] *= pf; v.ncur[s] *= pf; } else { v.sratio[s] *= pf; v.scur[s] *= pf; }
                    if (!isN) v.srest[s] = rvC;
                }
                dts[Y.n] = BLOCK / sr_;   // (12a: a tone born now has sounded one block, not the blocks since the last working-out)
                layTone(Y, en, s);
                if (Y.moveOk) moveOfTone(Y, Y.n - 1);
                Y.ownOk = Y.rateOk = false;
            }
            Y.nw = left;
        }
        const int nt = Y.n;
        if (!Y.moveOk) { Y.two = Y.dtwo = false; for (int x = 0; x < nt; x++) moveOfTone(Y, x); Y.moveOk = true; Y.rateOk = false; }
        if (!Y.rateOk || Y.rateT != t || Y.rateM != mt || Y.rateA != at) { moveRates(Y, t, mt, at, Y.rateOk && Y.rateM == mt && Y.rateA == at); Y.rateOk = true; Y.rateT = t; Y.rateM = mt; Y.rateA = at; }
        if (!Y.ownOk || Y.ownT != t || Y.ownTone != toneVersion_ || Y.ownHz != noteHz || v.shpDirty) {   // each tone's own level and pitch
            alignas(32) float cents[Lay::N];
            for (int x = 0; x < nt; x++) {
                Y.gain[x] = Y.g0[x] + Y.g1[x] * t; Y.db[x] = Y.d0[x] + Y.d1[x] * t; Y.wid[x] = Y.w0[x] + Y.w1[x] * t;
                cents[x] = Y.c0[x] + Y.c1[x] * t + noteDrift; Y.rv[x] = 0;
            }
            if (Y.anyEp) for (int x = 0; x < nt; x++) {   // (entryGain's equal-power fades; no length: a switch at its own point)
                const float r = std::min(1.f, std::max(0.f, (t - Y.u0[x]) / (Y.ul[x] > 0 ? Y.ul[x] : 1.f))), u = Y.ul[x] > 0 ? r : (t >= Y.u0[x] ? 1.f : 0.f);
                float si, co;
                sinCosTurn(u * 0.25f, si, co);
                Y.gain[x] = Y.ep[x] == 1 ? co : Y.ep[x] == 2 ? si : Y.gain[x];
            }
            if (rvAll) for (int x = 0; x < nt; x++) if (Y.harm[x] >= 2) Y.rv[x] = revoice(*Y.e[x], cents[x]);
            for (int x = 0; x < nt; x++) Y.oct[x] = (double)(Y.l[x] == INH ? Y.lr[x] : Y.lr[x] * stretch) + (cents[x] + Y.rv[x]) * (1.0 / 1200.0);
            Y.ownOk = true; Y.ownT = t; Y.ownTone = toneVersion_; Y.ownHz = noteHz;
        }
        float wc[Lay::N], wa[Lay::N];   // (22a: VIBRATO's cents and dB, AMP's dB apart, for their RANGEs)
        wobbled = moveTones(v, t, glue, dts, wc, T.wd, wa);
        if (rngOn_[1] || rngOn_[2]) for (int x = 0; x < nt; x++) {   // 22a: at the tone's pitch before they move it
            const double hz0 = base[Y.l[x]] * exp2Fast(Y.oct[x]);
            const float r1 = rangeW(1, hz0); wc[x] *= r1; T.wd[x] *= r1; wa[x] *= rangeW(2, hz0);
        }
        for (int x = 0; x < nt; x++) {
            T.wd[x] += wa[x];
            T.lane[x] = Y.db[x];   // (what the lanes make of its level, MEMORY's; the movement comes on top)
            T.oct[x] = Y.oct[x] + wc[x] * (1.0 / 1200.0);
        }
        for (int x = 0; x < nt; x++) T.o[x] = off[Y.l[x]] + (float)T.oct[x] + eqShift;   // (its pitch measured from the note: the EQ, the filter)
        tonesMaths(v, T, base, fc, filterOn, iq2, two, hpOn, hpO, hp2, vowK, cLo, cLoS, cHi, cHiS);
        const float topHz = (float)(0.45 * sr_);
        for (int x = 0; x < nt; x++) {
            const int s = Y.s[x], layer = Y.l[x];
            const bool isN = layer == NOISE;
            const float vdb = T.vdb[x], lane = T.lane[x];
            const float ext = T.ext[x] * (isN ? noiseG : layer == INH ? inhG : 1.f), amp = lane * ext;
            if (memOn_) { (isN ? laneN_ : laneS_)[s] = lane; (isN ? extN_ : extS_)[s] = ext; if (!isN) rvS_[s] = Y.rv[x]; }
            const bool audible = T.hz[x] < topHz && T.hz[x] > 10;
            const float now = audible ? amp : 0;
            const double a2 = (double)now * now;
            vowW += a2; vowN += vdb < 0 ? a2 * exp2Fast(-vdb * 0.33219281f) : a2;
            // the layer's cuts (08c): applied with the layer envelope, after the dominance cap and the level keeper, so a
            // cut fundamental does not pull the harmonics down with it and the keeper does not turn a cut back up
            const float lvG = layer != HARM ? 1.f : Y.kind[x] == 1 ? fundG : harmG;   // (12d: HARMONIC; 25a: FUND's mute)
            const bool moving = wc[x] != 0 || T.wd[x] != 0;
            if (isN) {
                v.nmv[s] = moving;
                v.ncut[s] = T.cut[x] * lvG;
                v.nseen[s] = true; v.nratio[s] = T.ratio[x];
                v.nampT[s] = now; v.nwidth[s] = Y.wid[x];
                v.ncents[s] = 0;
            } else {
                v.smv[s] = moving;
                v.scut[s] = T.cut[x] * lvG; v.shg[s] = lvG;
                // (15b: FM finds its tones by harmonic number; a depth follows its modulator's movement)
                v.sharm[s] = (int16_t)Y.harm[x];
                v.sfmg[s] = T.mv[x];
                v.sseen[s] = true; v.sratio[s] = T.ratio[x];
                v.sampT[s] = now;
                v.scents[s] = 0;
                if (Y.kind[x] == 1) { fundAmp = now; fundOwn = fundAmp * std::exp2(-vdb * 0.16609640f); }
                else if (Y.kind[x] == 2) h234 += a2;
            }
        }
        // 13d (user 12-15 04:25: "make-up gain for vowel"): VOWEL only cuts (its peaks 0 dB, the rest down to -VOW_DB),
        // so the note is turned back up to the power it had without it: VOWEL changes colour, not loudness (as the level
        // keeper does for adds). At most VOW_MAKEUP_DB
        if (v.shpAny[VOWEL] && vowW > 1e-12 && vowN > vowW) {
            const float mk = (float)std::min(std::sqrt(vowN / vowW), std::pow(10.0, VOW_MAKEUP_DB * std::max(1.f, std::fabs(vowK)) / 20));   // (15c: a deeper vowel, a deeper make-up)
            for (int i = 0; i < v.ns; i++) if (v.sseen[i]) v.sampT[i] *= mk;
            for (int i = 0; i < v.nn; i++) if (v.nseen[i]) v.nampT[i] *= mk;
            fundAmp *= mk; fundOwn *= mk; h234 *= (double)mk * mk;
        }
        bool rings = false;
        if (memOn_) {
            const float mk = v.shpAny[VOWEL] && vowW > 1e-12 && vowN > vowW ? (float)std::min(std::sqrt(vowN / vowW), std::pow(10.0, VOW_MAKEUP_DB * std::max(1.f, std::fabs(vowK)) / 20)) : 1.f;
            rings = ring(v, dt, mk, noteHz, [&](int layer, double hz, float& ext, float& cut, float& lv) {   // (what acts after the lanes, at a ringing tone's own pitch)
                const float o = (float)std::log2(hz / noteHz) + eqShift;
                float db = 0;
                if (eq) { const float x = (o - (float)EQ_LO) * 32; const int i0 = std::max(0, std::min(EQ_N - 2, (int)x)); const float f = std::max(0.f, std::min(1.f, x - i0)); db = eq->db[i0] + (eq->db[i0 + 1] - eq->db[i0]) * f; }
                ext = std::exp2(db * 0.16609640f) * (layer == NOISE ? noiseG : layer == INH ? inhG : 1.f) * (filterOn ? filterGain(o - fc, iq2, two) : 1.f) * (hpOn ? hpGain(o - hpO, hp2) : 1.f);
                lv = layer == HARM ? harmG : 1.f;
                cut = cutGain(hz, cLo[layer], cLoS[layer], cHi[layer], cHiS[layer]) * lv;
            });
            for (int i = 0; i < v.ns; i++) if (v.sseen[i] && v.skey[i] == 1) fundAmp = v.sampT[i];
        } else if (!v.memFresh) { v.memFresh = true; v.nringing = 0; v.nfm = 0; for (int i = 0; i < v.ns; i++) v.sM[i] = 0; for (int i = 0; i < v.nn; i++) v.nM[i] = 0; }
        // agreed hard line: no other sine reaches the fundamental's level (after the movement too)
        // (13d: measured against the fundamental as the timbre has it, before VOWEL: a vowel valley on the fundamental
        // had pulled every harmonic down with it, the most of VOWEL's level drop)
        const float cap = (v.shpAny[VOWEL] ? fundOwn : fundAmp) * (float)std::pow(10.0, -DOMINANCE_DB / 20);
        for (int i = 0; i < v.ns; i++) {
            if (!v.sseen[i] && v.sM[i] <= 0) v.sampT[i] = 0;
            else if (v.skey[i] != 1 && v.sampT[i] > cap) v.sampT[i] = cap;
        }
        for (int i = 0; i < v.nn; i++) if (!v.nseen[i] && v.nM[i] <= 0) v.nampT[i] = 0;
        v.fundRaw = fundAmp;
        v.h234 = (float)h234;
        rings |= fmResolve(v, dt);
        // fix (05c): a tone that found no free oscillator must be tried again next block (a tone fading out frees one),
        // so the targets are not reused as "still" (until 05c it waited until something else moved: maybe never)
        v.wobbled = wobbled || starved || rings;
    }
    // 25a, MEMORY (see MEM_MIN): on the tones as the lanes made them this block (laneS_, extS_, rvS_; targets()). True while
    // something falls (then the targets are worked out again next time)
    float laneS_[MAXS] = {}, extS_[MAXS] = {}, rvS_[MAXS] = {}, laneN_[MAXN] = {}, extN_[MAXN] = {};
    int ringingAt(const Voice& v, bool noise, int layer, double hz) const {   // a tone that only rings on, at this pitch (-1: none)
        const float r = (float)(hz / refHz_), lo = r * (1 - SAME_CENTS / 1731.f), hi = r * (1 + SAME_CENTS / 1731.f);
        if (noise) { for (int i = 0; i < v.nn; i++) if (!v.nseen[i] && v.nM[i] > 0 && v.ncur[i] > lo && v.ncur[i] < hi && v.nring[i]) return i; }
        else for (int i = 0; i < v.ns; i++) if (!v.sseen[i] && v.sM[i] > 0 && v.sring[i] && v.slay[i] == layer && v.scur[i] > lo && v.scur[i] < hi) return i;
        return -1;
    }
    template <class After> bool ring(Voice& v, double dt, float mk, double, After after) {
        const float down = memK_ > 0 ? (float)std::exp(-memK_ * dt) : 1.f;
        bool falls = false;
        const bool fresh = v.memFresh;
        v.memFresh = false;
        const int n0 = v.ns;
        auto level = [&](float& M, float lane, float ext, float& T) {   // up at once, down slowly
            const float L = lane * mk;
            M = fresh ? L : std::max(L, M * down);
            if (M > L * 1.0005f) { if (memK_ > 0) falls = true; T = L > 1e-6f ? T * (M / L) : M * ext; }
        };
        for (int i = 0; i < n0; i++) {
            if (!v.sseen[i]) continue;
            v.sring[i] = false;
            if (fresh) { v.srest[i] = rvS_[i]; v.sstill[i] = 0; }
            if (std::fabs(rvS_[i] - v.srest[i]) > RING_CENTS) {   // REVOICE moves it
                const bool rested = v.sstill[i] >= (float)RING_REST_S;
                v.srest[i] = rvS_[i]; v.sstill[i] = 0;
                if (rested && v.sM[i] * extS_[i] > 1e-5f && v.ns < MAXS) {   // the old pitch rings on as a tone of its own
                    const int g = v.ns++;
                    initS(v, g, 0x70000000u + (++v.ringId & 0xFFFFFFu), 0, 0);
                    v.sre[g] = v.sre[i]; v.sim[g] = v.sim[i]; v.sc[g] = v.sc[i]; v.ss[g] = v.ss[i]; v.sw[g] = v.sw[i]; v.swc_[g] = v.swc_[i]; v.sws_[g] = v.sws_[i];
                    v.sre2[g] = v.sre2[i]; v.sim2[g] = v.sim2[i]; v.sc2[g] = v.sc2[i]; v.ss2[g] = v.ss2[i]; v.sw2[g] = v.sw2[i]; v.swc2_[g] = v.swc2_[i]; v.sws2_[g] = v.sws2_[i];
                    v.scur[g] = v.sratio[g] = v.scur[i]; v.scurUsed[g] = v.scurUsed[i]; v.slay[g] = v.slay[i]; v.span[g] = v.span[i];
                    v.scut[g] = v.scut[i]; v.shg[g] = v.shg[i];
                    v.sM[g] = v.sM[i]; v.sseen[g] = false; v.sring[g] = true; v.smv[g] = false;
                    // the tone itself starts anew at its new pitch; an FM carrier glides there (its side tones would stop short)
                    if (!v.sfm[i]) { v.samp[g] = v.samp[i]; v.samp[i] = 0; v.scur[i] = v.sratio[i]; v.scurUsed[i] = -1; v.sw[i] = v.sw2[i] = -1; }
                    v.sM[i] = 0;
                    falls = true;
                }
            } else {
                const bool was = v.sstill[i] >= (float)RING_REST_S;
                v.sstill[i] = std::min(1.f, v.sstill[i] + (float)dt);
                if (!was && v.sstill[i] >= (float)RING_REST_S)   // it has come to rest: what still rings at this pitch is this tone now
                    for (int g = 0; g < v.ns; g++) if (!v.sseen[g] && v.sring[g] && v.sM[g] > 0 && std::fabs(v.scur[g] / v.sratio[i] - 1) < SAME_CENTS / 1731.f) { v.sM[i] = std::max(v.sM[i], v.sM[g] * down); v.sM[g] = 0; }
                if (!was) falls = true;   // (watched until it rests)
            }
            level(v.sM[i], laneS_[i], extS_[i], v.sampT[i]);
        }
        for (int i = 0; i < v.nn; i++) if (v.nseen[i]) { v.nring[i] = false; level(v.nM[i], laneN_[i], extN_[i], v.nampT[i]); }
        // the tones that only ring on: their level falls; the levels, EQ, filter and cuts at their own pitch
        float lv[MAXS]; int who[MAXS], nr = 0;
        for (int i = 0; i < v.ns; i++) {
            if (v.sseen[i]) continue;
            if (fresh) v.sM[i] = 0;
            if (v.sM[i] <= 0) continue;
            if (!v.sring[i]) { v.sring[i] = true; v.smv[i] = false; v.sharm[i] = 0; }   // (a tone the lanes took away)
            float ext, cut, g;
            v.sM[i] *= down;
            after(v.slay[i], refHz_ * v.scur[i], ext, cut, g);
            const float a = v.sM[i] * ext;
            if (a < 1e-5f) { v.sM[i] = memK_ > 0 && v.sM[i] < 1e-5f ? 0 : v.sM[i]; v.sampT[i] = 0; if (v.sM[i] <= 0) continue; } else v.sampT[i] = a;
            v.scut[i] = cut; v.shg[i] = g;
            if (memK_ > 0) falls = true;
            lv[nr] = a; who[nr++] = i;
        }
        if (nr > RING_MAX) {   // the quietest go
            float q[MAXS]; std::copy(lv, lv + nr, q);
            std::nth_element(q, q + (nr - RING_MAX), q + nr);
            const float least = q[nr - RING_MAX];
            int over = nr - RING_MAX;
            for (int j = 0; j < nr && over > 0; j++) if (lv[j] <= least) { v.sM[who[j]] = 0; v.sampT[who[j]] = 0; over--; }
            nr = RING_MAX;
        }
        for (int i = 0; i < v.nn; i++) {
            if (v.nseen[i]) continue;
            if (fresh) v.nM[i] = 0;
            if (v.nM[i] <= 0) continue;
            float ext, cut, g;
            v.nring[i] = true; v.nmv[i] = false; v.nM[i] *= down;
            after(NOISE, refHz_ * v.ncur[i], ext, cut, g);
            v.nampT[i] = v.nM[i] * ext; v.ncut[i] = cut;
            if (v.nM[i] < 1e-5f) { v.nM[i] = 0; v.nampT[i] = 0; } else if (memK_ > 0) falls = true;
        }
        v.nringing = (uint8_t)std::min(255, nr);
        return falls;
    }
    // 15b: the FM line on the tones this voice plays now. CONVENTIONS' stand-in rule: a carrier the timbre does not have
    // here is played by the nearest harmonic it has (within an octave, one to one, never one that is a carrier itself);
    // a missing modulator by the nearest harmonic there is. Each depth times FM STRENGTH and the modulator's movement
    // 25a: with MEMORY a pair's depth rises at once and falls over MEMORY's time (v.fmm: the lane's own depths, ringing);
    // true while one falls. VELOCITY's FM scales every depth
    bool fmResolve(Voice& v, double dt) {
        v.nfc = 0;
        if (v.memFresh) v.nfm = 0;
        if (!v.shpAny[FM] && !v.nfm) return false;
        int slotOf[SH_N + 1];
        for (int& x : slotOf) x = -1;
        for (int i = 0; i < v.ns; i++) if (v.sseen[i] && v.slay[i] == HARM && v.sharm[i] >= 1 && v.sampT[i] > 0) slotOf[v.sharm[i]] = i;
        const ShapeTable& T = v.shp[FM];   // (empty when only MEMORY's depths are left)
        bool car[SH_N + 1] = {}, taken[SH_N + 1] = {};
        for (int n = 2; n <= SH_N; n++) for (int q = 0; q < FM_GLIDE; q++) if (T.fm[n - 1][q] && T.fd[n - 1][q] > 1e-6f) car[n] = true;
        auto nearest = [&](int n, int lo, int hi, bool free) {
            int best = -1; double bd = 1e9;
            for (int x = std::max(1, lo); x <= std::min(SH_N, hi); x++) {
                if (slotOf[x] < 0 || (free && (car[x] || taken[x]))) continue;
                const double d = std::fabs(std::log2((double)x / n));
                if (d < bd) { bd = d; best = x; }
            }
            return best;
        };
        const float amt = std::max(0.f, std::min((float)FM_AMT_MAX, fmAmt.load())) * v.velFm;
        Voice::FmCar held[Voice::FMC_MAX]; int nh = 0;   // (the lane's own depths this block)
        for (int n = 2; n <= SH_N && nh < Voice::FMC_MAX && v.shpAny[FM]; n++) {
            if (!car[n]) continue;
            const int c = slotOf[n] >= 0 ? n : nearest(n, std::max(2, n / 2), 2 * n, true);
            if (c < 0) continue;
            taken[c] = true;
            Voice::FmCar f; f.c = (uint8_t)c;
            for (int q = 0; q < FM_GLIDE; q++) {
                const int m = T.fm[n - 1][q];
                if (!m || T.fd[n - 1][q] <= 1e-6f) continue;
                const int mm = slotOf[m] >= 0 ? m : nearest(m, 1, SH_N, false);
                if (mm < 0) continue;
                f.m[f.k] = (uint8_t)mm; f.I[f.k] = T.fd[n - 1][q]; f.k++;
            }
            if (f.k) held[nh++] = f;
        }
        bool falls = false;
        if (memOn_) {
            const float down = memK_ > 0 ? (float)std::exp(-memK_ * dt) : 1.f;
            for (int i = 0; i < v.nfm; i++) {
                const Voice::FmCar& o = v.fmm[i];
                if (slotOf[o.c] < 0) continue;
                int j = 0;
                while (j < nh && held[j].c != o.c) j++;
                for (int q = 0; q < o.k; q++) {
                    const float I = o.I[q] * down;
                    if (I < (float)FM_DEPTH_MIN * 0.1f || slotOf[o.m[q]] < 0) continue;
                    if (j == nh) { if (nh >= Voice::FMC_MAX) break; held[nh] = Voice::FmCar(); held[nh].c = o.c; nh++; }
                    Voice::FmCar& f = held[j];
                    int p = 0;
                    while (p < f.k && f.m[p] != o.m[q]) p++;
                    if (p == f.k) { if (f.k >= FM_GLIDE) continue; f.m[p] = o.m[q]; f.I[p] = 0; f.k++; }
                    if (I > f.I[p]) { f.I[p] = I; falls |= memK_ > 0; }
                }
            }
            v.nfm = nh;
            for (int i = 0; i < nh; i++) v.fmm[i] = held[i];
        }
        for (int i = 0; i < nh; i++) {
            Voice::FmCar f; f.c = held[i].c;
            const float cw = rngOn_[3 + FM] ? rangeW(3 + FM, (double)v.sratio[slotOf[f.c]] * refHz_) : 1.f;   // (22a: FM's RANGE at the carrier)
            for (int q = 0; q < held[i].k; q++) {
                const float I = held[i].I[q] * amt * v.sfmg[slotOf[held[i].m[q]]] * cw;
                if (I <= 1e-6f) continue;
                f.m[f.k] = held[i].m[q]; f.I[f.k] = I; f.k++;
            }
            if (f.k) v.fmc[v.nfc++] = f;
        }
        return falls;
    }
    // the angle a sample of n tones moves to r x their ratio: a small change turns last block's (cos, sin) by the difference
    // (its series, exact in double far past float); a big one works them out afresh
    __attribute__((noinline)) static void turnAll(int n, double r, const float* __restrict cur, const float* __restrict go, double* __restrict sw,
                                                  double* __restrict c_, double* __restrict s_, float* __restrict oc, float* __restrict os) {
        double dw[MAXS];
        for (int i = 0; i < n; i++) dw[i] = go[i] > 0 ? r * cur[i] - sw[i] : 0.0;
        for (int i = 0; i < n; i++) {
            const double d = dw[i], d2 = d * d, cd = 1 - d2 * (0.5 - d2 * (1.0 / 24)), sd = d * (1 - d2 * (1.0 / 6 - d2 * (1.0 / 120)));
            const double c = c_[i] * cd - s_[i] * sd, s = s_[i] * cd + c_[i] * sd;
            c_[i] = c; s_[i] = s; sw[i] = go[i] > 0 ? r * cur[i] : sw[i];
        }
        for (int i = 0; i < n; i++) if (!(std::fabs(dw[i]) < 1e-3)) { c_[i] = std::cos(sw[i]); s_[i] = std::sin(sw[i]); }
        for (int i = 0; i < n; i++) { oc[i] = go[i] > 0 ? (float)c_[i] : oc[i]; os[i] = go[i] > 0 ? (float)s_[i] : os[i]; }
    }
    // the fundamental's ducking and the oscillators' coefficients (every block: they glide)
    void finish(Voice& v, double noteHz) {
        const float fundAmp = v.fundRaw;
        // the missing fundamental (agreed 12-05; replaces 04b's ducking): harmonics 2..4 (as played: after the EQ, the
        // filter and the wobble) at r dB against the fundamental already imply it to the ear, so it steps back
        // (r - MF_FROM) * MF_PER dB, at most MF_MAX; glides over DUCK_S. The cap above stays against the fundamental's
        // undimmed level (agreed 12-04).
        int fi = -1;
        for (int i = 0; i < v.ns; i++) if (v.skey[i] == 1) { fi = i; break; }
        float duckT = 0;
        if (fundAmp > 1e-6f && v.h234 > 0) {
            const double r = 10 * std::log10((double)v.h234 / ((double)fundAmp * fundAmp));
            if (r > MF_FROM) duckT = (float)-std::min(MF_MAX, (r - MF_FROM) * MF_PER);
        }
        if (v.duckFresh) { v.duck = duckT; v.duckFresh = false; } else v.duck += (duckT - v.duck) * kDuck_;
        if (fi >= 0 && v.sseen[fi]) v.sampT[fi] = fundAmp * std::pow(10.f, v.duck / 20.f);
        // 12h: SHIMMER's two copies: each its cents this block (every tone of it alike); switched on, the second copy
        // starts in step with the first (so a knob just off 0 sounds as before); switched off, the first copy's
        // coefficients go back to the note's own pitch
        const float shim = std::max(0.f, std::min((float)SHIMMER_MAX, shimmerCt.load()));
        const bool cp = shim > 0;
        if (cp) {
            const double ts = (double)(clock_ - v.start) / sr_;
            v.shA = shim * shimmerPath(v.dseed, 0, ts); v.shB = shim * shimmerPath(v.dseed, 1, ts);
            if (!v.shOn) {
                for (int i = 0; i < v.ns; i++) { v.sre2[i] = v.sre[i]; v.sim2[i] = v.sim[i]; v.sc2[i] = v.sc[i]; v.ss2[i] = v.ss[i]; v.sw2[i] = -1; }
                for (int i = 0; i < v.nn; i++) for (int j = 0; j < 4; j++) v.nic2[i][j] = v.nic[i][j];
            }
        } else if (v.shOn) for (int i = 0; i < v.ns; i++) v.scurUsed[i] = -1;
        v.shOn = cp;
        const double rA = cp ? std::exp2(v.shA / 1200.0) : 1, rB = cp ? std::exp2(v.shB / 1200.0) : 1;
        // CPU (08c): a small change turns last block's (cos, sin) by the difference (its series, exact in double far past
        // float); a big one (a new tone, a jump) works them out afresh
        // coefficients: the ratio glides (its own 5 ms), so a jump of the plan or the wobble is no click
        // (CPU, 25b: every tone at once; a settled one keeps its coefficients (SHIMMER's copies always move), and the rare big
        // turns (a new tone, a jump) are worked out afresh one by one)
        {
            const int n = v.ns;
            const float ks = kSmooth_;
            float go[MAXS] = {};   // (1: this tone's coefficients are made again)
            for (int i = 0; i < n; i++) go[i] = v.sseen[i] ? 1.f : 0.f;
            for (int i = 0; i < n; i++) {
                const float to = v.scur[i] + (v.sratio[i] - v.scur[i]) * ks, c = go[i] > 0 ? to : v.scur[i];
                go[i] = cp || c != v.scurUsed[i] ? go[i] : 0.f;
                v.scur[i] = c; v.scurUsed[i] = go[i] > 0 ? c : v.scurUsed[i];
            }
            const double wk = 2 * kPi * noteHz / sr_;   // (double: a float pitch drifts the phase)
            turnAll(n, wk * rA, v.scur, go, v.sw, v.swc_, v.sws_, v.sc, v.ss);
            if (cp) turnAll(n, wk * rB, v.scur, go, v.sw2, v.swc2_, v.sws2_, v.sc2, v.ss2);
        }
        for (int i = 0; i < v.nn; i++) {
            if (!v.nseen[i]) continue;
            v.ncur[i] += (v.nratio[i] - v.ncur[i]) * kSmooth_;
            if (v.ncur[i] == v.ncurUsed[i] && v.nwidth[i] == v.nwPrev[i]) continue;
            v.ncurUsed[i] = v.ncur[i]; v.nwPrev[i] = v.nwidth[i];
            const double fcz = noteHz * v.ncur[i];
            const double width = std::max(1.0, v.nwidth[i] * noiseMaxWidth(fcz));
            const double q = std::max(0.5, fcz / width / 1.554);   // two stages: each a little wider, the pair as wide as asked
            const double g = std::tan(kPi * std::min(fcz, 0.45 * sr_) / sr_);
            const double k = 1 / q;
            v.na1[i] = (float)(1 / (1 + g * (g + k))); v.na2[i] = (float)(g * v.na1[i]); v.na3[i] = (float)(g * v.na2[i]);
            v.nk[i] = (float)k;
            v.ngain[i] = (float)std::sqrt(sr_ / (4 * width)) * 1.732f;   // HAND-PICKED: a band as loud (rms) as a sine at its level
        }
    }
    void initS(Voice& v, int s, uint32_t key, float, float lr) {
        v.skey[s] = key; v.sre[s] = 1; v.sim[s] = 0; v.samp[s] = 0; v.sampT[s] = 0; v.scents[s] = 0; v.scut[s] = 1; v.sBR[s] = -1; v.sSR[s] = v.sSA[s] = v.sBA[s] = 0; v.sw[s] = -1;
        v.sratio[s] = v.scur[s] = std::exp2(lr);
        v.sre2[s] = 1; v.sim2[s] = 0; v.sc2[s] = 1; v.ss2[s] = 0; v.sw2[s] = -1; v.sgl2[s] = -1;   // (12h: the second copy starts in step with the first)
        v.scurUsed[s] = -1;
        v.slay[s] = HARM; v.sharm[s] = 0; v.sfmg[s] = 1; v.shg[s] = 1; v.sfm[s] = false; v.sM[s] = 0; v.srest[s] = 0; v.sstill[s] = 0; v.smv[s] = v.sring[s] = false;
        v.span[s] = panOf(key, lr); v.sgl[s] = -1; v.sgr[s] = 1;   // (11a: its gains are made at the next render)
        v.lastPlan = nullptr;   // (a new tone: work everything out again)
    }
    void initN(Voice& v, int s, uint32_t key, float, float lr) {
        v.nM[s] = 0; v.nmv[s] = v.nring[s] = false;
        v.nkey[s] = key; v.namp[s] = 0; v.nampT[s] = 0; v.ncut[s] = 1; v.nBR[s] = -1; v.nSR[s] = v.nSA[s] = v.nBA[s] = 0; v.ncents[s] = 0; v.nratio[s] = v.ncur[s] = std::exp2(lr); v.nwidth[s] = 0.5f;
        for (int j = 0; j < 4; j++) v.nic[s][j] = v.nic2[s][j] = 0;
        v.ngl2[s] = -1;
        v.ncurUsed[s] = -1; v.nwPrev[s] = -1;
        v.npan[s] = panOf(key, lr); v.ngl[s] = -1; v.ngr[s] = 1;
        v.lastPlan = nullptr;
    }

    // glide toward the targets; free oscillators that faded out; the voice's level keeper
    void smooth(Voice& v) {
        double power = 0;
        for (int i = 0; i < v.ns;) {
            if (!v.sseen[i] && v.samp[i] < 1e-5f && v.sM[i] <= 0) {   // gone: the last one takes its place
                const int l = --v.ns;
                if (i != l) {
                    v.lay.movedTo(false, l, i);
                    v.skey[i] = v.skey[l]; v.sre[i] = v.sre[l]; v.sim[i] = v.sim[l]; v.sc[i] = v.sc[l]; v.ss[i] = v.ss[l];
                    v.samp[i] = v.samp[l]; v.sampT[i] = v.sampT[l]; v.scents[i] = v.scents[l]; v.sratio[i] = v.sratio[l];
                    v.scur[i] = v.scur[l]; v.sph[i] = v.sph[l]; v.scut[i] = v.scut[l]; v.sseen[i] = v.sseen[l];
                    v.scurUsed[i] = v.scurUsed[l];
                    v.sBR[i] = v.sBR[l]; v.sSR[i] = v.sSR[l]; v.sBA[i] = v.sBA[l]; v.sSA[i] = v.sSA[l];
                    v.sw[i] = v.sw[l]; v.swc_[i] = v.swc_[l]; v.sws_[i] = v.sws_[l];
                    v.slay[i] = v.slay[l];
                    v.span[i] = v.span[l]; v.sgl[i] = v.sgl[l]; v.sgr[i] = v.sgr[l];
                    v.sre2[i] = v.sre2[l]; v.sim2[i] = v.sim2[l]; v.sc2[i] = v.sc2[l]; v.ss2[i] = v.ss2[l]; v.sgl2[i] = v.sgl2[l]; v.sgr2[i] = v.sgr2[l];
                    v.sw2[i] = v.sw2[l]; v.swc2_[i] = v.swc2_[l]; v.sws2_[i] = v.sws2_[l];
                    v.sharm[i] = v.sharm[l]; v.sfmg[i] = v.sfmg[l]; v.shg[i] = v.shg[l]; v.sfm[i] = v.sfm[l]; v.sM[i] = v.sM[l]; v.srest[i] = v.srest[l]; v.sstill[i] = v.sstill[l];
                    v.smv[i] = v.smv[l]; v.sring[i] = v.sring[l];
                }
                continue;
            }
            power += (double)v.sampT[i] * v.sampT[i];
            i++;
        }
        for (int i = 0; i < v.nn;) {
            if (!v.nseen[i] && v.namp[i] < 1e-5f && v.nM[i] <= 0) {
                const int l = --v.nn;
                if (i != l) {
                    v.lay.movedTo(true, l, i);
                    v.nkey[i] = v.nkey[l]; v.namp[i] = v.namp[l]; v.nampT[i] = v.nampT[l]; v.ncents[i] = v.ncents[l]; v.nratio[i] = v.nratio[l];
                    v.ncur[i] = v.ncur[l]; v.nph[i] = v.nph[l]; v.ncut[i] = v.ncut[l];
                    v.nwidth[i] = v.nwidth[l]; for (int j = 0; j < 4; j++) v.nic[i][j] = v.nic[l][j];
                    v.na1[i] = v.na1[l]; v.na2[i] = v.na2[l]; v.na3[i] = v.na3[l]; v.nk[i] = v.nk[l]; v.ngain[i] = v.ngain[l]; v.nseen[i] = v.nseen[l];
                    v.ncurUsed[i] = v.ncurUsed[l]; v.nwPrev[i] = v.nwPrev[l];
                    v.nBR[i] = v.nBR[l]; v.nSR[i] = v.nSR[l]; v.nBA[i] = v.nBA[l]; v.nSA[i] = v.nSA[l];
                    v.npan[i] = v.npan[l]; v.ngl[i] = v.ngl[l]; v.ngr[i] = v.ngr[l];
                    for (int j = 0; j < 4; j++) v.nic2[i][j] = v.nic2[l][j];
                    v.ngl2[i] = v.ngl2[l]; v.ngr2[i] = v.ngr2[l];
                    v.nM[i] = v.nM[l]; v.nmv[i] = v.nmv[l]; v.nring[i] = v.nring[l];
                }
                continue;
            }
            power += (double)v.nampT[i] * v.nampT[i];
            i++;
        }
        // HAND-PICKED level keeper: past the fundamental's own power, the voice is turned down so adds change colour,
        // not loudness (the limiter only catches what is left)
        const float normT = (float)(1 / std::sqrt(std::max(1.0, power)));
        if (v.snap) { v.norm = v.normPrev = normT; v.snap = 1; } else v.norm += (normT - v.norm) * kSmooth_;
    }

    // 11a: the per-sample loop of render, both sides: the same sines and bands, each summed into left and right by its gains
    // (12h, CPU: __restrict, the arrays never overlap, so the compiler works them LANES at a time as in the mono loop; without
    // it this loop ran 2-4x the mono one's time)
    // 15b FM: one carrier as rendered: its rotation (and SHIMMER's copy), level, gains, and its modulators' rotations
    // with their depths (gliding over the block)
    static constexpr int FMP = 2 * FM_GLIDE;
    struct FmR {
        int cs = 0, np = 0;
        float r = 1, y = 0, cc = 1, sn = 0, r2 = 1, y2 = 0, cc2 = 1, sn2 = 0, am = 0, da = 0, gl = 1, gr = 1, gl2 = 0, gr2 = 0;
        float mr[FMP], my[FMP], mc[FMP], ms[FMP], I[FMP], dI[FMP];
        uint8_t m[FMP];
    };
    int fmSetup(Voice& v, FmR* fr, bool* skip, float k, const float* lg, bool cp, bool st, float sg) const {
        int slotOf[SH_N + 1];
        for (int& x : slotOf) x = -1;
        for (int i = 0; i < v.ns; i++) {
            skip[i] = false;
            if (v.slay[i] == HARM && v.sharm[i] >= 1 && (slotOf[v.sharm[i]] < 0 || v.sseen[i])) slotOf[v.sharm[i]] = i;
        }
        float gAl = 1, gAr = 1, gBl = 0, gBr = 0;
        const bool one = cp && widthS_ <= 0;   // (WIDTH 0 with copies: each copy at its one place)
        if (one) { panGains((float)-SHIM_PAN, 1, gAl, gAr); panGains((float)SHIM_PAN, 1, gBl, gBr); gAl *= sg; gAr *= sg; gBl *= sg; gBr *= sg; }
        const int m = BLOCK;
        (void)m;
        int n = 0;
        auto carrier = [&](int c) -> FmR* {
            const int cs = slotOf[c];
            if (cs < 0) return nullptr;
            for (int i = 0; i < n; i++) if (fr[i].cs == cs) return &fr[i];
            if (n >= Voice::FMC_MAX) return nullptr;
            FmR& f = fr[n++];
            f.cs = cs; f.np = 0; skip[cs] = true;
            f.r = v.sre[cs]; f.y = v.sim[cs]; f.cc = v.sc[cs]; f.sn = v.ss[cs];
            f.r2 = v.sre2[cs]; f.y2 = v.sim2[cs]; f.cc2 = v.sc2[cs]; f.sn2 = v.ss2[cs];
            if (!v.sfm[cs]) {   // (25a: its level from here on uncut, the cut a filter over the sum: the same loudness at the change)
                v.sfm[cs] = true;
                if (v.scut[cs] > 0 && v.shg[cs] > 0) v.samp[cs] = std::min(v.samp[cs] * v.shg[cs] / v.scut[cs], std::max(v.samp[cs], v.sampT[cs] * lg[v.slay[cs]] * v.shg[cs]));
            }
            f.am = v.samp[cs];
            f.da = v.samp[cs] + (v.sampT[cs] * lg[v.slay[cs]] * v.shg[cs] - v.samp[cs]) * k;   // (the level it ends on; a step below)
            if (one) { f.gl = gAl; f.gr = gAr; f.gl2 = gBl; f.gr2 = gBr; }
            else if (st) { f.gl = v.sgl[cs] * sg; f.gr = v.sgr[cs] * sg; f.gl2 = cp ? v.sgl2[cs] * sg : 0; f.gr2 = cp ? v.sgr2[cs] * sg : 0; }
            else { f.gl = 1; f.gr = 0; f.gl2 = f.gr2 = 0; }
            return &f;
        };
        auto pair = [&](FmR* f, int mh, float I0, float I1) {
            if (!f || f->np >= FMP) return;
            const int ms = slotOf[mh];
            if (ms < 0) return;
            for (int q = 0; q < f->np; q++) if (f->m[q] == mh) { f->I[q] += I0; f->dI[q] += I1; return; }   // (dI holds the end for now)
            const int q = f->np++;
            f->m[q] = (uint8_t)mh; f->mr[q] = v.sre[ms]; f->my[q] = v.sim[ms]; f->mc[q] = v.sc[ms]; f->ms[q] = v.ss[ms];
            f->I[q] = I0; f->dI[q] = I1;
        };
        auto prevI = [&](int c, int mh) { for (int i = 0; i < v.nfo; i++) if (v.fmo[i].c == c) for (int q = 0; q < v.fmo[i].k; q++) if (v.fmo[i].m[q] == mh) return v.fmo[i].I[q]; return 0.f; };
        auto nowHas = [&](int c, int mh) { for (int i = 0; i < v.nfc; i++) if (v.fmc[i].c == c) for (int q = 0; q < v.fmc[i].k; q++) if (v.fmc[i].m[q] == mh) return true; return false; };
        for (int i = 0; i < v.nfc; i++) { FmR* f = carrier(v.fmc[i].c); for (int q = 0; q < v.fmc[i].k; q++) pair(f, v.fmc[i].m[q], prevI(v.fmc[i].c, v.fmc[i].m[q]), v.fmc[i].I[q]); }
        for (int i = 0; i < v.nfo; i++) for (int q = 0; q < v.fmo[i].k; q++)
            if (!nowHas(v.fmo[i].c, v.fmo[i].m[q])) pair(carrier(v.fmo[i].c), v.fmo[i].m[q], v.fmo[i].I[q], 0.f);   // (gone: fades out)
        // what this render plays, for the next one to glide from
        v.nfo = v.nfc;
        for (int i = 0; i < v.nfc; i++) v.fmo[i] = v.fmc[i];
        return n;
    }
    // (15f, DSP_OPTIMISATION.md 7) sin and cos of a share t of a turn: t brought to within a quarter of a half-turn, then
    // degree-7 / degree-8 polynomials (Reynolds' coefficients, within 5e-9; the table they replace: 3e-7). No table look-up,
    // so eight carriers run side by side in the CPU's wide registers.
    static inline void sinCosTurn(float t, float& s, float& c) {
        const float a = t * 2, r = std::floor(a + a + 0.5f), x = r * -0.5f + a, x2 = x * x;
        const int q = (int)r;
        float sp = -0x1.2f5992p-1f; sp = sp * x2 + 0x1.466b2p1f; sp = sp * x2 + -0x1.4abbecp2f; sp = sp * x2 + 0x1.921fb6p1f; sp *= x;
        float cp = 0x1.d684aap-3f; cp = cp * x2 + -0x1.55b7cep0f; cp = cp * x2 + 0x1.03c1b8p2f; cp = cp * x2 + -0x1.3bd3ccp2f; cp = cp * x2 + 1.f;
        const float s0 = (q & 1) ? cp : sp, c0 = (q & 1) ? sp : cp;
        s = (q & 2) ? -s0 : s0; c = ((q + 1) & 2) ? -c0 : c0;
    }
    // 15b FM, the carriers (15f: eight at a time, one per lane; a carrier with fewer modulators than its group's most
    // has silent ones, depth 0). Output differs from one carrier at a time by float rounding (null_test scenes 7, 8).
    void fmRender(Voice& v, FmR* fr, int nfr, float* out, float* outR, int m, const float* eb, bool cp, bool st, bool both) const {   // (both: a mono voice to both sides)
        constexpr float IT = 0.15915494f;   // 1 / (2 pi): radians to turns
        constexpr int N = 8;
        for (int g = 0; g < nfr; g += N) {
            const int nc = std::min(N, nfr - g);
            int np = 0;
            for (int i = 0; i < nc; i++) np = std::max(np, fr[g + i].np);
            alignas(32) float r[N], y[N], c[N], sn[N], r2[N], y2[N], c2[N], sn2[N], am[N], da[N], gl[N], gr[N], gl2[N], gr2[N];
            alignas(32) float mr[FMP][N], my[FMP][N], mc[FMP][N], ms[FMP][N], I[FMP][N], dI[FMP][N];
            for (int q = 0; q < N; q++) {
                if (q < nc) {
                    const FmR& f = fr[g + q];
                    r[q] = f.r; y[q] = f.y; c[q] = f.cc; sn[q] = f.sn; r2[q] = f.r2; y2[q] = f.y2; c2[q] = f.cc2; sn2[q] = f.sn2;
                    am[q] = f.am; da[q] = (f.da - f.am) / m; gl[q] = f.gl; gr[q] = f.gr; gl2[q] = f.gl2; gr2[q] = f.gr2;
                    for (int p = 0; p < np; p++) {
                        if (p < f.np) { mr[p][q] = f.mr[p]; my[p][q] = f.my[p]; mc[p][q] = f.mc[p]; ms[p][q] = f.ms[p]; I[p][q] = f.I[p]; dI[p][q] = (f.dI[p] - f.I[p]) / m; }
                        else { mr[p][q] = 1; my[p][q] = 0; mc[p][q] = 1; ms[p][q] = 0; I[p][q] = 0; dI[p][q] = 0; }
                    }
                } else {   // (an empty lane: silent)
                    r[q] = 1; y[q] = 0; c[q] = 1; sn[q] = 0; r2[q] = 1; y2[q] = 0; c2[q] = 1; sn2[q] = 0; am[q] = da[q] = 0;
                    gl[q] = gr[q] = gl2[q] = gr2[q] = 0;
                    for (int p = 0; p < np; p++) { mr[p][q] = 1; my[p][q] = 0; mc[p][q] = 1; ms[p][q] = 0; I[p][q] = 0; dI[p][q] = 0; }
                }
            }
            for (int j = 0; j < m; j++) {
                alignas(32) float u[N], oL[N], oR[N];
                for (int q = 0; q < N; q++) {   // (each loop over the lanes runs as one wide step)
                    const float rr = r[q] * c[q] - y[q] * sn[q], yy = r[q] * sn[q] + y[q] * c[q];
                    r[q] = rr; y[q] = yy; u[q] = 0;
                }
                for (int p = 0; p < np; p++)
                    for (int q = 0; q < N; q++) {
                        const float a = mr[p][q] * mc[p][q] - my[p][q] * ms[p][q], b = mr[p][q] * ms[p][q] + my[p][q] * mc[p][q];
                        mr[p][q] = a; my[p][q] = b;
                        u[q] += I[p][q] * b;
                        I[p][q] += dI[p][q];
                    }
                for (int q = 0; q < N; q++) {
                    float su, cu;
                    sinCosTurn(u[q] * IT, su, cu);
                    const float o = am[q] * (y[q] * cu + r[q] * su);
                    float o2 = 0;
                    if (cp) {
                        const float q2 = r2[q] * c2[q] - y2[q] * sn2[q], w2 = r2[q] * sn2[q] + y2[q] * c2[q];
                        r2[q] = q2; y2[q] = w2;
                        o2 = am[q] * (w2 * cu + q2 * su);
                    }
                    oL[q] = st ? o * gl[q] + o2 * gl2[q] : o; oR[q] = o * gr[q] + o2 * gr2[q];
                    am[q] += da[q];
                }
                float sl = 0, sr = 0;
                for (int q = 0; q < N; q++) { sl += oL[q]; sr += oR[q]; }
                out[j] += sl * eb[j];
                if (st) outR[j] += sr * eb[j]; else if (both) outR[j] += sl * eb[j];
            }
            for (int q = 0; q < nc; q++) {
                const FmR& f = fr[g + q];
                v.sre[f.cs] = r[q]; v.sim[f.cs] = y[q]; v.samp[f.cs] = f.da;   // (f.da: the level the stretch ends on)
                if (cp) { v.sre2[f.cs] = r2[q]; v.sim2[f.cs] = y2[q]; }
            }
        }
    }
    // CPU (15f, DSP_OPTIMISATION.md 3): the per-sample loops run tone-group outer, sample inner: a group's state stays in
    // registers for the whole stretch instead of going through memory every sample. (25b) Eight tones a step (V8: one wide
    // register on Intel, two on Apple Silicon), G such steps side by side, so the CPU always has independent work while a
    // step waits for the one before; each sample keeps 8 per-lane sums. Another order of adding than one tone after the
    // other: the output differs by float rounding only (null_test: > 120 dB under).
    typedef float V8 __attribute__((vector_size(32)));
    static inline void ld(V8& x, const float* p) { std::memcpy(&x, p, 32); }
    static inline void st8(float* p, const V8& x) { std::memcpy(p, &x, 32); }
    static inline float sum8(const V8& x) { return ((x[0] + x[4]) + (x[2] + x[6])) + ((x[1] + x[5]) + (x[3] + x[7])); }
    template <int G> __attribute__((noinline)) static void kSines(int m, float* re, float* im, const float* cc, const float* sn, float* am, const float* da, V8* acc) {
        V8 r[G], i[G], a[G], c[G], s[G], d[G];
        for (int g = 0; g < G; g++) { ld(r[g], re + 8 * g); ld(i[g], im + 8 * g); ld(a[g], am + 8 * g); ld(c[g], cc + 8 * g); ld(s[g], sn + 8 * g); ld(d[g], da + 8 * g); }
        for (int j = 0; j < m; j++) {
            V8 o = acc[j];
            for (int g = 0; g < G; g++) {
                const V8 x = r[g] * c[g] - i[g] * s[g], y = r[g] * s[g] + i[g] * c[g];
                r[g] = x; i[g] = y;
                o += y * a[g];
                a[g] += d[g];
            }
            acc[j] = o;
        }
        for (int g = 0; g < G; g++) { st8(re + 8 * g, r[g]); st8(im + 8 * g, i[g]); st8(am + 8 * g, a[g]); }
    }
    template <int G> __attribute__((noinline)) static void kSinesPan(int m, float* re, float* im, const float* cc, const float* sn, float* am, const float* da,
                                           const float* gl, const float* gr, V8* aL, V8* aR) {
        V8 r[G], i[G], a[G], c[G], s[G], d[G], l[G], h[G];
        for (int g = 0; g < G; g++) { ld(r[g], re + 8 * g); ld(i[g], im + 8 * g); ld(a[g], am + 8 * g); ld(c[g], cc + 8 * g); ld(s[g], sn + 8 * g); ld(d[g], da + 8 * g); ld(l[g], gl + 8 * g); ld(h[g], gr + 8 * g); }
        for (int j = 0; j < m; j++) {
            V8 oL = aL[j], oR = aR[j];
            for (int g = 0; g < G; g++) {
                const V8 x = r[g] * c[g] - i[g] * s[g], y = r[g] * s[g] + i[g] * c[g];
                r[g] = x; i[g] = y;
                const V8 o = y * a[g];
                oL += o * l[g]; oR += o * h[g];
                a[g] += d[g];
            }
            aL[j] = oL; aR[j] = oR;
        }
        for (int g = 0; g < G; g++) { st8(re + 8 * g, r[g]); st8(im + 8 * g, i[g]); st8(am + 8 * g, a[g]); }
    }
    // G groups of 8 noise bands (two Simper SVF band-passes each, normalised: k * band) on the noise w[j]; PAN false:
    // mono into aL, else panned into aL and aR
    struct Bands { float *b1, *b2, *b3, *b4; const float *a1, *a2, *a3, *kk, *ga; float* na; const float *dn, *gl, *gr; };
    template <bool PAN, int G> __attribute__((noinline)) static void kBands(int m, const float* w, const Bands& B, int at, V8* aL, V8* aR) {
        V8 z1[G], z2[G], z3[G], z4[G], a1[G], a2[G], a3[G], k[G], kg[G], n[G], d[G], l[G], h[G];
        for (int g = 0; g < G; g++) {
            const int o = at + 8 * g;
            ld(z1[g], B.b1 + o); ld(z2[g], B.b2 + o); ld(z3[g], B.b3 + o); ld(z4[g], B.b4 + o); ld(a1[g], B.a1 + o); ld(a2[g], B.a2 + o); ld(a3[g], B.a3 + o);
            ld(k[g], B.kk + o); ld(kg[g], B.ga + o); kg[g] *= k[g]; ld(n[g], B.na + o); ld(d[g], B.dn + o);
            if (PAN) { ld(l[g], B.gl + o); ld(h[g], B.gr + o); }
        }
        for (int j = 0; j < m; j++) {
            V8 oL = aL[j], oR = PAN ? aR[j] : V8{};
            for (int g = 0; g < G; g++) {
                V8 v3 = w[j] - z2[g], v1 = a1[g] * z1[g] + a2[g] * v3, v2 = z2[g] + a2[g] * z1[g] + a3[g] * v3;
                z1[g] = v1 + v1 - z1[g]; z2[g] = v2 + v2 - z2[g];
                v3 = k[g] * v1 - z4[g];
                v1 = a1[g] * z3[g] + a2[g] * v3;
                v2 = z4[g] + a2[g] * z3[g] + a3[g] * v3;
                z3[g] = v1 + v1 - z3[g]; z4[g] = v2 + v2 - z4[g];
                const V8 o = kg[g] * v1 * n[g];
                if (!PAN) oL += o; else { oL += o * l[g]; oR += o * h[g]; }
                n[g] += d[g];
            }
            aL[j] = oL;
            if (PAN) aR[j] = oR;
        }
        for (int g = 0; g < G; g++) { const int o = at + 8 * g; st8(B.b1 + o, z1[g]); st8(B.b2 + o, z2[g]); st8(B.b3 + o, z3[g]); st8(B.b4 + o, z4[g]); st8(B.na + o, n[g]); }
    }
    // the kernels over n tones (a multiple of 8)
    static void sines(int m, int n, float* re, float* im, const float* cc, const float* sn, float* am, const float* da, V8* acc) {
        int i = 0;
        for (; i + 24 <= n; i += 24) kSines<3>(m, re + i, im + i, cc + i, sn + i, am + i, da + i, acc);
        if (i + 16 <= n) { kSines<2>(m, re + i, im + i, cc + i, sn + i, am + i, da + i, acc); i += 16; }
        if (i < n) kSines<1>(m, re + i, im + i, cc + i, sn + i, am + i, da + i, acc);
    }
    static void sinesPan(int m, int n, float* re, float* im, const float* cc, const float* sn, float* am, const float* da, const float* gl, const float* gr, V8* aL, V8* aR) {
        int i = 0;
        for (; i + 16 <= n; i += 16) kSinesPan<2>(m, re + i, im + i, cc + i, sn + i, am + i, da + i, gl + i, gr + i, aL, aR);
        for (; i < n; i += 8) kSinesPan<1>(m, re + i, im + i, cc + i, sn + i, am + i, da + i, gl + i, gr + i, aL, aR);
    }
    template <bool PAN> static void bands(int m, const float* w, const Bands& B, int i, int end, V8* aL, V8* aR) {
        for (; i + 24 <= end; i += 24) kBands<PAN, 3>(m, w, B, i, aL, aR);
        if (i + 16 <= end) { kBands<PAN, 2>(m, w, B, i, aL, aR); i += 16; }
        if (i < end) kBands<PAN, 1>(m, w, B, i, aL, aR);
    }
    // the voice's noise this stretch, sample by sample (the same draws as before; w2: SHIMMER's second copy's noise)
    static void noiseRun(Voice& v, int m, bool two, float nc, float ns, float* w1, float* w2) {
        for (int j = 0; j < m; j++) {
            v.noise ^= v.noise << 13; v.noise ^= v.noise >> 17; v.noise ^= v.noise << 5;
            w1[j] = (float)((int32_t)v.noise) * (1.0f / 2147483648.0f);
            if (two) {
                v.noise2 ^= v.noise2 << 13; v.noise2 ^= v.noise2 >> 17; v.noise2 ^= v.noise2 << 5;
                w2[j] = w1[j] * nc + (float)((int32_t)v.noise2) * (1.0f / 2147483648.0f) * ns;
            }
        }
    }


    // CPU (build 04f): the tones far too quiet to hear (QUIET_DB under the voice's loudest, now and at the end of this
    // stretch) only turn their phase once for the stretch; the rest are packed together and worked LANES at a time
    // (the CPU's wide instructions: the same sum on several tones in one step).
    // 11a: WIDTH above 0 renders both sides (each tone by its own two gains); at 0 the one mono sum, as before
    void render(Voice& v, float* out, float* outR, int m) {
        constexpr int LANES = 8;
        // (12h: room for SHIMMER's second copy after the first: sines from ps8 on, bands from pn8 on)
        alignas(32) float re[2 * MAXS], im[2 * MAXS], cc[2 * MAXS], sn[2 * MAXS], am[2 * MAXS], da[2 * MAXS];
        alignas(32) float b1[2 * MAXN], b2[2 * MAXN], b3[2 * MAXN], b4[2 * MAXN], a1[2 * MAXN], a2[2 * MAXN], a3[2 * MAXN], kk[2 * MAXN],
                          ga[2 * MAXN], na[2 * MAXN], dn[2 * MAXN];
        alignas(32) float sgl[2 * MAXS], sgr[2 * MAXS], ngl[2 * MAXN], ngr[2 * MAXN];
        float eb[BLOCK];   // (15b) each sample's envelope times level, for the FM carriers played after
        int idxS[MAXS], idxN[MAXN];
        const bool cp = v.shOn;   // (12h: SHIMMER's two copies, always both sides)
        const bool st = widthS_ > 0 || cp;
        if (st) {   // the tones' gains: all again when WIDTH moved or the copies came or went, else only the new tones'
            const int pc = cp ? 1 : 0;
            const bool all = v.panW != widthS_ || v.panC != pc;
            v.panW = widthS_; v.panC = pc;
            auto cl = [](float u) { return std::max(-1.f, std::min(1.f, u)); };
            for (int i = 0; i < v.ns; i++) if (all || v.sgl[i] < 0 || (cp && v.sgl2[i] < 0)) {
                if (!cp) panGains(v.span[i], widthS_, v.sgl[i], v.sgr[i]);
                else {   // (12h: each copy SHIM_PAN to its side of the tone's own place)
                    const float u = v.span[i] * widthS_;
                    panGains(cl(u - (float)SHIM_PAN), 1, v.sgl[i], v.sgr[i]); panGains(cl(u + (float)SHIM_PAN), 1, v.sgl2[i], v.sgr2[i]);
                }
            }
            for (int i = 0; i < v.nn; i++) if (all || v.ngl[i] < 0 || (cp && v.ngl2[i] < 0)) {
                if (!cp) panGains(v.npan[i], widthS_, v.ngl[i], v.ngr[i]);
                else {
                    const float u = v.npan[i] * widthS_;
                    panGains(cl(u - (float)SHIM_PAN), 1, v.ngl[i], v.ngr[i]); panGains(cl(u + (float)SHIM_PAN), 1, v.ngl2[i], v.ngr2[i]);
                }
            }
        }
        const float shimC = std::max(0.f, std::min((float)SHIMMER_MAX, shimmerCt.load()));
        const float sg = cp ? shimLevel(shimC) : 1.f;   // (12h: the copies' level)
        // (12h: the second copy's noise: the first's at 0, its own from SHIM_EQ_CT on, as the copies' level rises)
        const float nf = std::max(0.f, std::min(1.f, shimC / (float)SHIM_EQ_CT)), nth = 1.5707963f * nf * nf * (3 - 2 * nf);
        const float ncs = std::cos(nth), nsn = std::sin(nth);
        // 09c (user 12-09: "not hit instantly, even though attack is 0"; measured ~10-15 ms to full level): a new note's
        // tones start at their levels instead of gliding up from 0 over SMOOTH_S; the AMP envelope (at least ENV_MIN_S,
        // RULEBOOK: every fade S-shaped, at least 3 ms) is the onset. Changes while a note sounds still glide.
        const float k = v.snap == 1 ? 1.f : kSmooth_ * m / BLOCK;
        if (v.snap == 1) v.snap = 0;
        // the layer envelopes (08a): each oscillator's target times its layer's gain this block (the dominance cap and the
        // level keeper stay on the timbre's own levels: the envelopes shape on purpose)
        const float* lg = v.lg;
        float loud = 0;
        // 15b FM: the carriers are played on their own (below), each from its rotation, its phase pushed by its modulators'
        // (their rotations copied here, before the quiet tones turn theirs by the whole stretch)
        FmR fr[Voice::FMC_MAX];
        int nfr = 0;
        bool fmSkip[MAXS];
        if (v.nfc || v.nfo) nfr = fmSetup(v, fr, fmSkip, k, lg, cp, st, sg);
        for (int i = 0; i < v.ns; i++) if (v.sfm[i] && !(nfr && fmSkip[i])) { v.sfm[i] = false; if (v.shg[i] > 0) v.samp[i] *= v.scut[i] / v.shg[i]; }   // (25a: a carrier no more: cut by its own level again)
        for (int i = 0; i < v.ns; i++) loud = std::max(loud, std::max(v.samp[i], v.sampT[i] * lg[v.slay[i]] * v.scut[i]));
        for (int i = 0; i < v.nn; i++) loud = std::max(loud, std::max(v.namp[i], v.nampT[i] * lg[NOISE] * v.ncut[i]));
        const float quiet = quietSkip ? loud * QUIET_GAIN : -1.f;
        int ps = 0, pn = 0;
        for (int i = 0; i < v.ns; i++) {
            if (nfr && fmSkip[i]) continue;
            const float to = v.samp[i] + (v.sampT[i] * lg[v.slay[i]] * v.scut[i] - v.samp[i]) * k;
            if (v.samp[i] <= quiet && to <= quiet) {   // turn its phase by the whole stretch at once, glide its level
                float cr = v.sc[i], ci = v.ss[i], rr = 1, ri = 0;   // (c + i s)^m by squaring
                for (int e = m; e > 0; e >>= 1) {
                    if (e & 1) { const float t = rr * cr - ri * ci; ri = rr * ci + ri * cr; rr = t; }
                    const float t = cr * cr - ci * ci; ci = 2 * cr * ci; cr = t;
                }
                const float r2 = v.sre[i] * rr - v.sim[i] * ri, i2 = v.sre[i] * ri + v.sim[i] * rr;
                v.sre[i] = r2; v.sim[i] = i2; v.samp[i] = to;
                if (cp) {   // (12h: the second copy's phase too)
                    float cr2 = v.sc2[i], ci2 = v.ss2[i], rr2 = 1, ri2 = 0;
                    for (int e = m; e > 0; e >>= 1) {
                        if (e & 1) { const float t = rr2 * cr2 - ri2 * ci2; ri2 = rr2 * ci2 + ri2 * cr2; rr2 = t; }
                        const float t = cr2 * cr2 - ci2 * ci2; ci2 = 2 * cr2 * ci2; cr2 = t;
                    }
                    const float r3 = v.sre2[i] * rr2 - v.sim2[i] * ri2, i3 = v.sre2[i] * ri2 + v.sim2[i] * rr2;
                    v.sre2[i] = r3; v.sim2[i] = i3;
                }
                continue;
            }
            idxS[ps] = i; re[ps] = v.sre[i]; im[ps] = v.sim[i]; cc[ps] = v.sc[i]; sn[ps] = v.ss[i]; am[ps] = v.samp[i];
            da[ps] = (to - v.samp[i]) / m;
            if (st) { sgl[ps] = v.sgl[i] * sg; sgr[ps] = v.sgr[i] * sg; }
            ps++;
        }
        const int ps8 = (ps + LANES - 1) / LANES * LANES;
        for (int i = ps; i < ps8; i++) { re[i] = im[i] = am[i] = da[i] = 0; cc[i] = 1; sn[i] = 0; sgl[i] = sgr[i] = 0; }
        int psT = ps8;
        if (cp) {   // (12h) the second copy: its own rotation, coefficients and gains; the same levels
            for (int p = 0; p < ps8; p++) {
                const int x = ps8 + p;
                if (p < ps) { const int i = idxS[p]; re[x] = v.sre2[i]; im[x] = v.sim2[i]; cc[x] = v.sc2[i]; sn[x] = v.ss2[i]; sgl[x] = v.sgl2[i] * sg; sgr[x] = v.sgr2[i] * sg; }
                else { re[x] = im[x] = 0; cc[x] = 1; sn[x] = 0; sgl[x] = sgr[x] = 0; }
                am[x] = am[p]; da[x] = da[p];
            }
            psT = 2 * ps8;
        }
        for (int i = 0; i < v.nn; i++) {
            const float to = v.namp[i] + (v.nampT[i] * lg[NOISE] * v.ncut[i] - v.namp[i]) * k;
            if (v.namp[i] <= quiet && to <= quiet) {   // a band this quiet rests (its filters start again from silence)
                for (int j = 0; j < 4; j++) v.nic[i][j] = 0;
                v.namp[i] = to;
                continue;
            }
            idxN[pn] = i; b1[pn] = v.nic[i][0]; b2[pn] = v.nic[i][1]; b3[pn] = v.nic[i][2]; b4[pn] = v.nic[i][3];
            a1[pn] = v.na1[i]; a2[pn] = v.na2[i]; a3[pn] = v.na3[i]; kk[pn] = v.nk[i]; ga[pn] = v.ngain[i];
            na[pn] = v.namp[i]; dn[pn] = (to - v.namp[i]) / m;
            if (st) { ngl[pn] = v.ngl[i] * sg; ngr[pn] = v.ngr[i] * sg; }
            pn++;
        }
        const int pn8 = (pn + LANES - 1) / LANES * LANES;
        for (int i = pn; i < pn8; i++) { b1[i] = b2[i] = b3[i] = b4[i] = a1[i] = a2[i] = a3[i] = kk[i] = ga[i] = na[i] = dn[i] = 0; ngl[i] = ngr[i] = 0; }
        int pnT = pn8;
        if (cp) {   // (12h) the second copy of the bands: the same filters, their own states (and noise, in renderStereo)
            for (int p = 0; p < pn8; p++) {
                const int x = pn8 + p;
                a1[x] = a1[p]; a2[x] = a2[p]; a3[x] = a3[p]; kk[x] = kk[p]; ga[x] = ga[p]; na[x] = na[p]; dn[x] = dn[p];
                if (p < pn) { const int i = idxN[p]; b1[x] = v.nic2[i][0]; b2[x] = v.nic2[i][1]; b3[x] = v.nic2[i][2]; b4[x] = v.nic2[i][3]; ngl[x] = v.ngl2[i] * sg; ngr[x] = v.ngr2[i] * sg; }
                else { b1[x] = b2[x] = b3[x] = b4[x] = 0; ngl[x] = ngr[x] = 0; }
            }
            pnT = 2 * pn8;
        }
        EnvP ap;
        ap.a = secsA(aA.load()); ap.d = secs(aD.load()); ap.r = secs(aR.load());
        auto g01 = [](float x) { return std::max(0.f, std::min(1.f, x)); };
        ap.init = g01(aInit.load()); ap.peak = g01(aPeak.load()); ap.sus = g01(aS.load()); ap.end = g01(aEnd.load());
        ap.ca = aCa.load(); ap.cd = aCd.load(); ap.cr = aCr.load();
        ap.tail = secs((float)AMP_TAIL_S);
        // the level keeper's gain glides per sample across the block (a step every 32 samples made faint tones at
        // multiples of 44.1 kHz / 32 = 1378 Hz: the user's 03c recording; offline 26 dB lower once ramped)
        const float level0 = (float)VOICE_LEVEL * v.velGPrev * v.normPrev, level1 = (float)VOICE_LEVEL * v.velG * v.norm;
        const float dl = (level1 - level0) / m;
        float level = level0;
        // (15f) the sums sample by sample and lane by lane, filled group by group (see kSines); then the envelope per sample
        V8 aA[BLOCK], aB[BLOCK];
        float w1[BLOCK], w2[BLOCK];
        for (int j = 0; j < m; j++) aA[j] = V8{};
        if (cp || st) for (int j = 0; j < m; j++) aB[j] = V8{};
        const Bands bd{b1, b2, b3, b4, a1, a2, a3, kk, ga, na, dn, ngl, ngr};
        if (cp && widthS_ <= 0) {   // (12h, CPU) WIDTH 0: every tone of a copy sits at the copy's one place, so each copy is
                                    // one mono sum, placed once a sample (the per-tone gains cost twice the time)
            float gAl, gAr, gBl, gBr;
            panGains((float)-SHIM_PAN, 1, gAl, gAr); panGains((float)SHIM_PAN, 1, gBl, gBr);
            gAl *= sg; gAr *= sg; gBl *= sg; gBr *= sg;
            sines(m, ps8, re, im, cc, sn, am, da, aA);
            sines(m, ps8, re + ps8, im + ps8, cc + ps8, sn + ps8, am + ps8, da + ps8, aB);
            if (v.nn) {
                noiseRun(v, m, true, ncs, nsn, w1, w2);
                bands<false>(m, w1, bd, 0, pn8, aA, nullptr);
                bands<false>(m, w2, bd, pn8, pnT, aB, nullptr);
            }
            for (int j = 0; j < m; j++) {
                const float sA = sum8(aA[j]), sB = sum8(aB[j]);
                const float e = v.amp.step(1, ap, kHold1_) * level;
                eb[j] = e;
                out[j] += (sA * gAl + sB * gBl) * e; outR[j] += (sA * gAr + sB * gBr) * e;
                level += dl;
            }
        }
        else if (st) {   // (11a) WIDTH above 0 (or the copies at any WIDTH): each tone by its own two gains
            sinesPan(m, psT, re, im, cc, sn, am, da, sgl, sgr, aA, aB);
            if (v.nn) {
                const int pnA8 = cp ? pn8 : -1;   // (12h: SHIMMER's second copy of the bands, from pn8 on: its own noise)
                noiseRun(v, m, pnA8 >= 0, ncs, nsn, w1, w2);
                bands<true>(m, w1, bd, 0, pn8, aA, aB);
                if (pnA8 >= 0) bands<true>(m, w2, bd, pn8, pnT, aA, aB);
            }
            for (int j = 0; j < m; j++) {
                const float sl = sum8(aA[j]), sr = sum8(aB[j]);
                const float e = v.amp.step(1, ap, kHold1_);
                eb[j] = e * level;
                out[j] += sl * e * level; outR[j] += sr * e * level;
                level += dl;
            }
        }
        else {
            sines(m, ps8, re, im, cc, sn, am, da, aA);
            if (v.nn) {   // (the noise runs on even while every band rests: the same noise as before)
                noiseRun(v, m, false, 1, 0, w1, w2);
                bands<false>(m, w1, bd, 0, pn8, aA, nullptr);
            }
            for (int j = 0; j < m; j++) {
                const float s = sum8(aA[j]);
                // the volume envelope (AMP)
                const float e = v.amp.step(1, ap, kHold1_);
                eb[j] = e * level;
                out[j] += s * e * level;
                level += dl;
            }
        }
        if (nfr) {   // (25a: apart, for HARMONIC's cuts; with none, straight in)
            if (fmCut_.on()) { if (!fmBus_) { fmBus_ = true; std::memset(fmL_, 0, sizeof fmL_); std::memset(fmR_, 0, sizeof fmR_); } fmRender(v, fr, nfr, fmL_, fmR_, m, eb, cp, st, true); }
            else fmRender(v, fr, nfr, out, outR, m, eb, cp, st, false);
        }
        for (int p = 0; p < ps; p++) { const int i = idxS[p]; v.sre[i] = re[p]; v.sim[i] = im[p]; v.samp[i] = am[p]; }   // (both paths)
        for (int p = 0; p < pn; p++) {
            const int i = idxN[p];
            v.nic[i][0] = b1[p]; v.nic[i][1] = b2[p]; v.nic[i][2] = b3[p]; v.nic[i][3] = b4[p]; v.namp[i] = na[p];
        }
        if (cp) {   // (12h) the second copy's states
            for (int p = 0; p < ps; p++) { const int i = idxS[p]; v.sre2[i] = re[ps8 + p]; v.sim2[i] = im[ps8 + p]; }
            for (int p = 0; p < pn; p++) { const int i = idxN[p]; for (int j = 0; j < 4; j++) v.nic2[i][j] = (j == 0 ? b1 : j == 1 ? b2 : j == 2 ? b3 : b4)[pn8 + p]; }
        }
        v.normPrev = v.norm; v.velGPrev = v.velG;
        for (int i = 0; i < v.ns; i++) {   // keep each rotation on the unit circle
            const float g = 1.5f - 0.5f * (v.sre[i] * v.sre[i] + v.sim[i] * v.sim[i]);
            v.sre[i] *= g; v.sim[i] *= g;
        }
        if (cp) for (int i = 0; i < v.ns; i++) {
            const float g = 1.5f - 0.5f * (v.sre2[i] * v.sre2[i] + v.sim2[i] * v.sim2[i]);
            v.sre2[i] *= g; v.sim2[i] *= g;
        }
        if (!v.held && v.amp.stage == 4) { v.sounding = false; v.ns = 0; v.nn = 0; }
    }
};

}  // namespace sh
