// Sshaper: the audio engine. Plays chords (8 voices) of the sound the brain's plans describe, sine by sine and band
// by band, with the movement groups. The audio thread runs Engine::process: it never allocates, locks or frees.
//
// Threads (RULEBOOK "C++ engines and threads"):
//   main -> audio: notes (a ring of events), plans (LineData / the preview, handed over by pointer in a command
//   ring; the old pointer comes back through the trash ring and is freed on the main thread: collect()), and
//   continuous values as atomics (cursor, preview strength, tempo).
//   audio -> main: each voice's position on the line (atomics), for the line display.
//
// What a voice hears, every control block (32 samples):
//   a circle is held          -> the preview plan at the pull's strength (everyone hears what is being shaped)
//   else Drag                 -> the line at the cursor (glided)
//        Road (2+ markers)    -> the line along the markers, from the note's start, each leg in its tempo-synced time
//        Sequence (1+ steps)  -> this note's step: a point, or a short road travelled during the note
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
constexpr int BLOCK = 32;          // control block, samples
constexpr double ATTACK_S = 0.005, RELEASE_S = 0.08;   // HAND-PICKED (ADSR is "Later"): no click, a short tail
constexpr double SMOOTH_S = 0.005;  // levels and cents glide over ~5 ms (RULEBOOK: fades >= 3 ms)
constexpr double VOICE_LEVEL = 0.18;   // HAND-PICKED: the fundamental of one note at full velocity, -15 dBFS
constexpr double LIMIT = 0.89, LIMIT_REL_S = 0.08;   // BUILD.md 1 (approved): -1 dBFS ceiling, instant attack, 80 ms release
constexpr double DUCK_FROM = -20, DUCK_PER = 2, DUCK_MAX = 12, DUCK_S = 0.05;   // agreed (12-04, user's OK on the
                                   // proposal; numbers hand-picked there): the fundamental ducks under a rich sound
constexpr double STEP_CHORD_S = 0.015;   // HAND-PICKED: notes within 15 ms are one chord: one sequence step

enum Mode { DRAG = 0, ROADM = 1, SEQ = 2 };
enum Order { UP = 0, DOWN = 1, RANDOM = 2 };

struct PlayData {   // how notes travel the line (the line display's markers and steps); immutable once sent
    int mode = DRAG, order = UP;
    float road[32]; float roadBeats[32]; int nroad = 0;            // markers (positions) and each leg's time
    struct Step { float a, b, beats; } steps[64]; int nsteps = 0;  // b < 0: a point
};

struct Cmd { int type; void* ptr; };
enum CmdType { SET_LINE = 1, SET_PREVIEW = 2, SET_PLAY = 3 };
struct PreviewData { Plan plan; };
struct Ev { uint8_t on, note, vel; };

inline float curveAt(uint32_t seed, double u) {   // a group's fixed smooth random curve, -1..1, a turn per unit
    const double k = std::floor(u), f = u - k;
    auto rnd = [&](int64_t i) { return (float)(hash01(seed, (uint32_t)(i * 2654435761u)) * 2 - 1); };
    const float a = rnd((int64_t)k), b = rnd((int64_t)k + 1);
    const float s = (float)(f * f * (3 - 2 * f));
    return a + (b - a) * s;
}

struct Voice {
    // the note
    bool held = false, sounding = false;
    int note = 0;
    float vel = 0;
    uint64_t age = 0, start = 0;   // start: the sample the note began on
    double env = 0;                // 0..1 linear envelope phase (smoothstepped when applied)
    // where it is on the line (copied at note-on: a later PlayData change does not move a sounding note)
    int src = DRAG;
    float path[32], beats[32]; int npath = 0;
    float stepA = 0, stepB = -1, stepBeats = 1;
    float pos = 0;
    // sines (structure of arrays)
    int ns = 0;
    uint32_t skey[MAXS]; float sre[MAXS], sim[MAXS], sc[MAXS], ss[MAXS], samp[MAXS], sampT[MAXS], scents[MAXS], sratio[MAXS];
    bool sseen[MAXS];
    // noise bands
    int nn = 0;
    uint32_t nkey[MAXN]; float namp[MAXN], nampT[MAXN], ncents[MAXN], nratio[MAXN], nwidth[MAXN];
    float nic[MAXN][4], na1[MAXN], na2[MAXN], na3[MAXN], nk[MAXN], ngain[MAXN];
    bool nseen[MAXN];
    // movement: each group's place on its curve
    uint32_t gid[PG]; double gu[PG]; int ng = 0;
    float norm = 1, normPrev = 1;
    float duck = 0;                 // the fundamental's ducking, dB (glided)
    bool duckFresh = true;          // a new note starts at its ducking (no bump from 0 dB on the attack)   // normPrev: where the last stretch ended (the gain ramps from there)
    uint32_t noise = 12345;
};

