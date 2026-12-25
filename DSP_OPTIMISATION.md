# DSP optimisation reference

A reference for every device's C++ engine: ways to make the per-sample and per-block work cheaper, what each one
costs in sound, and what was measured. Gathered 2026-12-15 (user: "a deep dive ... any clever mathematical
optimisations ... we build a lot of devices, having documentation on optimisation would be key"). It is a reference,
not a rule list: the rules stay in `RULEBOOK.md`. Sshaper is the worked example throughout (`devices/sshaper/source/engine/synth.h`).

Every idea carries a **sound tag**:

- **[same]** bit-identical output (checked by a checksum of every output sample).
- **[rounding]** differs only by float rounding, measured at or below -120 dB against today; nothing to hear.
- **[close]** a real but small difference (stated in dB or cents); needs an A/B by ear before it ships.
- **[changes]** changes the sound on purpose; a design decision for the user.

Measurements: the cloud container (Intel Xeon 2.3 GHz, clang 18, `-O3 -mavx` as the Mac build uses), so absolute
numbers are not the user's Mac; ratios carry over roughly. The benches are in `research/dsp/` (how to run them is at
the top of each file). "% of a buffer" is Sshaper's `tools/tests/cpu_bench.cpp` (4-note chords, % of each 128-sample
buffer at 48 kHz, mean of the least of 3 runs).

Contents: 1 Sshaper now · 2 Measure first · 3 Sine oscillators · 4 Many partials at once · 5 Stereo and width ·
6 Detuned copies (unison, shimmer) · 7 FM · 8 Noise and filters · 9 Control rate · 10 CPU level (SIMD, flags,
denormals) · 11 Other devices (saturation, oversampling, convolution, threads) · 12 Checklist · Sources

## 1. Sshaper now: what was found (2026-12-15)

| # | Finding | Gain measured | Sound |
|---|---|---|---|
| 1 | **Built in 15e.** SHIMMER's sine loop at WIDTH 0 (`render`, the `cp && widthS_ <= 0` branch) is **not vectorised**: both copies are read from one array at `x` and `ps8 + x`, the compiler cannot rule out overlap and runs it one sine at a time. Checked on both Mac targets (`x86_64 -mavx` and `arm64`). Moving the loop into a function that takes the second copy as its own `__restrict` pointers vectorises it. Patch: `/mnt/project-files/sshaper/patches/shimmer_simd_15e.patch` (one function, the loop body unchanged). | SHIMMER 30 ct: moving chords 32.9 % -> 15.8 %, road 30.5 % -> 15.9 %, still 27.0 % -> 10.4 % (plain, no SHIMMER: 13.1 / 12.5 / 7.0 %) | [same]: checksums equal at SHIMMER 30 / WIDTH 0, SHIMMER 30 / WIDTH 0.7, SHIMMER 0 |
| 2 | In a moving sound the **control-rate work costs more than the sines**: callgrind on the moving-chords scene: `control()` 48 % of all instructions (`targets` 38 %: wobbles, drifts, `exp2`, `pow`, `tan`, plan look-ups), `render()` 27 %. The per-tone control code is scalar. | (see 9) | |
| 3 | The sine loop runs sample-outer, sines-inner, so every sine's state goes through memory every sample. Swapping the loops (16 sines held in registers for the whole 64-sample block, 16 per-sample sums) | microbench 0.189 -> 0.147 ns per sine-sample (-22 %); **built in 15e**: engine 13.0 -> 11.4 % (moving), 7.0 -> 5.5 % (still), WIDTH 14.9 -> 12.6 % | [rounding] (134-137 dB under). Only 8 sums per sample keep the old addition order and are bit-identical, but that is slower than today |
| 4 | Replacing the complex rotation (4 mul + 2 add) with a one-multiply recursion re-seeded from the rotation each block (3) | microbench -40 % (AVX, 32 wide), -52 % (AVX2+FMA); **in the engine at 16 wide: no gain** (11.3 vs 11.4 %), and only 68-100 dB under (phase drift on long still notes): tried in 15e and dropped | [rounding]-[close] |
| 5 | FM carriers cost about 8 ns per carrier-sample, the same as ~42 plain sines (scalar loop, two table look-ups per sample). Eight carriers side by side with a polynomial sin/cos (7) | microbench 8.0 -> 1.76 ns (4.6x); **built in 15e**: FM's share of the bench about 40 % lighter (15.5 -> 12.9 % with an FM pull, plain 13.0 -> 11.4 %) | [rounding] (132-134 dB under) |
| 6 | Whole engine built with AVX2+FMA instead of AVX | 5-15 % (noisy) | [rounding] |
| 7 | WIDTH: the per-tone left/right gains cost about +27 % per sine in the sine loop. User 12-15: "cheap as it is": left alone. | - | - |
| 8 | No flush-to-zero was set anywhere. The bench showed no denormal slowdown (same time, same checksum with FTZ/DAZ on); set as insurance in 15e (`fpmode.h`, 10.4). | 0 in the bench | [same] in practice |
| 9 | Inline `exp2` / `pow` for the per-block maths (9.2): glibc's `exp2f` is already ~2.7 ns, the inline one no faster in a serial chain: tried in 15e and dropped. The per-block work needs the restructure of 9.1 instead. | none | - |

