// Sshaper: the audio engine. Plays chords (8 voices) of the sound the brain's plans describe, sine by sine and band
// by band, each tone with its own wobble. The audio thread runs Engine::process: it never allocates, locks or frees.
//
// Threads (RULEBOOK "C++ engines and threads"):
//   main -> audio: notes (a ring of events), plans (the two lines, the previews, the EQ curve: handed over by pointer
//   in a command ring; the old pointer comes back through the trash ring and is freed on the main thread: collect()),
//   and continuous values as atomics (cursors, preview strength, tempo, the dials).
//   audio -> main: each voice's positions on the two lines (atomics), for the line display.
//
// What a voice hears, every control block (32 samples):
//   a circle is held          -> the preview at the pull's strength, both lines at their cursors (everyone hears
//                                what is being shaped)
//   else, per line (timbre, movement; each has its own mode, build 05a):
//        Drag                 -> the line at its cursor (glided)
//        Road (2+ markers)    -> the line along the markers, from the note's start, each leg in its tempo-synced time
//        Sequence (1+ steps)  -> this note's step: a point, or a short road travelled during the note; one new note
//                                steps both lines (agreed 12-04)
// Then, per tone: the layer's note following (inharmonic and noise, toward the anchor), the harmonic stretch, the
// TONE levels and tilt, the wobble, the EQ curve and the filter (its cutoff moved by the filter envelope), the
// dominance cap and the fundamental's ducking; per sample the volume envelope (AMP).
// Oscillators are keyed by block id, so a block that carries on (a glide, a commit, a new plan) keeps its phase;
// a block that leaves fades out, one that arrives fades in (levels and cents are smoothed: 5 ms).
#pragma once
#include "brain.h"
#include "plan.h"
#include "ring.h"

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace sh {

constexpr int VOICES = 8;          // HAND-PICKED: chords of up to 8 notes
constexpr int MAXS = 256;          // HAND-PICKED: sines a voice plays at most (the quietest beyond are not played)
constexpr int MAXN = 48;           // HAND-PICKED: noise bands a voice plays at most
constexpr int MAXE = 1024;         // HAND-PICKED: plan entries a voice remembers its oscillator for (a hint, not a cap)
constexpr int BLOCK = 32;          // control block, samples
constexpr double SMOOTH_S = 0.005;  // levels and cents glide over ~5 ms (RULEBOOK: fades >= 3 ms)
constexpr double VOICE_LEVEL = 0.18;   // HAND-PICKED: the fundamental of one note at full velocity, -15 dBFS
constexpr double LIMIT = 0.89, LIMIT_REL_S = 0.08;   // BUILD.md 1 (approved): -1 dBFS ceiling, instant attack, 80 ms release
constexpr double DUCK_FROM = -20, DUCK_PER = 2, DUCK_MAX = 12, DUCK_S = 0.05;   // agreed (12-04, user's OK on the
                                   // proposal; numbers hand-picked there): the fundamental ducks under a rich sound
constexpr double STEP_CHORD_S = 0.015;   // HAND-PICKED: notes within 15 ms are one chord: one sequence step
constexpr double ENV_MIN_S = 0.003;      // RULEBOOK: every fade at least 3 ms
constexpr double SWELL_LO = 0.15;        // HAND-PICKED: a swell takes a wobble down to 15 % of its depth ("stronger
                                         // over-time dips", user 12-04), then back up to all of it
// the EQ (agreed 12-04): a curve over pitch measured from the played note
constexpr double EQ_LO = -4, EQ_HI = 12;  // octaves from the note the curve table covers
constexpr int EQ_N = 513;                 // table points (1/32 octave)
constexpr double EQ_SHELF_K = 4;          // HAND-PICKED: shelves turn over about one octave (the mockup's curve)
constexpr double EQ_BUMP_W = 0.6;         // HAND-PICKED: a bump is +-0.6 octave wide (1/e), as drawn in the mockup
constexpr double FILTER_SLOPE = 12;       // HAND-PICKED: the filter takes 12 dB per octave above its cutoff
constexpr double FILTER_RES_DB = 12, FILTER_RES_W = 0.25;   // HAND-PICKED: full resonance = a +12 dB bump, +-1/4 octave
constexpr double FILTER_OFF = 10;         // a cutoff 10 octaves above the note (or more) = the filter is open
// the tilt (user 12-04: the high end goes first): a slope of S dB per octave that starts at a corner, and the corner
// comes down from 2^7 = the 128th harmonic toward the fundamental as |S| grows (at -12 dB/oct it starts at once)
constexpr double TILT_CUT_MAX = 12, TILT_BOOST_MAX = 6, TILT_CORNER_OCT = 7;   // HAND-PICKED (05a, to try)
// harmonic stretch (agreed 12-04): one dial, +-2 semitones at the 8th harmonic: ratio n -> n^(1 + st / 36)

enum Mode { DRAG = 0, ROADM = 1, SEQ = 2 };
enum Order { UP = 0, DOWN = 1, RANDOM = 2 };

struct LanePlay {   // how notes travel one line (the line display's markers and steps)
    int mode = DRAG;
    float road[32]; float roadBeats[32]; int nroad = 0;            // markers (positions) and each leg's time
    struct Step { float a, b, beats; } steps[64]; int nsteps = 0;  // b < 0: a point
};
struct PlayData { LanePlay lane[2]; int order = UP; };   // immutable once sent

struct EqTable { float db[EQ_N]; };   // the EQ curve (without the filter), dB at EQ_LO + i / 32 octaves from the note

struct Cmd { int type; void* ptr; };
enum CmdType { SET_LINE = 1, SET_PREVIEW = 2, SET_PLAY = 3, SET_MLINE = 4, SET_MPREVIEW = 5, SET_EQ = 6, NCMD = 7 };
constexpr uintptr_t EMPTY = 1;   // a mailbox with nothing new (no real pointer is odd)
struct PreviewData { Plan plan; };
struct MovePreviewData { MovePlan plan; };
struct Ev { uint8_t on, note, vel; };

inline float curveAt(uint32_t seed, double u) {   // a tone's fixed smooth random curve, -1..1, a turn per unit
    const double k = std::floor(u), f = u - k;
    auto rnd = [&](int64_t i) { return (float)(hash01(seed, (uint32_t)(i * 2654435761u)) * 2 - 1); };
    const float a = rnd((int64_t)k), b = rnd((int64_t)k + 1);
    const float s = (float)(f * f * (3 - 2 * f));
    return a + (b - a) * s;
}
inline float ss(float x) { return x * x * (3 - 2 * x); }

// an envelope: attack from where it is to the peak, decay to the hold, hold, release to the end (S-shaped segments)
struct Env {
    int stage = 4;          // 0 attack, 1 decay, 2 hold, 3 release, 4 idle
    float u = 0, from = 0, val = 0;
    void on() { stage = 0; u = 0; from = val; }
    void off() { stage = 3; u = 0; from = val; }
    // n samples on; a, d, r in samples
    float step(float n, float a, float d, float r, float peak, float hold, float end, float kHold) {
        switch (stage) {
        case 0: u += n / a; if (u >= 1) { stage = 1; u = 0; val = peak; } else val = from + (peak - from) * ss(u); break;
        case 1: u += n / d; if (u >= 1) { stage = 2; val = hold; } else val = peak + (hold - peak) * ss(u); break;
        case 2: val += (hold - val) * kHold; break;   // the hold may move (a dial): it glides
        case 3: u += n / r; if (u >= 1) { stage = 4; val = end; } else val = from + (end - from) * ss(u); break;
        default: val = end;
        }
        return val;
    }
};

struct Lane {   // where a voice is on one line (copied at note-on: a later PlayData change does not move a sounding note)
    int src = DRAG;
    float path[32], beats[32]; int npath = 0;
    float stepA = 0, stepB = -1, stepBeats = 1;
};

struct Voice {
    // the note
    bool held = false, sounding = false;
    int note = 0;
    float vel = 0;
    uint64_t age = 0, start = 0;   // start: the sample the note began on
    Env amp, filt;                 // the volume envelope (per sample) and the filter's (per control block)
    Lane lane[2];
    float pos[2] = {0, 0};
    // sines (structure of arrays)
    int ns = 0;
    uint32_t skey[MAXS]; float sre[MAXS], sim[MAXS], sc[MAXS], ss[MAXS], samp[MAXS], sampT[MAXS], scents[MAXS], sratio[MAXS], scur[MAXS];
    double sph[MAXS];              // each tone's place on its wobble curves (turns)
    bool sseen[MAXS];
    // noise bands
    int nn = 0;
    uint32_t nkey[MAXN]; float namp[MAXN], nampT[MAXN], ncents[MAXN], nratio[MAXN], ncur[MAXN], nwidth[MAXN];
    float nic[MAXN][4], na1[MAXN], na2[MAXN], na3[MAXN], nk[MAXN], ngain[MAXN];
    double nph[MAXN];
    bool nseen[MAXN];
    int16_t hint[MAXE];            // plan entry -> its oscillator last time (sines and bands; -1: none)
    float norm = 1, normPrev = 1;  // the level keeper (normPrev: where the last stretch ended; the gain ramps from there)
    float duck = 0;                // the fundamental's ducking, dB (glided)
    bool duckFresh = true;         // a new note starts at its ducking (no bump from 0 dB on the attack)
    uint32_t noise = 12345;
};

class Engine {
public:
    Ring<Ev, 512> events;
    Ring<Cmd, 64> trash;
    std::atomic<float> cursor{0}, mcursor{0}, previewT{0}, bpm{120};
    std::atomic<int> cursorJumps{0}, mcursorJumps{0};   // counted up when a cursor moves by a commit or an undo: no glide then
    // TONE (agreed 12-03, mockup v05; round 3: the first dial is the inharmonic layer's level): the inharmonic and the
    // noise layer's level, the tilt across the harmonics (dB per octave, past its corner), the harmonic stretch
    // (semitones at the 8th harmonic); the fundamental itself is never moved
    std::atomic<float> inhDb{0}, noiseDb{0}, tiltDb{0}, stretchSt{0};
    // FOLLOW (agreed 12-04): how much the inharmonic and the noise layer follow the note (0.05 .. 1), toward the anchor
    std::atomic<float> followInh{1}, followNoise{1}, anchorHz{110};
    // the filter (agreed 12-04): its cutoff in octaves above the note (FILTER_OFF: open) and its resonance (0..1); the
    // filter envelope moves the cutoff per note: start and hold in octaves from the cutoff, times in seconds
    std::atomic<float> filterOct{(float)FILTER_OFF}, filterRes{0};
    std::atomic<float> fStart{0}, fHold{0}, fA{0.005f}, fD{0.3f}, fR{0.2f};
    // the volume envelope (AMP, agreed 12-04): seconds, and the sustain as a gain (0..1)
    std::atomic<float> aA{0.005f}, aD{0.3f}, aS{1}, aR{0.08f};
    std::atomic<float> voicePos[VOICES], voiceMPos[VOICES];
    std::atomic<int> voiceOn[VOICES];

    Engine() {
        for (int i = 0; i < VOICES; i++) { voicePos[i] = 0; voiceMPos[i] = 0; voiceOn[i] = 0; voices_[i].noise = 0x1234567u + 77777u * i; }
    }
    ~Engine() {
        for (int t = 1; t < NCMD; t++) { const uintptr_t m = mail_[t].exchange(EMPTY); if (m != EMPTY && m) dispose(t, (void*)m); }
        collect();
        delete line_; delete preview_; delete play_; delete mline_; delete mpreview_; delete eq_; }

    void prepare(double sr) {
        sr_ = sr > 0 ? sr : 48000;
        kSmooth_ = (float)(1 - std::exp(-BLOCK / (SMOOTH_S * sr_)));
        kDuck_ = (float)(1 - std::exp(-BLOCK / (DUCK_S * sr_)));
        kHold1_ = (float)(1 - std::exp(-1 / (SMOOTH_S * sr_)));
        limRel_ = (float)(1 - std::exp(-1 / (LIMIT_REL_S * sr_)));
    }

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
        else if (type == SET_MPREVIEW) delete (MovePreviewData*)p;
        else if (type == SET_EQ) delete (EqTable*)p;
    }

    // ---- audio thread
    void process(float* outL, float* outR, int n) {
        for (int type = 1; type < NCMD; type++) {
            const uintptr_t got = mail_[type].exchange(EMPTY);
            if (got == EMPTY) continue;
            void* p = (void*)got;
            void* old = nullptr;
            if (type == SET_LINE) { old = line_; line_ = (LineData*)p; }
            else if (type == SET_PREVIEW) { old = preview_; preview_ = (PreviewData*)p; }
            else if (type == SET_PLAY) { old = play_; play_ = (PlayData*)p; seqStep_[0] = seqStep_[1] = -1; }
            else if (type == SET_MLINE) { old = mline_; mline_ = (MoveLineData*)p; }
            else if (type == SET_MPREVIEW) { old = mpreview_; mpreview_ = (MovePreviewData*)p; }
            else if (type == SET_EQ) { old = eq_; eq_ = (EqTable*)p; }
            if (old && !trash.push({type, old})) leaked_++;   // (never: at most 6 a block, drained every 40 ms)
        }
        Ev e;
        while (events.pop(e)) e.on ? startNote(e.note, e.vel) : stopNote(e.note);
        for (int i = 0; i < n; i++) { outL[i] = 0; }
        int done = 0;
        while (done < n) {
            if (phase_ == 0) control();
            const int m = std::min(n - done, BLOCK - phase_);
            for (Voice& v : voices_) if (v.sounding) render(v, outL + done, m);
            phase_ = (phase_ + m) % BLOCK;
            done += m;
            clock_ += m;
        }
        for (int i = 0; i < n; i++) {   // the safety limiter (BUILD.md 1)
            const float a = std::fabs(outL[i]);
            if (a * lim_ > LIMIT) lim_ = (float)LIMIT / a;
            else lim_ += (1 - lim_) * limRel_;
            const float y = outL[i] * lim_;
            outL[i] = y; outR[i] = y;
        }
    }

    int leaked() const { return leaked_; }
    const Voice& voice(int i) const { return voices_[i]; }

    // the EQ curve without the filter (main thread builds it: Controller::setEq)
    static float eqDb(double o, const double* p) {   // p: low shelf oct, dB; bump 1 oct, dB; bump 2 oct, dB; high shelf oct, dB
        double d = p[1] / (1 + std::exp(EQ_SHELF_K * (o - p[0])));
        d += p[3] * std::exp(-((o - p[2]) / EQ_BUMP_W) * ((o - p[2]) / EQ_BUMP_W));
        d += p[5] * std::exp(-((o - p[4]) / EQ_BUMP_W) * ((o - p[4]) / EQ_BUMP_W));
        d += p[7] / (1 + std::exp(-EQ_SHELF_K * (o - p[6])));
        return (float)d;
    }
    // the filter's part at x octaves above its cutoff
    static float filterDb(float x, float res) {
        float d = x > 0 ? -(float)FILTER_SLOPE * x : 0;
        if (res > 0 && x > -1 && x < 1) d += res * (float)FILTER_RES_DB * std::exp(-(x / (float)FILTER_RES_W) * (x / (float)FILTER_RES_W));
        return d;
    }
    // the tilt's part for a harmonic lr octaves above the fundamental
    static float tiltPart(float lr, float S) {
        if (S == 0) return 0;
        const float c = (float)TILT_CORNER_OCT * (1 - std::fabs(S) / (float)(S < 0 ? TILT_CUT_MAX : TILT_BOOST_MAX));
        return lr > c ? S * (lr - c) : 0;
    }

private:
    Voice voices_[VOICES];
    std::atomic<uintptr_t> mail_[NCMD] = {{EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}, {EMPTY}};
    LineData* line_ = nullptr;
    PreviewData* preview_ = nullptr;
    PlayData* play_ = nullptr;
    MoveLineData* mline_ = nullptr;
    MovePreviewData* mpreview_ = nullptr;
    EqTable* eq_ = nullptr;
    double sr_ = 48000, beats_ = 0;
    float kDuck_ = 0.01f, kHold1_ = 0.004f;
    float kSmooth_ = 0.1f, limRel_ = 0.0003f, lim_ = 1, curS_[2] = {0, 0};
    int phase_ = 0, leaked_ = 0, seqStep_[2] = {-1, -1}, jumpsSeen_[2] = {0, 0};
    uint64_t clock_ = 0, ages_ = 0, lastStepAt_ = 0;
    uint32_t rnd_ = 0xC0FFEEu;

    uint32_t rnd() { rnd_ ^= rnd_ << 13; rnd_ ^= rnd_ >> 17; rnd_ ^= rnd_ << 5; return rnd_; }
    double beatsToSamples(double b) const { const double t = bpm.load(); return b * 60.0 / (t > 1 ? t : 120) * sr_; }
    float secs(float s) const { return (float)(std::max((double)s, ENV_MIN_S) * sr_); }

    void startNote(int note, int vel) {
        Voice* v = nullptr;
        for (Voice& x : voices_) if (x.sounding && x.note == note) { v = &x; break; }       // the same note again
        if (!v) for (Voice& x : voices_) if (!x.sounding) { v = &x; break; }
        if (!v) { for (Voice& x : voices_) if (!x.held && (!v || x.age < v->age)) v = &x; }  // the oldest released
        if (!v) { for (Voice& x : voices_) if (!v || x.age < v->age) v = &x; }               // the oldest
        if (!v->sounding) {
            v->ns = 0; v->nn = 0; v->duckFresh = true;
            for (int i = 0; i < MAXE; i++) v->hint[i] = -1;
            v->amp = Env(); v->amp.val = 0;
            v->filt = Env(); v->filt.val = fStart.load();
        }
        v->amp.on(); v->filt.on();
        v->held = true; v->sounding = true; v->note = note; v->vel = vel / 127.f; v->age = ++ages_; v->start = clock_;
        const PlayData* pd = play_;
        // one new note (not the same chord) steps every line that is in Seq (agreed 12-04: Seq steps both)
        const bool newStep = clock_ - lastStepAt_ > STEP_CHORD_S * sr_ || (seqStep_[0] < 0 && seqStep_[1] < 0);
        if (newStep) lastStepAt_ = clock_;
        for (int l = 0; l < 2; l++) {
            Lane& ln = v->lane[l];
            ln.src = DRAG; ln.npath = 0;
            if (!pd) continue;
            const LanePlay& lp = pd->lane[l];
            if (lp.mode == ROADM && lp.nroad >= 1) {
                ln.src = ROADM; ln.npath = lp.nroad;
                for (int i = 0; i < lp.nroad; i++) { ln.path[i] = lp.road[i]; ln.beats[i] = lp.roadBeats[i]; }
            } else if (lp.mode == SEQ && lp.nsteps >= 1) {
                int& st = seqStep_[l];
                const int n = lp.nsteps;
                if (st >= n) st = -1;
                if (newStep || st < 0) {
                    if (pd->order == UP) st = st < 0 ? 0 : (st + 1) % n;
                    else if (pd->order == DOWN) st = st < 0 ? n - 1 : (st + n - 1) % n;
                    else { int s = (int)(rnd() % n); if (n > 1 && s == st) s = (s + 1) % n; st = s; }
                }
                ln.src = SEQ;
                ln.stepA = lp.steps[st].a; ln.stepB = lp.steps[st].b; ln.stepBeats = lp.steps[st].beats;
            }
        }
    }
    void stopNote(int note) {
        for (Voice& v : voices_) if (v.held && v.note == note) { v.held = false; v.amp.off(); v.filt.off(); }
    }

    float positionOf(const Voice& v, int l) const {
        const Lane& ln = v.lane[l];
        if (ln.src == ROADM) {
            if (ln.npath == 1) return ln.path[0];
            double e = (double)(clock_ - v.start);
            for (int i = 0; i + 1 < ln.npath; i++) {
                const double leg = beatsToSamples(ln.beats[i]);
                if (e < leg) return ln.path[i] + (ln.path[i + 1] - ln.path[i]) * (float)(e / leg);
                e -= leg;
            }
            return ln.path[ln.npath - 1];
        }
        if (ln.src == SEQ) {
            if (ln.stepB < 0) return ln.stepA;
            const double leg = beatsToSamples(ln.stepBeats);
            const double f = std::min(1.0, (double)(clock_ - v.start) / leg);
            return ln.stepA + (ln.stepB - ln.stepA) * (float)f;
        }
        return curS_[l];
    }

    void control() {
        std::atomic<float>* cur[2] = {&cursor, &mcursor};
        std::atomic<int>* jumps[2] = {&cursorJumps, &mcursorJumps};
        for (int l = 0; l < 2; l++) {
            const int j = jumps[l]->load();
            if (j != jumpsSeen_[l]) { jumpsSeen_[l] = j; curS_[l] = cur[l]->load(); }   // a commit: straight there (a glide
            // from the old place would sweep through the line in 5 ms: a click)
            curS_[l] += (cur[l]->load() - curS_[l]) * kSmooth_;   // the dragged cursor glides
        }
        const double dt = BLOCK / sr_;
        { const double t = bpm.load(); beats_ += dt * (t > 1 ? t : 120) / 60; }
        const PreviewData* pv = preview_;
        const MovePreviewData* mv = mpreview_;
        const float fa = secs(fA.load()), fd = secs(fD.load()), fr = secs(fR.load()), fs = fStart.load(), fh = fHold.load();
        const float kHoldB = (float)(1 - std::exp(-BLOCK / (SMOOTH_S * sr_)));
        for (int vi = 0; vi < VOICES; vi++) {
            Voice& v = voices_[vi];
            voiceOn[vi] = v.sounding ? 1 : 0;
            if (!v.sounding) continue;
            v.filt.step((float)BLOCK, fa, fd, fr, 0, fh, fs, kHoldB);   // the filter envelope: top = the cutoff itself
            const bool shaping = pv || mv;
            for (int l = 0; l < 2; l++) v.pos[l] = shaping ? curS_[l] : positionOf(v, l);
            const Plan* plan = nullptr;
            float t = 0;
            if (pv) { plan = &pv->plan; t = previewT.load(); }
            else if (line_ && !line_->segs.empty()) segOf(line_->n, (int)line_->segs.size(), v.pos[0], t, [&](int s) { plan = &line_->segs[s]; });
            const MovePlan* mplan = nullptr;
            float mt = 0;
            if (mv) { mplan = &mv->plan; mt = previewT.load(); }
            else if (mline_ && !mline_->segs.empty()) segOf(mline_->n, (int)mline_->segs.size(), v.pos[1], mt, [&](int s) { mplan = &mline_->segs[s]; });
            voicePos[vi] = v.pos[0]; voiceMPos[vi] = v.pos[1];
            if (plan) target(v, *plan, t, mplan, mt, dt);
            else { for (int i = 0; i < v.ns; i++) v.sampT[i] = 0; for (int i = 0; i < v.nn; i++) v.nampT[i] = 0; }
            smooth(v);
        }
    }
    template <typename F> static void segOf(int n, int nsegs, float& p, float& t, F use) {
        p = std::max(0.f, std::min(p, (float)(n - 1)));
        int seg = (int)std::floor(p);
        if (seg > nsegs - 1) seg = nsegs - 1;
        t = n == 1 ? 0 : std::min(1.f, std::max(0.f, p - seg));
        use(seg);
    }

    // one tone's wobble (cents, dB) from the move plan, advancing its place on the curves
    void wobble(const MovePlan* mp, float mt, uint32_t id, double& ph, double dt, float w, float& c, float& d) const {
        if (!mp || w <= 0) return;
        const MEntry* m = findMove(*mp, id);
        if (!m) return;
        const float rc = m->cA + (m->cB - m->cA) * mt, rd = m->dA + (m->dB - m->dA) * mt;
        if (rc <= 0 && rd <= 0) return;
        const float turn = m->tA == m->tB ? m->tA : m->tA * std::pow(m->tB / m->tA, mt);
        ph += dt / std::max(0.01f, turn) * w;
        const double sp = beats_ / (4.0 * m->swell) + hash01(m->seed, 77);
        const float sw = (float)(SWELL_LO + (1 - SWELL_LO) * (0.5 - 0.5 * std::cos(2 * kPi * sp)));
        c += curveAt(m->seed, ph) * rc * sw * w;
        d += curveAt(m->seed * 2246822519u + 1, ph) * rd * sw * w;
    }

    // the plans at t -> the voice's oscillators' targets
    void target(Voice& v, const Plan& p, float t, const MovePlan* mp, float mt, double dt) {
        for (int i = 0; i < v.ns; i++) v.sseen[i] = false;
        for (int i = 0; i < v.nn; i++) v.nseen[i] = false;
        const double noteHz = 440.0 * std::pow(2.0, (v.note - 69) / 12.0);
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
        float fundAmp = 0;
        const float inhDb = this->inhDb.load(), noiseDb = this->noiseDb.load(), tiltS = this->tiltDb.load();
        const float stretch = 1 + this->stretchSt.load() / 36.f;
        const EqTable* eq = eq_;
        const float fRes = std::max(0.f, std::min(1.f, filterRes.load()));
        const float fOct = filterOct.load();
        const bool filterOn = fOct < (float)FILTER_OFF - 1e-3f;
        const float fc = fOct + v.filt.val;
        const int ne = (int)p.e.size();
        for (int ei = 0; ei < ne; ei++) {
            const Entry& en = p.e[ei];
            const float gain = entryGain(en, t);
            float cents = en.centsA + (en.centsB - en.centsA) * t;
            float db = en.dbA + (en.dbB - en.dbA) * t;
            const float lr = en.layer == INH ? en.lr : en.lr * stretch;   // the stretch: harmonics, and the noise follows
            if (en.layer == NOISE) db += noiseDb;
            else if (en.layer == INH) db += inhDb;
            else if (en.key != 1) db += tiltPart(lr, tiltS);
            const bool isN = en.layer == NOISE;
            // its oscillator (the hint first: plans change rarely)
            int s = -1;
            const int h = ei < MAXE ? v.hint[ei] : -1;
            if (h >= 0 && (isN ? h < v.nn && v.nkey[h] == en.key : h < v.ns && v.skey[h] == en.key)) s = h;
            else s = isN ? findN(v, en.key) : findS(v, en.key);
            const double hz0 = base[en.layer] * std::exp2((double)lr + cents / 1200.0);
            const bool audible0 = hz0 < 0.45 * sr_ && hz0 > 10;
            if (s < 0) {
                if (!audible0 || gain < 1e-6f || (isN ? v.nn >= MAXN : v.ns >= MAXS)) continue;
                const double ph0 = hash01(en.key, (uint32_t)(v.age * 2654435761u)) * 1000;   // each voice its own place
                if (isN) { s = v.nn++; initN(v, s, en.key, cents, lr); v.nph[s] = ph0; }
                else { s = v.ns++; initS(v, s, en.key, cents, lr); v.sph[s] = ph0; }
            }
            if (ei < MAXE) v.hint[ei] = (int16_t)s;
            // the wobble (a glide between two paired tones carries both tones' wobbles across)
            double& ph = isN ? v.nph[s] : v.sph[s];
            float wc = 0, wd = 0;
            if (en.idA && en.idB && en.idA != en.idB) {
                double ph2 = ph;
                wobble(mp, mt, en.idA, ph, dt, 1 - t, wc, wd);
                wobble(mp, mt, en.idB, ph2, dt, t, wc, wd);
                if (t >= 0.5f) ph = ph2;
            } else wobble(mp, mt, en.idA ? en.idA : en.idB, ph, dt, 1, wc, wd);
            cents += wc; db += wd;
            // the EQ curve and the filter, at the tone's pitch measured from the note
            const float o = off[en.layer] + lr + cents / 1200.f;
            if (eq) {
                const float x = (o - (float)EQ_LO) * 32;
                const int i0 = std::max(0, std::min(EQ_N - 2, (int)x));
                const float f = std::max(0.f, std::min(1.f, x - i0));
                db += eq->db[i0] + (eq->db[i0 + 1] - eq->db[i0]) * f;
            }
            if (filterOn) db += filterDb(o - fc, fRes);
            const float amp = gain * std::pow(10.f, db / 20.f);
            const double hz = base[en.layer] * std::exp2((double)lr + cents / 1200.0);
            const bool audible = hz < 0.45 * sr_ && hz > 10;
            if (isN) {
                v.nseen[s] = true; v.nratio[s] = (float)(hz / noteHz);
                v.nampT[s] = audible ? amp : 0; v.nwidth[s] = en.wA + (en.wB - en.wA) * t;
                v.ncents[s] = 0;
            } else {
                v.sseen[s] = true; v.sratio[s] = (float)(hz / noteHz);
                v.sampT[s] = audible ? amp : 0;
                v.scents[s] = 0;
                if (en.key == 1) fundAmp = v.sampT[s];
            }
        }
        // agreed hard line: no other sine reaches the fundamental's level (after the movement too)
        const float cap = fundAmp * (float)std::pow(10.0, -DOMINANCE_DB / 20);
        for (int i = 0; i < v.ns; i++) {
            if (!v.sseen[i]) v.sampT[i] = 0;
            else if (v.skey[i] != 1 && v.sampT[i] > cap) v.sampT[i] = cap;
        }
        for (int i = 0; i < v.nn; i++) if (!v.nseen[i]) v.nampT[i] = 0;
        // the fundamental ducks under a rich sound (agreed 12-04): the rest's power against the fundamental's; from
        // DUCK_FROM dB up, 1 dB down per DUCK_PER dB, at most DUCK_MAX; glides over DUCK_S. The cap above stays against
        // the fundamental's undimmed level, so a strong partial may now pass a ducked fundamental (agreed).
        double rest = 0;
        int fi = -1;
        for (int i = 0; i < v.ns; i++) { if (v.skey[i] == 1) fi = i; else rest += (double)v.sampT[i] * v.sampT[i]; }
        for (int i = 0; i < v.nn; i++) rest += (double)v.nampT[i] * v.nampT[i];
        float duckT = 0;
        if (fundAmp > 1e-6f && rest > 0) {
            const double r = 10 * std::log10(rest / ((double)fundAmp * fundAmp));
            if (r > DUCK_FROM) duckT = (float)std::max(-DUCK_MAX, -(r - DUCK_FROM) / DUCK_PER);
        }
        if (v.duckFresh) { v.duck = duckT; v.duckFresh = false; } else v.duck += (duckT - v.duck) * kDuck_;
        if (fi >= 0) v.sampT[fi] *= std::pow(10.f, v.duck / 20.f);
        // coefficients: the ratio glides (its own 5 ms), so a jump of the plan or the wobble is no click
        for (int i = 0; i < v.ns; i++) {
            if (!v.sseen[i]) continue;
            v.scur[i] += (v.sratio[i] - v.scur[i]) * kSmooth_;
            const double w = 2 * kPi * noteHz * v.scur[i] / sr_;
            v.sc[i] = (float)std::cos(w); v.ss[i] = (float)std::sin(w);
        }
        for (int i = 0; i < v.nn; i++) {
            if (!v.nseen[i]) continue;
            v.ncur[i] += (v.nratio[i] - v.ncur[i]) * kSmooth_;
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
    int findS(const Voice& v, uint32_t key) const { for (int i = 0; i < v.ns; i++) if (v.skey[i] == key) return i; return -1; }
    int findN(const Voice& v, uint32_t key) const { for (int i = 0; i < v.nn; i++) if (v.nkey[i] == key) return i; return -1; }
    void initS(Voice& v, int s, uint32_t key, float, float lr) {
        v.skey[s] = key; v.sre[s] = 1; v.sim[s] = 0; v.samp[s] = 0; v.sampT[s] = 0; v.scents[s] = 0;
        v.sratio[s] = v.scur[s] = std::exp2(lr);
    }
    void initN(Voice& v, int s, uint32_t key, float, float lr) {
        v.nkey[s] = key; v.namp[s] = 0; v.nampT[s] = 0; v.ncents[s] = 0; v.nratio[s] = v.ncur[s] = std::exp2(lr); v.nwidth[s] = 0.5f;
        for (int j = 0; j < 4; j++) v.nic[s][j] = 0;
    }

    // glide toward the targets; free oscillators that faded out; the voice's level keeper
    void smooth(Voice& v) {
        double power = 0;
        bool moved = false;
        for (int i = 0; i < v.ns;) {
            if (!v.sseen[i] && v.samp[i] < 1e-5f) {   // gone: the last one takes its place
                const int l = --v.ns;
                if (i != l) {
                    v.skey[i] = v.skey[l]; v.sre[i] = v.sre[l]; v.sim[i] = v.sim[l]; v.sc[i] = v.sc[l]; v.ss[i] = v.ss[l];
                    v.samp[i] = v.samp[l]; v.sampT[i] = v.sampT[l]; v.scents[i] = v.scents[l]; v.sratio[i] = v.sratio[l];
                    v.scur[i] = v.scur[l]; v.sph[i] = v.sph[l]; v.sseen[i] = v.sseen[l];
                }
                moved = true;
                continue;
            }
            power += (double)v.sampT[i] * v.sampT[i];
            i++;
        }
        for (int i = 0; i < v.nn;) {
            if (!v.nseen[i] && v.namp[i] < 1e-5f) {
                const int l = --v.nn;
                if (i != l) {
                    v.nkey[i] = v.nkey[l]; v.namp[i] = v.namp[l]; v.nampT[i] = v.nampT[l]; v.ncents[i] = v.ncents[l]; v.nratio[i] = v.nratio[l];
                    v.ncur[i] = v.ncur[l]; v.nph[i] = v.nph[l];
                    v.nwidth[i] = v.nwidth[l]; for (int j = 0; j < 4; j++) v.nic[i][j] = v.nic[l][j];
                    v.na1[i] = v.na1[l]; v.na2[i] = v.na2[l]; v.na3[i] = v.na3[l]; v.nk[i] = v.nk[l]; v.ngain[i] = v.ngain[l]; v.nseen[i] = v.nseen[l];
                }
                moved = true;
                continue;
            }
            power += (double)v.nampT[i] * v.nampT[i];
            i++;
        }
        (void)moved;   // (the hints are checked against the key on use)
        // HAND-PICKED level keeper: past the fundamental's own power, the voice is turned down so adds change colour,
        // not loudness (the limiter only catches what is left)
        const float normT = (float)(1 / std::sqrt(std::max(1.0, power)));
        v.norm += (normT - v.norm) * kSmooth_;
    }

    void render(Voice& v, float* out, int m) {
        // amplitude ramps: from now to the smoothed target over this stretch
        float da[MAXS], dn[MAXN];
        const float k = kSmooth_ * m / BLOCK;
        for (int i = 0; i < v.ns; i++) { const float to = v.samp[i] + (v.sampT[i] - v.samp[i]) * k; da[i] = (to - v.samp[i]) / m; }
        for (int i = 0; i < v.nn; i++) { const float to = v.namp[i] + (v.nampT[i] - v.namp[i]) * k; dn[i] = (to - v.namp[i]) / m; }
        const float ea = secs(aA.load()), ed = secs(aD.load()), er = secs(aR.load());
        const float es = std::max(0.f, std::min(1.f, aS.load()));
        // the level keeper's gain glides per sample across the block (a step every 32 samples made faint tones at
        // multiples of 44.1 kHz / 32 = 1378 Hz: the user's 03c recording; offline 26 dB lower once ramped)
        const float level0 = (float)VOICE_LEVEL * v.vel * v.normPrev, level1 = (float)VOICE_LEVEL * v.vel * v.norm;
        const float dl = (level1 - level0) / m;
        float level = level0;
        for (int j = 0; j < m; j++) {
            float s = 0;
            for (int i = 0; i < v.ns; i++) {
                const float re = v.sre[i] * v.sc[i] - v.sim[i] * v.ss[i];
                const float im = v.sre[i] * v.ss[i] + v.sim[i] * v.sc[i];
                v.sre[i] = re; v.sim[i] = im;
                s += im * v.samp[i];
                v.samp[i] += da[i];
            }
            if (v.nn) {
                v.noise ^= v.noise << 13; v.noise ^= v.noise >> 17; v.noise ^= v.noise << 5;
                const float w = (float)((int32_t)v.noise) * (1.0f / 2147483648.0f);
                for (int i = 0; i < v.nn; i++) {
                    float x = w;
                    for (int st = 0; st < 2; st++) {   // two Simper SVF band-passes (normalised: k * band)
                        float& ic1 = v.nic[i][st * 2];
                        float& ic2 = v.nic[i][st * 2 + 1];
                        const float v3 = x - ic2;
                        const float v1 = v.na1[i] * ic1 + v.na2[i] * v3;
                        const float v2 = ic2 + v.na2[i] * ic1 + v.na3[i] * v3;
                        ic1 = 2 * v1 - ic1; ic2 = 2 * v2 - ic2;
                        x = v.nk[i] * v1;
                    }
                    s += x * v.ngain[i] * v.namp[i];
                    v.namp[i] += dn[i];
                }
            }
            // the volume envelope (AMP): S-shaped segments (RULEBOOK)
            const float e = v.amp.step(1, ea, ed, er, 1, es, 0, kHold1_);
            out[j] += s * e * level;
            level += dl;
        }
        v.normPrev = v.norm;
        for (int i = 0; i < v.ns; i++) {   // keep each rotation on the unit circle
            const float g = 1.5f - 0.5f * (v.sre[i] * v.sre[i] + v.sim[i] * v.sim[i]);
            v.sre[i] *= g; v.sim[i] *= g;
        }
        if (!v.held && v.amp.stage == 4) { v.sounding = false; v.ns = 0; v.nn = 0; }
    }
};

}  // namespace sh