class Engine {
public:
    Ring<Ev, 512> events;
    Ring<Cmd, 64> cmds, trash;
    std::atomic<float> cursor{0}, previewT{0}, bpm{120};
    std::atomic<int> cursorJumps{0};
    // TONE (agreed 12-03, mockup v05; round 3: the first dial is the inharmonic layer's level, not the harmonics'):
    // the inharmonic and the noise layer's level, and a tilt across the harmonics (dB per octave above the
    // fundamental); the fundamental itself is never moved
    std::atomic<float> inhDb{0}, noiseDb{0}, tiltDb{0};   // counted up when the cursor moves by a commit or an undo: no glide then
    std::atomic<float> voicePos[VOICES];
    std::atomic<int> voiceOn[VOICES];

    Engine() { for (int i = 0; i < VOICES; i++) { voicePos[i] = 0; voiceOn[i] = 0; voices_[i].noise = 0x1234567u + 77777u * i; } }
    ~Engine() { delete line_; delete preview_; delete play_; }

    void prepare(double sr) {
        sr_ = sr > 0 ? sr : 48000;
        kSmooth_ = (float)(1 - std::exp(-BLOCK / (SMOOTH_S * sr_)));
        kDuck_ = (float)(1 - std::exp(-BLOCK / (DUCK_S * sr_)));
        limRel_ = (float)(1 - std::exp(-1 / (LIMIT_REL_S * sr_)));
    }

    // ---- main thread
    void noteOn(int note, int vel) { events.push({1, (uint8_t)note, (uint8_t)vel}); }
    void noteOff(int note) { events.push({0, (uint8_t)note, 0}); }
    void send(int type, void* p) {
        if (!cmds.push({type, p})) dispose(type, p);   // (full: drop it, never leak)
    }
    void collect() { Cmd c; while (trash.pop(c)) dispose(c.type, c.ptr); }
    static void dispose(int type, void* p) {
        if (type == SET_LINE) delete (LineData*)p;
        else if (type == SET_PREVIEW) delete (PreviewData*)p;
        else if (type == SET_PLAY) delete (PlayData*)p;
    }