Built in 2026-12-15e: 1, 3, 5, 8 (null test 132-137 dB under on 9 scenes). Next if wanted: 9.1 on `targets`, now about
70 % of a moving sound's instructions.

### 2026-12-25: 9.1 built, and more (branch `optimise-25a`, from 25a; not released until the user writes "build")

Whole engine, least time per buffer, clang 18 `-O3 -mavx`, sum of nine scenes against 25a. Stop rule: two rounds in a row under 3 %.

| Round | What | Sum after it | Sound |
|---|---|---|---|
| 1 | The per-tone maths of `targets` over all tones at once, own branch-free `exp2Fast` (`vmath.h`) | -9 % | [rounding] |
| 2 | Each voice keeps its plan's tones as arrays (`struct Lay`): no look-up per tone and block; wobbles and drifts for all at once | -31 % | [rounding], below |
| 3 | Note starts and paths between points | -36 % | [rounding] |
| 4 | Sine and noise loops: 8 tones a step, 3 steps side by side (sines, bands), 2 with left/right gains; kept out of line (inlined into `render` they lost registers) | 3 % more | [rounding] |
| 5 | The oscillators' turns (`turnAll`) over all tones, big turns alone afresh | 1 % more | [rounding] |
| 6 | Limiter: both sides and all four points at once, history kept twice so no modulo | 2 % more (silent device -36 %) | [rounding] |

- Against 25a the difference is 97 dB or more under the sound in 13 of 14 scenes (all rounds from 3 on: 133 dB or more against round 2). The
  14th (everything on at once) is 65.6 dB: one noise band that is still fading when its place in the plan comes back while all 48 bands are in
  use; 25a stopped it and started it again, now it carries on.
- A rounded float rate in a movement curve drifts its phase over seconds (null 78 to 84 dB): keep rates in double.
- Displays: SPECTRUM's ground, words and zone are stored layers (only the tones are drawn while notes play); the lane display and the shelves are not
  drawn again when nothing they show changed; FM's side tones work out each J once for both sides. `soundNow` (0.75 ms with 400 tones, only while
  a control moves) was left: its time is spread evenly.

## 2. Measure first

- **Find where the time goes before optimising.** `valgrind --tool=callgrind` on the CPU bench gives instructions
  per function and per source line (`callgrind_annotate --auto=yes`); it is steadier than wall time in the container.
  Remember one AVX instruction does 8 floats of work, so scalar code is under-weighted in instruction counts.
- **Ask the compiler what it vectorised:** `clang++ -O3 -mavx -Rpass=loop-vectorize -Rpass=slp-vectorizer
  -Rpass-missed=loop-vectorize`. Check every hot loop, for both `--target=x86_64-apple-macos10.13 -mavx` and
  `--target=arm64-apple-macos11` (clang cross-compiles a header-free extract of the loop; finding 1 was caught this way).
