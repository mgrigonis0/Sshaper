"""Cross-FM audition (13d, user 12-15 05:09: "need an audition for how it sounds capped and uncapped"): an offline
sketch, not the engine. A harmonic tone; a few harmonics (carriers) frequency-modulated by other harmonics of the same
note (modulators: harmonics only), every tone wobbling on its own slow PITCH MOD curve and each modulator's level
breathing (AMP), the FM depth following the modulator's level. Uncapped: the true FM (every sideband). Capped: only
the sidebands within +-3 (each sideband its own sine at its real moving pitch), its power matched to the uncapped.
  python3 fm_audition.py <out dir>
"""
import sys, wave, numpy as np

SR = 48000
out = sys.argv[1]
rng = np.random.default_rng(7)


def jn(k, x):   # Bessel J_k(x) by its integral (x: array)
    tau = np.linspace(0, np.pi, 801)[:, None]
    return np.trapezoid(np.cos(k * tau - x[None, :] * np.sin(tau)), tau[:, 0], axis=0) / np.pi


def curve(t, depth, lo, hi):   # a slow random wobble: two cosines (as Sshaper's movement curves)
    r1 = rng.uniform(lo, hi); r2 = r1 * rng.uniform(1.4, 1.9)
    p1, p2 = rng.uniform(0, 2 * np.pi, 2)
    return depth * (0.65 * np.cos(2 * np.pi * r1 * t + p1) + 0.35 * np.cos(2 * np.pi * r2 * t + p2))


def note(f0, dur, index, mode, seed):
    global rng
    rng = np.random.default_rng(seed)
    t = np.arange(int(dur * SR)) / SR
    N = 30
    wob = {n: curve(t, 14, 0.4, 1.4) for n in range(1, N + 1)}          # PITCH MOD: +-14 cents, each its own
    amp = {n: n ** -1.2 for n in range(1, N + 1)}
    pairs = [(4, 2), (6, 3), (9, 1), (11, 2)]                            # carrier harmonic, modulator harmonic
    breathe = {m: 10 ** (curve(t, 4, 0.15, 0.4) / 20) for _, m in pairs}   # AMP on the modulators: +-4 dB
    phase = {n: 2 * np.pi * np.cumsum(n * f0 * 2 ** (wob[n] / 1200)) / SR for n in range(1, N + 1)}
    y = np.zeros_like(t)
    carriers = {c for c, _ in pairs}
    for n in range(1, N + 1):
        if n not in carriers or mode == "dry":
            y += amp[n] * np.sin(phase[n])
    if mode == "cheap":   # (user 12-15 05:20) each sideband only raises the level of the harmonic it lands on (power
        # added), which plays with its own wobble; no new sines
        NS = 64
        pw = {n: np.full_like(t, amp[n] ** 2) if n <= N else np.zeros_like(t) for n in range(1, NS + 1)}
        for c, m in pairs:
            I = index * breathe[m]
            Is = np.linspace(I.min(), I.max(), 64)
            pw[c] = pw[c] - amp[c] ** 2
            for k in range(-20, 21):
                h = abs(c + k * m)
                if h < 1 or h > NS: continue
                pw[h] = pw[h] + (amp[c] * np.interp(I, Is, jn(k, Is))) ** 2
        y = np.zeros_like(t)
        for n in range(1, NS + 1):
            if n not in wob: wob[n] = curve(t, 14, 0.4, 1.4)
            ph = 2 * np.pi * np.cumsum(n * f0 * 2 ** (wob[n] / 1200)) / SR
            y += np.sqrt(np.maximum(pw[n], 0)) * np.sin(ph)
        env = np.minimum(1, t / 0.01) * np.minimum(1, (dur - t) / 0.3)
        return y * env
    if mode != "dry":
        for c, m in pairs:
            I = index * breathe[m]
            if mode in ("uncapped", "true"):
                y += amp[c] * np.sin(phase[c] + I * np.sin(phase[m]))
            else:
                Is = np.linspace(I.min(), I.max(), 64)
                s = np.zeros_like(t); keep = np.zeros_like(Is)
                for k in range(-3, 4):
                    jk = np.interp(I, Is, jn(k, Is))
                    keep += jn(k, Is) ** 2
                    s += jk * np.sin(phase[c] + k * phase[m])
                s /= np.sqrt(np.interp(I, Is, keep))   # (power matched to the uncapped: sum of all J_k^2 is 1)
                y += amp[c] * s
    env = np.minimum(1, t / 0.01) * np.minimum(1, (dur - t) / 0.3)
    return y * env


MODES = sys.argv[2].split(",") if len(sys.argv) > 2 else ["dry", "capped", "uncapped"]
for idx_name, index in (("medium", 1.5), ("strong", 4.0)):
    for mode in MODES:
        if mode == "dry" and idx_name == "strong":
            continue
        y = np.concatenate([note(f, 2.6, index, mode, s) for f, s in ((110, 1), (146.83, 2), (164.81, 3), (110, 4))])
        ys = (np.clip(y / 3.2, -1, 1) * 32767).astype(np.int16)
        tag = {"capped": "1_capped", "uncapped": "2_uncapped", "true": "true", "cheap": "cheap"}.get(mode, mode)
        name = f"{out}/fm_{'0_dry' if mode == 'dry' else idx_name + '_' + tag}.wav"
        w = wave.open(name, "wb"); w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR); w.writeframes(ys.tobytes()); w.close()
        print(name, "peak %.2f" % (np.abs(y).max() / 3.2))