    // ---- audio thread
    void process(float* outL, float* outR, int n) {
        Cmd c;
        while (cmds.pop(c)) {
            void* old = nullptr;
            if (c.type == SET_LINE) { old = line_; line_ = (LineData*)c.ptr; }
            else if (c.type == SET_PREVIEW) { old = preview_; preview_ = (PreviewData*)c.ptr; }
            else if (c.type == SET_PLAY) { old = play_; play_ = (PlayData*)c.ptr; seqStep_ = -1; }
            if (old && !trash.push({c.type, old})) leaked_++;   // (never: the trash ring is drained every 40 ms)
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

private:
    Voice voices_[VOICES];
    LineData* line_ = nullptr;
    PreviewData* preview_ = nullptr;
    PlayData* play_ = nullptr;
    double sr_ = 48000;
    float kDuck_ = 0.01f;
    float kSmooth_ = 0.1f, limRel_ = 0.0003f, lim_ = 1, curS_ = 0;
    int phase_ = 0, leaked_ = 0, seqStep_ = -1, jumpsSeen_ = 0;
    uint64_t clock_ = 0, ages_ = 0, lastStepAt_ = 0;
    uint32_t rnd_ = 0xC0FFEEu;

    uint32_t rnd() { rnd_ ^= rnd_ << 13; rnd_ ^= rnd_ >> 17; rnd_ ^= rnd_ << 5; return rnd_; }
    double beatsToSamples(double b) const { const double t = bpm.load(); return b * 60.0 / (t > 1 ? t : 120) * sr_; }

    void startNote(int note, int vel) {
        Voice* v = nullptr;
        for (Voice& x : voices_) if (x.sounding && x.note == note) { v = &x; break; }       // the same note again
        if (!v) for (Voice& x : voices_) if (!x.sounding) { v = &x; break; }
        if (!v) { for (Voice& x : voices_) if (!x.held && (!v || x.age < v->age)) v = &x; }  // the oldest released
        if (!v) { for (Voice& x : voices_) if (!v || x.age < v->age) v = &x; }               // the oldest
        if (!v->sounding) { v->ns = 0; v->nn = 0; v->ng = 0; v->env = 0; v->duckFresh = true; }
        v->held = true; v->sounding = true; v->note = note; v->vel = vel / 127.f; v->age = ++ages_; v->start = clock_;
        v->src = DRAG; v->npath = 0;
        const PlayData* pd = play_;
        if (pd && pd->mode == ROADM && pd->nroad >= 1) {
            v->src = ROADM; v->npath = pd->nroad;
            for (int i = 0; i < pd->nroad; i++) { v->path[i] = pd->road[i]; v->beats[i] = pd->roadBeats[i]; }
        } else if (pd && pd->mode == SEQ && pd->nsteps >= 1) {
            if (seqStep_ < 0 || clock_ - lastStepAt_ > STEP_CHORD_S * sr_) {   // a new step (not the same chord)
                const int n = pd->nsteps;
                if (pd->order == UP) seqStep_ = seqStep_ < 0 ? 0 : (seqStep_ + 1) % n;
                else if (pd->order == DOWN) seqStep_ = seqStep_ < 0 ? n - 1 : (seqStep_ + n - 1) % n;
                else { int s = (int)(rnd() % n); if (n > 1 && s == seqStep_) s = (s + 1) % n; seqStep_ = s; }
                lastStepAt_ = clock_;
            }
            v->src = SEQ;
            v->stepA = pd->steps[seqStep_].a; v->stepB = pd->steps[seqStep_].b; v->stepBeats = pd->steps[seqStep_].beats;
        }
    }
    void stopNote(int note) { for (Voice& v : voices_) if (v.held && v.note == note) v.held = false; }

    float positionOf(Voice& v) {
        const float cur = curS_;
        if (v.src == ROADM) {
            if (v.npath == 1) return v.path[0];
            double e = (double)(clock_ - v.start);
            for (int i = 0; i + 1 < v.npath; i++) {
                const double leg = beatsToSamples(v.beats[i]);
                if (e < leg) return v.path[i] + (v.path[i + 1] - v.path[i]) * (float)(e / leg);
                e -= leg;
            }
            return v.path[v.npath - 1];
        }
        if (v.src == SEQ) {
            if (v.stepB < 0) return v.stepA;
            const double leg = beatsToSamples(v.stepBeats);
            const double f = std::min(1.0, (double)(clock_ - v.start) / leg);
            return v.stepA + (v.stepB - v.stepA) * (float)f;
        }
        return cur;
    }

    void control() {
        const int jumps = cursorJumps.load();
        if (jumps != jumpsSeen_) { jumpsSeen_ = jumps; curS_ = cursor.load(); }   // a commit: straight there (a glide
        // from the old place would sweep through the line in 5 ms: a click)
        curS_ += (cursor.load() - curS_) * kSmooth_;   // the dragged cursor glides
        const double dt = BLOCK / sr_;
        const PreviewData* pv = preview_;
        for (int vi = 0; vi < VOICES; vi++) {
            Voice& v = voices_[vi];
            voiceOn[vi] = v.sounding ? 1 : 0;
            if (!v.sounding) continue;
            const Plan* plan = nullptr;
            float t = 0;
            if (pv) { plan = &pv->plan; t = previewT.load(); v.pos = cursor.load(); }
            else if (line_ && !line_->segs.empty()) {
                float p = positionOf(v);
                const int n = line_->n;
                p = std::max(0.f, std::min(p, (float)(n - 1)));
                v.pos = p;
                int seg = (int)std::floor(p);
                if (seg > (int)line_->segs.size() - 1) seg = (int)line_->segs.size() - 1;
                plan = &line_->segs[seg];
                t = std::min(1.f, std::max(0.f, p - seg));
                if (n == 1) t = 0;
            }
            voicePos[vi] = v.pos;
            if (plan) target(v, *plan, t, dt);
            else { for (int i = 0; i < v.ns; i++) v.sampT[i] = 0; for (int i = 0; i < v.nn; i++) v.nampT[i] = 0; }
            smooth(v);
        }
    }

    // a plan at t -> the voice's oscillators' targets (with the movement)
    void target(Voice& v, const Plan& p, float t, double dt) {
        float movC[PG], movD[PG];
        const int G = (int)p.g.size();
        for (int i = 0; i < G; i++) {
            const PGroup& g = p.g[i];
            int j = 0;
            while (j < v.ng && v.gid[j] != g.id) j++;
            if (j == v.ng) {
                if (v.ng < PG) { v.gid[v.ng] = g.id; v.gu[v.ng] = (rnd() % 100000) / 1000.0; v.ng++; }
                else j = -1;
            }
            const float turn = g.turnA * std::pow(g.turnB / g.turnA, t);
            const float rc = g.centsA + (g.centsB - g.centsA) * t, rd = g.dbA + (g.dbB - g.dbA) * t;
            if (j >= 0) {
                v.gu[j] += dt / std::max(0.01f, turn);
                movC[i] = curveAt(g.seed, v.gu[j]) * rc;
                movD[i] = curveAt(g.seed * 2246822519u + 1, v.gu[j]) * rd;   // its own curve: pitch and level move apart
            } else movC[i] = movD[i] = 0;
        }
        for (int i = 0; i < v.ns; i++) v.sseen[i] = false;
        for (int i = 0; i < v.nn; i++) v.nseen[i] = false;
        const double noteHz = 440.0 * std::pow(2.0, (v.note - 69) / 12.0);
        float fundAmp = 0;
        const float inhDb = this->inhDb.load(), noiseDb = this->noiseDb.load(), tiltDb = this->tiltDb.load();
        for (const Entry& en : p.e) {
            const float gain = entryGain(en, t);
            float cents = en.centsA + (en.centsB - en.centsA) * t;
            float db = en.dbA + (en.dbB - en.dbA) * t;
            if (en.layer == NOISE) db += noiseDb;
            else if (en.layer == INH) db += inhDb;
            else if (en.key != 1) db += tiltDb * std::log2(std::max(1.f, en.ratio));
            for (int j = 0; j < en.nm; j++) {
                const float m = en.mA[j] + (en.mB[j] - en.mA[j]) * t;
                if (m <= 0) continue;
                cents += movC[en.gi[j]] * m; db += movD[en.gi[j]] * m;
            }
            const float amp = gain * std::pow(10.f, db / 20.f);
            const double hz = noteHz * en.ratio * std::pow(2.0, cents / 1200.0);
            const bool audible = hz < 0.45 * sr_ && hz > 10;
            if (en.layer == NOISE) {
                int s = findN(v, en.key);
                if (s < 0) { if (!audible || amp < 1e-6f || v.nn >= MAXN) continue; s = v.nn++; initN(v, s, en.key, cents, en.ratio); }
                v.nseen[s] = true; v.nratio[s] = en.ratio;
                v.nampT[s] = audible ? amp : 0; v.nwidth[s] = en.wA + (en.wB - en.wA) * t;
                v.ncents[s] = v.ncents[s] + (cents - v.ncents[s]) * kSmooth_;
            } else {
                int s = findS(v, en.key);
                if (s < 0) { if (!audible || amp < 1e-6f || v.ns >= MAXS) continue; s = v.ns++; initS(v, s, en.key, cents, en.ratio); }
                v.sseen[s] = true; v.sratio[s] = en.ratio;
                v.sampT[s] = audible ? amp : 0;
                v.scents[s] = v.scents[s] + (cents - v.scents[s]) * kSmooth_;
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
        // coefficients
        for (int i = 0; i < v.ns; i++) {
            const double w = 2 * kPi * noteHz * v.sratio[i] * std::pow(2.0, v.scents[i] / 1200.0) / sr_;
            v.sc[i] = (float)std::cos(w); v.ss[i] = (float)std::sin(w);
        }
        for (int i = 0; i < v.nn; i++) {
            const double fc = noteHz * v.nratio[i] * std::pow(2.0, v.ncents[i] / 1200.0);
            const double width = std::max(1.0, v.nwidth[i] * noiseMaxWidth(fc));
            const double q = std::max(0.5, fc / width / 1.554);   // two stages: each a little wider, the pair as wide as asked
            const double g = std::tan(kPi * std::min(fc, 0.45 * sr_) / sr_);
            const double k = 1 / q;
            v.na1[i] = (float)(1 / (1 + g * (g + k))); v.na2[i] = (float)(g * v.na1[i]); v.na3[i] = (float)(g * v.na2[i]);
            v.nk[i] = (float)k;
            v.ngain[i] = (float)std::sqrt(sr_ / (4 * width)) * 1.732f;   // HAND-PICKED: a band as loud (rms) as a sine at its level
        }
    }
    int findS(const Voice& v, uint32_t key) const { for (int i = 0; i < v.ns; i++) if (v.skey[i] == key) return i; return -1; }
    int findN(const Voice& v, uint32_t key) const { for (int i = 0; i < v.nn; i++) if (v.nkey[i] == key) return i; return -1; }
    void initS(Voice& v, int s, uint32_t key, float cents, float ratio) {
        v.skey[s] = key; v.sre[s] = 1; v.sim[s] = 0; v.samp[s] = 0; v.sampT[s] = 0; v.scents[s] = cents; v.sratio[s] = ratio;
    }
    void initN(Voice& v, int s, uint32_t key, float cents, float ratio) {
        v.nkey[s] = key; v.namp[s] = 0; v.nampT[s] = 0; v.ncents[s] = cents; v.nratio[s] = ratio; v.nwidth[s] = 0.5f;
        for (int j = 0; j < 4; j++) v.nic[s][j] = 0;
    }

    // glide toward the targets; free oscillators that faded out; the voice's level keeper
    void smooth(Voice& v) {
        double power = 0;
        for (int i = 0; i < v.ns;) {
            if (!v.sseen[i] && v.samp[i] < 1e-5f) {   // gone: the last one takes its place
                const int l = --v.ns;
                if (i != l) {
                    v.skey[i] = v.skey[l]; v.sre[i] = v.sre[l]; v.sim[i] = v.sim[l]; v.sc[i] = v.sc[l]; v.ss[i] = v.ss[l];
                    v.samp[i] = v.samp[l]; v.sampT[i] = v.sampT[l]; v.scents[i] = v.scents[l]; v.sratio[i] = v.sratio[l]; v.sseen[i] = v.sseen[l];
                }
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
                    v.nwidth[i] = v.nwidth[l]; for (int j = 0; j < 4; j++) v.nic[i][j] = v.nic[l][j];
                    v.na1[i] = v.na1[l]; v.na2[i] = v.na2[l]; v.na3[i] = v.na3[l]; v.nk[i] = v.nk[l]; v.ngain[i] = v.ngain[l]; v.nseen[i] = v.nseen[l];
                }
                continue;
            }
            power += (double)v.nampT[i] * v.nampT[i];
            i++;
        }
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
        const double envStep = 1.0 / (ATTACK_S * sr_), relStep = 1.0 / (RELEASE_S * sr_);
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
            // the envelope: attack while held, release after; smoothstep-shaped (RULEBOOK: S-shaped fades)
            if (v.held) v.env = std::min(1.0, v.env + envStep); else v.env = std::max(0.0, v.env - relStep);
            const float e = (float)(v.env * v.env * (3 - 2 * v.env));
            out[j] += s * e * level;
            level += dl;
        }
        v.normPrev = v.norm;
        for (int i = 0; i < v.ns; i++) {   // keep each rotation on the unit circle
            const float g = 1.5f - 0.5f * (v.sre[i] * v.sre[i] + v.sim[i] * v.sim[i]);
            v.sre[i] *= g; v.sim[i] *= g;
        }
        if (!v.held && v.env <= 0) { v.sounding = false; v.ns = 0; v.nn = 0; v.ng = 0; }
    }
};

}  // namespace sh