- **Prove "same" with a checksum** of every output sample (FNV-1a over the float bits of L and R), before and after,
  in several settings. Anything that is not bit-identical gets the null test against today and an error in dB.
- Wall time in the container is noisy (+-10 %): take the least of several runs, compare in the same session.

## 3. Sine oscillators

One sine, per sample. `w` = 2 pi f / sr.

| Form | Per sample | Notes |
|---|---|---|
| `sin()` call | ~20-40 ns | never per sample |
| Table + linear interpolation | load, 2 mul | gathers do not vectorise well; accuracy set by table size (Sshaper's `kCosT`, 4096 points: 3e-7) |
| Polynomial of the phase | ~8 FMA | vectorises fully; 7th-order sine / 8th-order cosine reach 5e-9 (Reynolds); good when the phase is pushed around (FM) |
| Complex rotation (coupled form) `z *= e^{iw}` | 4 mul, 2 add | Sshaper today. Exact quadrature, amplitude drifts slowly: renormalise once a block (`g = 1.5 - 0.5 |z|^2`, Sshaper does) |
| Magic circle `u -= k v; v += k u` (`k = 2 sin(w/2)`) | 2 mul | stable, outputs half a sample out of quadrature |
| Vicanek quadrature (`k1 = tan(w/2)`, `k2 = sin w`) | 3 mul | equal amplitude, exact quadrature, stable, accurate at low w; small amplitude change when w changes |
| Direct-form resonator `y = k y1 - y0` (`k = 2 cos w`) | 1 mul, 1 sub | inaccurate at low w in float (k is near 2) |
| Reinsch `u += v; v -= k u` (`k = 4 sin^2(w/2)`) | 1 mul, 2 add | accurate at low w (k is small, so stored with full relative precision) |

**Measured accuracy** (`research/dsp/lowf.cpp`, one sine, re-seeded exactly each 64-sample block, error against
double-precision `sin`):

| f | resonator | Reinsch | rotation |
|---|---|---|---|
| 20 Hz | -85 dB | -139 dB | -119 dB |
| 55 Hz | -92 dB | -138 dB | -126 dB |
| 440 Hz | -99 dB | -140 dB | -124 dB |
| 3 kHz | -110 dB | -153 dB | -119 dB |

**Measured speed** (`research/dsp/sines3.cpp`, 256 sines, 64-sample block, ns per sine-sample, clang 18):

| | today's loop | swapped, 16 wide | resonator, best width | Reinsch, 32 wide |
|---|---|---|---|---|
| `-mavx` (the Mac build) | 0.189 | 0.147 | 0.111 | 0.114 |
| `-mavx2 -mfma` | 0.172 | 0.147 | 0.090 | 0.110 |

**The block trick that makes the one-multiply forms safe** [rounding]: keep the complex phasor as the truth. At the
start of each block seed the recursion from it (Reinsch: `u = im`, `v = im cos w + re sin w - im`); at the end advance
the phasor by `e^{i B w}` (a complex multiply by a per-tone constant made when the frequency is set, or B squarings
as Sshaper's quiet path already does). Frequency is constant inside a block anyway, so the recursion's
own drift is thrown away every block. No error builds up and the phasor stays available for the quiet path, FM and
the display.

**Loop shape matters as much as the formula:**
- Hold a group of sines in registers for the whole block (sines outer, samples inner) and add into a per-sample,
  per-lane buffer `acc[64][W]`. With W = 8 the addition order is the old one (bit-identical) but it is slower; W = 16
  is faster and differs by rounding (Sshaper 15e). Index the buffer by the lane itself (`acc[j][q]`): `acc[j][q & 7]`
  stopped clang vectorising and made the engine 3x slower.
- Measured in the engine, the one-multiply recursion at 16 wide was no faster than the rotation (the microbench gain
  needs 32 wide and FMA): check a microbench win in the real engine before keeping it.
- A recursion is a dependency chain (each sample waits for the last): one group of 8 is latency-bound. Run 16-32
  independent sines per pass so the CPU has work while a multiply finishes (Reinsch needs 32: its two steps are
  serial).
- Apple Silicon has four 128-bit FP pipes (Firestorm); Intel AVX has two 256-bit. Both want many independent chains.

## 4. Many partials at once

- **Skip what cannot be heard** [close]. Sshaper already keeps the loudest `MAX_SINES` and turns tones 100 dB under
  the voice's loudest by the whole block in one step (`QUIET_DB`). The literature goes further: drop partials under the
  threshold of hearing and under the masking of louder neighbours (Lagrange and Marchand: triangular spreading,
  -10 dB offset, +27 dB/Bark on the low side, -15 dB/Bark on the high side; partials sorted by level, a skip list for
  the mask). On dense spectra that can remove a large share of partials; the cost is a per-block sort.
- **Exactly harmonic partials: Clenshaw** [rounding]. `sum a_k sin(k phi)` by the Chebyshev recurrence costs one
  multiply-add per harmonic per sample with no per-harmonic state (one `sin`/`cos` of the fundamental per sample).
  Only for partials at exact multiples of one phase: Sshaper's DRIFT, wobbles and cents per tone break that, so it
  fits a plain harmonic oscillator, not Sshaper's tones. Horner on powers of `e^{i phi}` is the complex variant
  (~4 mul per harmonic).
- **Inverse-FFT additive (FFT^-1)** [close]. Write each partial as ~9 bins of a window's spectrum into a frame, one
  inverse FFT per hop (Freed, Rodet, Depalle: N = 256, half overlap, a triangular window in time; about N d / K = 14x
  fewer operations than oscillators). Frequencies and levels are constant inside a frame, phases are matched at the
  crossover; fast glides need short frames, which eats the gain. It wins with hundreds to thousands of partials; noise
  is added in the same frames. A redesign, not a drop-in.
- **Polynomial additive (PASS)** [close]. Approximate each sine with a quadratic over a fraction of its period and
  sum all partials' coefficients, so one polynomial is evaluated per sample; cost follows the mean frequency, not the
  partial count (Robine, Strandh, Marchand). Beats a resonator bank for thousands of low partials (2500 partials under
  ~300 Hz mean); errors 28-79 dB SNR depending on degree: too coarse for Sshaper's levels.

## 5. Stereo and width

- Per-tone pan costs one extra multiply-add per tone-sample (+27 % per sine measured). Fold the pan into the level
  ramp (`amL = am gl`, `amR = am gr`, both ramped) to save a multiply [rounding].
- Group tones into a few pan positions (e.g. 16 buckets), sum each bucket mono, pan the buckets [close]: the cost
  becomes mono plus 16 pans. Width then moves in steps of 1/16 of the field.
- Mid/side: render mid once and side as the same tones with `gain = width x side position`: no cheaper than L/R gains.
- WIDTH 0 must stay the exact mono path (Sshaper does: one sum, copied to both sides).

## 6. Detuned copies (unison, SHIMMER)

- Each copy is a full oscillator per tone, so N copies cost N times the sine loop: there is no exact shortcut while
  each copy has its own pan. (`sin a + sin b = 2 sin((a+b)/2) cos((a-b)/2)` turns two copies into one sine times a slow
  cosine, but only when both copies go to the same place; and with a detune in cents the difference frequency grows
  with pitch, so it is not slow for high partials.)
- Make sure the copies' loop vectorises (finding 1): give each copy its own `__restrict` pointer instead of indexing
  one array at `x` and `n + x`.
- Copies share level ramps and filters: compute those once and reuse (Sshaper does).
- A delay-line chorus is far cheaper (cost independent of partial count) but sounds different: auditioned for SHIMMER
  and turned down (user 12-13: the copies have "more quality").

## 7. FM

- **Per-sample phase modulation** (Sshaper's "true" FM: carrier rotation, modulators' rotations, `cos`/`sin` of the
  pushed phase): the cost is the `cos`/`sin`. Run 8 carriers side by side in SIMD lanes with the polynomial sin/cos
  from section 3, and keep a per-lane accumulator (a single scalar `acc +=` across carriers blocks vectorisation).
  Measured 4.6x (AVX) / 5.2x (AVX2+FMA) on 8 carriers with 2 modulators, -132 dB from the table version [rounding].
- **The spectral form (Jacobi-Anger)**: `sin(c + I sin m) = sum_k J_k(I) sin(c + k m)`. With harmonic carrier and
  modulator every sideband lands on a harmonic, so FM could be written as extra levels and phases on existing
  harmonics at control rate. It is exact only while every sideband keeps the carrier's and modulator's own wobble
  (`f_c + k f_m`, each with `wobble_c + k wobble_m`); collapsing sidebands onto the harmonic's own oscillator loses
  that, and the level-only version is what the user rejected (12-15: "cheap sounds cheap"). Sideband count per
  modulator is about `2 (I + 1)` (Carson's rule), so for Sshaper's depths (up to 24) a sideband bank is dearer than
  per-sample FM. Keep per-sample FM; make it vectorised.
- Two modulators: the spectrum is the product of two Bessel expansions (sidebands at `c + j m1 + k m2`): one more
  reason to compute it in the time domain.
- FM aliasing: sidebands above Nyquist fold back. Cap the index by `(Nyquist - f_c) / f_m` per carrier or fade
  carriers whose sidebands would fold [changes].

## 8. Noise and filters

- Sshaper's noise bands: white noise into two Simper SVF band-passes per band, vectorised across bands, at ~10
  operations per band-sample. Fine at 48 bands.
- **Narrow-band noise as a modulated sine** [close]: a band of width B at `f_c` equals a sine at `f_c` times a
  complex low-pass noise of width B/2. The low-pass noise changes slowly, so it can be made at a reduced rate (once
  every 8-16 samples, interpolated) and the band costs about one rotation. The band shape differs from the
  two-pole band-pass (whatever low-pass shape is chosen); match it by ear.
- **Noise from an inverse FFT** [close]: random phases, magnitude = the bands' summed shape, overlap-add; the cost
  no longer depends on the band count.
- **Filter coefficient updates**: an SVF needs `tan(pi fc / sr)`; per block, not per sample, unless the cutoff is
  modulated at audio rate. Use a rational or polynomial `tan` approximation when it is per sample (keep it accurate
  near Nyquist, or clamp `fc` to ~0.45 sr).
- Process several filters (bands, voices, or L and R) in one SIMD register instead of one filter's samples:
  a recursive filter cannot be vectorised along time.

## 9. Control rate

The biggest share of a moving Sshaper sound (finding 2).

1. **Structure of arrays, then vectorise across tones** [rounding]: the per-tone block work (wobble curves, drift,
   cents to ratio, dB to gain, cut gains) is the same arithmetic on 256 tones. Lay each quantity out as an array and
   write the math once for 8 tones at a time; branches become blends.
2. **Fast `exp2`, `log2`, `pow`** [rounding / close by accuracy]: `2^x` = exponent bits from the integer part (shift
   `(i + 127) << 23` into a float) times a polynomial on the fraction. Accuracy needed: 0.01 cent is a relative
   error of 6e-6; 0.01 dB is 1.2e-3. A degree-5 polynomial (Cephes-like, 1e-7) is cents-safe; degree 3 (1e-3) is only
   good for gains. `pow(a, t)` = `exp2(t log2 a)`. dB to gain: `exp2(dB x 0.16609640)` (Sshaper already does).
3. **Trig per block**: advance slow phases by rotation, not `cos`/`sin` calls (Sshaper does for the swells);
   for the rest use the polynomial sin/cos in turns. Sshaper's `targets` still calls `tan` (2.3 M calls in the bench
   scene) and double `exp2` (7.2 M).
4. **Look-ups**: replace linear searches over tones (`findS`) with a small open-addressing hash or a kept index.
5. **Update less often, interpolate**: Sshaper already works out moving voices every other block (`glideAll`,
   measured within 0.3 ct / 0.2 dB). Further steps (every 4th block, linear in between) are [close].
6. **Envelopes per block**: a segment with a known curve can be stepped per block and ramped linearly inside it
   (error = the curve's bend over 64 samples) [close], instead of a per-sample `pow`.
7. **Cache results while nothing moves** (Sshaper's reuse when the signature is unchanged, `WobCache`): the cheapest
   work is work not done. Same idea: sleep on silence, bit-exact (`RULEBOOK.md`).

## 10. CPU level

1. **Vectorisation rules of thumb**: structure of arrays; `__restrict` on every array parameter; one array per
   stream (never `x` and `n + x` in one array); a fixed lane count (8) with per-lane accumulators; no scalar
   reduction inside the loop; no function calls or table gathers in the hot loop; pad to a multiple of the width with
   silent entries (Sshaper does).
2. **AVX2 + FMA with a safe fallback**: the Mac build uses `-mavx` (every Intel Mac from 2011). The user's 2015
   Intel Mac almost certainly has AVX2 and FMA (Haswell and later), which gives 5-15 % on the whole engine and doubles
   the gain of the one-multiply oscillators. GCC's `target_clones` needs ELF and does not work on macOS; instead
   compile the render kernels twice (one file with `-mavx2 -mfma`), choose a function pointer at load with
   `sysctlbyname("hw.optional.avx2_0")` (or `__builtin_cpu_supports("avx2")`), and keep the AVX version for older Macs.
   FMA changes rounding [rounding].
3. **Apple Silicon**: NEON is 4 floats wide but there are 4 pipes; the same code shapes win. `-O3` on arm64 needs no
   extra flags.
4. **Denormals**: numbers below ~1e-38 can cost ~100 cycles per operation on Intel (a 2009 Mac Pro measured 3x the load
   on silence). Decaying states (one-pole glides towards 0, release tails, filter memories) are where they appear.
   Set flush-to-zero once per `perform` call and restore it after: x86 `MXCSR |= 0x8040` (FTZ + DAZ), arm64 `FPCR`
   bit 24 (FZ). Hosts differ in whether they set it; setting and restoring is the safe pattern (JUCE's
   `ScopedNoDenormals`). Gen~ has `fixdenorm` for the same job.
5. **`-ffast-math`**: lets the compiler reorder sums (more vectorisation) but also removes NaN/Inf checks and changes
   results; prefer explicit per-lane accumulators and `#pragma clang loop vectorize(enable)` on a chosen loop.
6. **Memory**: keep a voice's hot arrays together and small (Sshaper's 256 tones x 8 floats fit in L1); copy the
   active tones into packed scratch arrays per block (Sshaper does) so the loop reads contiguous memory.

## 11. Other devices

- **Saturation / waveshaping**: aliasing is the cost driver. Options, cheapest first: antiderivative anti-aliasing
  (ADAA, first order: `y = (F(x_n) - F(x_{n-1})) / (x_n - x_{n-1})`, fall back to `f((x_n + x_{n-1}) / 2)` when the
  step is under ~1e-5; adds half a sample of delay), then ADAA plus 2x oversampling, then 4x oversampling (4x the
  cost of the shaper and its filters).
- **Oversampling filters**: polyphase IIR half-band filters (two all-pass chains, each running at the low rate) are
  the cheapest steep up/down-samplers; linear-phase FIR half-bands when phase matters (every other tap is zero).
- **tanh**: `x / sqrt(1 + x^2)` (one reciprocal square root, ~0.45 ns) or a "morphed" tanh (odd 5th-order
  polynomial for sinh, then `s / sqrt(1 + s^2)`, 2e-4, ~0.55 ns) against ~6 ns for `tanh()` (Levien).
- **Convolution / long FIRs**: uniformly partitioned FFT convolution; non-uniform partitions (small first blocks,
  growing later) for zero latency with long responses (Gardner 1995; a low-latency implementation: AES e-library 16047).
- **Threads**: Live runs one track's device chain on one thread; a heavy device cannot be spread over cores by Live.
  Worker threads are for non-real-time work (analysis, tables), handed over by pointer (`RULEBOOK.md`, "C++ engines
  and threads"); splitting the audio itself across threads adds a buffer of latency and scheduling risk: avoid.
- **Variable work per buffer**: Live's meter shows the worst buffers. Spread rare heavy work (note-on setup, plan
  rebuilds) over several blocks instead of doing it all in one (Sshaper's open "chord-change peak").

## 12. Checklist for a new engine

1. CPU bench in `tools/tests` from day one (the device's heaviest realistic case, % of a 128-sample buffer).
2. Hot loops in structure-of-arrays form with `__restrict`, checked with `-Rpass` remarks on both Mac targets.
3. Oscillator banks: phasor as the truth, a one-multiply recursion per block, 16-32 tones per pass.
4. Control work per block, vectorised across tones, with fast `exp2` / polynomial trig of known accuracy.
5. FTZ/DAZ (x86) and FZ (arm64) set and restored in `perform`.
6. A checksum test for every optimisation that claims [same]; a null test in dB for [rounding].

## Sources

- M. Vicanek, "A New Recursive Quadrature Oscillator" (2015): https://www.vicanek.de/articles/QuadOsc.pdf
- "A New Contender in the Quadrature Oscillator Race", DSPRelated: https://dsprelated.com/showarticle/1467.php
- A. Freed, X. Rodet, P. Depalle, "Synthesis and Control of Hundreds of Sinusoidal Partials on a Desktop Computer
  without Custom Hardware" (FFT-1): https://cnmat.org/~adrian/FFT-1/FFT-1_ICSPAT.html
- J. O. Smith, Spectral Audio Signal Processing, inverse-FFT synthesis: https://ccrma.stanford.edu/~jos/sasp/Efficient_Specialized_Methods.html
- M. Robine, R. Strandh, S. Marchand, "Fast Additive Sound Synthesis Using Polynomials", DAFx-06:
  https://pageperso.univ-lr.fr/sylvain.marchand/Publications/dafx06-p_181.pdf
- M. Lagrange, S. Marchand, "Real-time additive synthesis of sound by taking advantage of psychoacoustics", DAFx-01:
  https://dafx.de/paper-archive/details/W6wSCZlVYHru2XuXifjH7g ; and https://pageperso.univ-lr.fr/sylvain.marchand/Publications/jim07.pdf
- "Algorithms for additive synthesis" (Horner, Clenshaw): https://sampledharmonies.blogspot.com/2015/01/algorithms-for-additive-synthesis.html
- Clenshaw algorithm: https://en.wikipedia.org/wiki/Clenshaw_algorithm
- M. Reynolds, sin/cos of pi x polynomials: https://marc-b-reynolds.github.io/math/2020/03/11/SinCosPi.html
- Fast exp2 comparison: https://gudgud96.github.io/2024/01/02/exp-2
- R. Levien, sigmoid / tanh approximations: https://raphlinus.github.io/audio/2018/09/05/sigmoid.html
- Higher-order FM spectra (Bessel expansions): https://ar5iv.labs.arxiv.org/html/2305.07909 ; CCRMA "An Introduction
  to FM": https://ccrma.stanford.edu/software/snd/snd/fm.html
- J. Chowdhury, ADAA notebook: https://ccrma.stanford.edu/~jatin/Notebooks/adaa.html
- Denormals: JUCE forum https://forum.juce.com/t/state-of-the-art-denormal-prevention/16802 ; KVR
  https://www.kvraudio.com/forum/viewtopic.php?p=8314064 ; Gen `fixdenorm` https://docs.cycling74.com/api/latest/max8/refpages/gen_dsp_fixdenorm
- GCC function multiversioning (ELF only): https://gcc.gnu.org/onlinedocs/gcc/Function-Multiversioning.html
- Apple Firestorm execution units: https://dougallj.github.io/applecpu/firestorm.html
- Ableton, multi-core in Live: https://help.ableton.com/hc/en-us/articles/209067649
- Non-uniform partitioned convolution: https://www.aes.org/e-lib/browse.cfm?elib=16047
