# Sshaper — Handoff

_Last updated: 2026-12-09 (build 2026-12-08d)_

## Start here (a fresh chat)
1. Read the repo's `RULEBOOK.md` first, then this file. The design's agreed decisions are in the project files
   `shaper/timbre-test/RULES.md`; the latest mockups in `design/` (v23 is current).
2. Code lives on branch `claude/project-thread-n4v31z` (and on `main` once the user merges its pull request). Earlier
   thread branches (`claude/project-thread-4l1avz`: 08b-08c envelopes / SWEEP / cuts / CPU) are all merged in here.
3. Build and release: every push to `main` or `claude/project-thread-n4v31z` that touches `devices/sshaper/**` runs
   `.github/workflows/sshaper.yml`: the offline gate (engine_test, display_test, build_device.py, check_view.js on every
   view), then the macOS build, then it replaces the release `sshaper-latest` (`sshaper-mac.zip`). So push only after
   the user says go, and only from one branch at a time: a push from a branch without the newest build overwrites it
   (that happened once, 12-08: 08b replaced 08c).
4. Every build: bump `source/engine/version.h` (`YYYY-MM-DD` + letter), update this file and `INSTALL.md`, commit
   subject `Sshaper <version>: ...`. Before an engine change that should not change the sound, render references with
   `tools/tests/null_test.cpp` and compare after.
5. Local checks (from `devices/sshaper`): `g++ -std=c++17 -O2 -Wall -Wextra -o et tools/tests/engine_test.cpp && ./et`
   (about 30 s), `g++ -std=c++17 -O2 -o dt tools/tests/display_test.cpp && ./dt /tmp`, `python3 tools/build_device.py`,
   `node tools/ui/check_view.js Sshaper/sshaper.<view>.js` (header, tone, follow, adsr, anchor).

## Agreed and not yet built
- Everything agreed up to 12-09 morning is in 08d.
- **AMP rhythms that vary** (user 12-09 03:16: "the amplitudes will be moved in different rhythms varying"; 03:36: "id
  want the amp modulation variation change in then. Dont build yet"). Today each tone's AMP dip is one fixed
  cosine of 1/2 .. 4 bars (`synth.h drift`). Proposed and wanted: each tone takes a tempo-synced rate from 1/16 .. 2
  bars incl. dotted and triplet values; a further pull on a tone adds a second rate (a shifting pattern) instead of
  only deepening the first; SYNC still pulls toward one shared pulse. Delivered as a ladder (today, rates down to
  1/4, 1/8, 1/16, 1/16 + second rate). Not to be built until the user says go.
- **MOVEMENT SWEEP, the press sets the speed** (user 12-09 08:24 "that I actually quite like"; mockup
  `design/gesture_I_movement_press_speed.html`; G and H were rejected: not one motion / "a downgrade to the wheel",
  shake / rings+hold / draw-the-wave "too whack"). Where you press along WOBBLE or AMP = speed (slow at the arc's
  start, fast at its end); the wheel itself turns into the sweep view until the commit (no new circle pops up); slide
  into the middle ring to aim, then as SOUND SWEEP: swing = which tones, out = range (cents / dB dip). CALM the same,
  no speed. Which tones, speed and range stay independent (user 08:05).
- **Speed is free, not synced** (user 08:27: "interval markers for clarity is good, but I don't want them fully
  synced, I wanna be able to do free movement"): the arc shows beat-interval markers, the speed is continuous (no
  snap). Supersedes "tempo-synced rates" in the AMP item above.
- **Symmetric spread** (user 08:27: "whichever side I spread, both sides spread equally"; in mockup I): swinging either
  way widens the band equally on both sides of the aim point (clamped at the low / high ends, so aiming near an end
  still gives a one-sided band). The same in SOUND SWEEP (user 08:28: "can this be implemented in the tone wheel
  too?"; agreed, `circle.h sweepTo`).
- Mockup **v24** (`design/mockup_v24.html`, 12-09, for the user to judge): the device with both wheels playable as agreed
  above (SOUND SWEEP turns its own wheel into the sweep view too), plus guides for the eye: a speed ruler on WOBBLE /
  AMP (ticks grow toward fast, beat marks labelled, a ghost tick and readout on hover), the hovered arc lit with a
  "press: ..." tag, the middle ring breathing with a lead line until aimed, the tones as dots on the sweep ring, depth
  rings with values, and an after-glow of the kept band. v24b (user 12-09 10:01): the dots fade with their level (PRUNE
  99 % is nearly gone); the speed marks sparse (one small tick per beat value, three named only on the hovered arc);
  no text on the wheel ("where = speed" dropped): the hover hint sits in the panel header ("→ amp ≈1/8"), the step text
  in the show-case; the **show-case**: from the press until the commit or cancel, the whole middle section shows the
  spectrum with what the pull does to each tone (old level dark behind, ADD candidates dashed, movement live). The
  user liked the tone dots and the guide text; the rest to be judged. v24c (user 10:08): on the press the dot starts in
  the middle (it then moves with the mouse's movement), so aiming starts at once; noise is drawn apart from sines (a
  soft smear on an inner track of the wheel; a soft hill as wide as its band in the show-case; sines thin bars).
- **MOVE slider to the MOVEMENT group** (user 12-09 10:12, "just note"): MOVE (Live "Move Amount", 0..200 %) scales
  all movement (WOBBLE pitch / level up to x2; AMP dips, not past full depth) and nothing of the timbre; it sits under
  TONE only because it came before the MOVEMENT group (04f). Order MOVE, SPEED, SYNC; the same Live parameter, so sets
  and automation keep working (`sshaper.tone.js` S / SY).
- **Ideas for a fourth section** (user 12-09 10:16, "think creatively"; mockup `design/gesture_K_new_sections.html`,
  playable with sound; not agreed): ONSET (per-tone envelopes: BLOOM / PLUCK / STEADY; Claude's pick), BODY (resonant
  peaks: CARVE / SMEAR / DAMP), PLACE (per-tone stereo: WIDEN / ORBIT / CENTRE), GRAIN (ROUGH / SHIMMER / PURE), TUNE
  (STRETCH / SNAP to a chord / SCATTER). Same press-band-amount gesture; each kept pull a point on a fourth lane.
- The user found none of those five worth adding (10:33). Second set (mockup `design/gesture_L_more_sections.html`,
  playable with a keyboard and velocity; not agreed): TOUCH (velocity: BRIGHTEN / SOFTEN / EVEN; Claude's pick), KEYS
  (keyboard scaling: RISE / FALL / EVEN), ECHO (per-tone delays: SPRAY / FREEZE / DRY), BREED (sum / difference
  offspring and saturation: FUSE / HEAT / CLEAN), VARY (note-to-note variation: JITTER / WANDER / LOCK).
- BLEND stays (user 08:27 agreed it is not the same as a full-spread ADD: it swaps the range's tones for a new timbre's).

## Open questions
- AMP rhythms: smooth pulses (tremolo) or choppier (gate)?
- AMP tone picking: today random (shuffled, by audible weight); proposed to aim it like the SOUND arcs (left low,
  right high, SPREAD wide). Not yet agreed.
- The user's Live test of 08d.

## What it does
A Max for Live instrument that builds timbres sine by sine (harmonic, inharmonic and noise layers, each tone with its
own wobble) and shapes them with two circles; every kept change is a point on a memory line (TIMBRE for the sound
circle, MOVEMENT for the movement circle) that notes play from (drag, road, sequence, per line). The design is in the project's `shaper/timbre-test/RULES.md` (agreed decisions).

## Current state
- Build **2026-12-03c** on branch `claude/project-thread-n4v31z` (round 2 after the user's first Live test of 03b,
  "came out conservative"): sound add 15-60 rolls without tension, blend 60-160 rolls (~90 blocks), movement +
  groups move pitch (20-100 cents) and level at once and steal blocks from their old groups, half of + items start
  new groups, safe centre (15 % of the radius), re-deal per circle, Reroll (fresh line from a new seed; Undo right
  after brings the old line back), TONE panel (Harmonics, Noise, Tilt), backward road / short-road tags stacked in
  rows. Mockup v05.
- Build **2026-12-03d** (round 3, after the user's 03c test): level keeper ramped per sample (the 1378 Hz whine),
  Inharmonic dial replaces Harmonics, strength squared, Seq lines removable by a click, harmonic and noise slots up
  to 128 evenly per octave, press-and-hold list for road / short-road times.
- Build **2026-12-04a**: movement crowding (48 groups; + widens the groups it joins by the crowding, ceilings
  +-600 cents, +-24 dB, 0.02 s); plan entries hold their groups sparsely (up to 4 a block) so 48 groups stay cheap.
- Build **2026-12-04b**: the fundamental ducks under a rich sound (from -20 dB, 1 per 2, at most 12 dB, 50 ms); the
  dominance cap stays against its undimmed level. Movement is on hold ("the weak point now", user 12-04).
- Build **2026-12-04c**: forgiving Seq drawing (snap to the nearest commit within the line's band).
- Build **2026-12-04d** (mockup v08, approved; the big build): movement on its own memory line with a per-tone
  wobble (no groups) and slow swells (1/2 .. 4 bars); each line has Drag/Road/Seq (Seq steps both), shift (one
  commit a click) and stretch (1/2 .. 2x around the leftmost mark); TONE: Inh, Noise, the new Tilt (-12..+6 dB/oct,
  high end first) and Harm Stretch (+-2 st at the 8th harmonic); EQ page: FOLLOW (Inh / Noise 5..100 %, anchor A2),
  the EQ curve (L shelf, bumps 1 and 2, H shelf, filter F with resonance; follows the note fully), the FILTER and
  AMP envelopes; two pages in the middle section (820 px wide); the memory lines, cursors, roads and steps saved in
  the Live set (8 pattr stores). Renders: project files `shaper/prototype/before-04c.wav`, `after-04d.wav`.
- Build **2026-12-04e** (user 12-04, after seeing 04d): Seq picks up the drawing over the lane's whole height and a
  double-click anywhere in the lane (not a time tag) clears; the EQ display is pinned to the note (-2 .. +10 octaves;
  only the Hz labels slide).
- Build **2026-12-04f** (user 12-04): CPU work (wobble numbers stored per tone, nothing recomputed while still,
  tones 100 dB under the voice's loudest skipped, several tones a step): heaviest sound 4 notes wobbling 19.4 ->
  14.6 %, still 12.2 -> 3.9 % of one core (bench). Mockup v09 lines (line at the bottom, 3 tag rows); the lines'
  stretch maximum from the line's length; MOVE AMOUNT replaces Harm Stretch; Reroll / Undo under TONE;
  Operator-style FILTER and AMP envelopes (initial, peak, sustain, end; diamonds bend each segment).
- Build **2026-12-05a** (user 12-05, mockup v10): strength as audible change (`engine/ear.h`: 42 ERB bands,
  Zwicker's 0.23 exponent; the add deal rolls until EAR_TOP 1.7; the header shows the brain's K map); the missing
  fundamental replaces 04b's ducking; glue ("together" per movement point, 0 .. 0.7; - gathers over the first half
  of its arc); Random order rolls a step per chord note; filter slope 12 / 24 and default 15 kHz at A2; EQ bump 3,
  alt-drag Q, EQ FOLLOW; the second page is SHAPE; FOLLOW in the TONE column; outlined tabs; re-deal arrow flash;
  Reset (double-click; every parameter but the page; Undo right after brings it all back); Undo brings back a lane
  cleared by a double-click. Saved state format 2 (the togethers). Before/after renders: project files
  `shaper/prototype/hearing/build-05a-before-after.zip`. CPU (heaviest sound): 4 notes wobbling 15.3 %, 8 notes
  32.1 %, 4 still 4.2 % of one core (04f: 14.6, 30, 3.9).
- Build **2026-12-05b** (user 12-05, to try): along the sound + arc is where the new tones lean (left low, middle
  anywhere, right high; loose); + takes its whole deal, the distance alone says how much (`Brain::buildAdd`).
- Build **2026-12-05c** (bug fix, user 12-06): voices play the loudest 256 sines / 48 bands (`plan.h keepLoudest`)
  and a tone left without an oscillator is retried every block; before, new tones on a big sound never sounded.
- Build **2026-12-06a** (user 12-06): the sound + arc is a sliding aim (left 0.5 octaves over the note, middle the
  mids ~3.5, right 6.5) with no "anywhere" share; the SPREAD dial (Live parameter "Spread", 0.3..4 oct, 1) in the
  SOUND circle's bottom-left corner sets how far around the aim new tones land (`Brain::buildAdd`, `setSpread`).
  Measured offline: new tones' mean octave 1.1 / 3.3 / 6.2 (left / middle / right), 96-97 % within 1.5 oct of the
  aim; SPREAD 0.3 keeps them 0.22 oct (rms) from it, SPREAD 4 1.53 oct.
- Build **2026-12-06b** (user 12-06, mockup v11 `design/mockup_v11.html`): SPREAD / SYNC knobs drawn by the circles
  (bottom-right; a Live dial over the circle was hidden in 06a); sound - aims like + (`Brain::buildPrune`); movement:
  SYNC sets the glue every pull moves toward, - only calms, the third arc picks the speed (slow .. fast) and its reach
  how many take it; FILTER envelope levels 0..1 of the new Fenv Amount (Operator-style, starts as a rise and fall);
  envelope times from 0 ms; FOLLOW knobs drawn in `sshaper.tone.js` with values beside; tabs centred; dim group lines;
  the held slice glows. `build_device.py` now fails if a Live control touches a C++ display (RULEBOOK).
- Build **2026-12-07a** (user 12-07, mockup v12): AMP DRIFT, the MOVEMENT circle's bottom-left knob (Live parameter
  "Amp Drift", 0..24 dB, 12): a moving tone's loudness dips over its slow swell (`synth.h wobble`, `swellDb`).
  Measured: moving tones' 1 s mean level spans 6.1 dB over 4 bars at 0, 16.2 dB at 24.
- Build **2026-12-07b** (audio audit item 1, user 12-07 "just fix first"; audit: project files
  `shaper/audit/AUDIT.md`): the output limiter is a true-peak look-ahead safety limiter (`engine/limiter.h`: 4x
  true-peak detection, 91-sample S-shaped gain dive, 80 ms release, -1 dBTP; the device declares 96 samples of
  latency). Voice levels are unchanged and nothing follows the number of notes (user 12-08: "dont do this
  automatically. I can always adjust manually"; a first version turned chords down by note count and was dropped).
  The engine has `gainDb` (GAIN, mockup v20: off .. +6 dB before the limiter, 5 ms glide); its dial is not built yet.
  Measured on 8-note chords of rich sounds (limiter working 87-100 %, up to -4 dB, as before): the gain's movement
  above 2 kHz is 44 dB lower than the old one-sample limiter's (above 500 Hz 15 dB lower), so what it adds stays next
  to the tones instead of spreading as crackle; true peak under -0.6 dBTP (was +0.2). Renders: project files
  `shaper/audit/limiter-fix/`. Audit items 2-5 are open (user: fix item 1 first). Not released (user: listen first).
- Build **2026-12-08a** (user 12-08: "yes, good, ok, build"; mockups v13 .. v21, the plan in RULES.md and
  `DESIGN.md`): a third memory line, AMP (`Brain` lines TIMBRE / MOTION / AMPL; its points are `MoveState`s whose
  `Wob.db` is a tone's slow loudness drift, DRIFT_TOP 24 dB); the MOVEMENT wheel's arcs are WOBBLE (+), AMP (drift
  on the AMP line) and CALM (both lines, one undo); AMP DRIFT's knob is gone (the parameter stays, unused). SPEED
  (the movement's turn, 0.05 .. 0.4 s) and SYNC are TONE column sliders; GAIN a vertical slider at the column's right
  (`Engine::gainDb`, -70 = off .. +6 dB). Each line has its own ORDER (Order / Move Order / Amp Order). Three layer
  level envelopes (HARMONIC, INHARMONIC, NOISE; start flat) on the AMP page beside the master AMP envelope. The filter
  is drawn and played as a real low-pass (`Engine::filterDb`, 12 / 24 dB per octave, a resonant bump up to ~12 dB).
  Pages SEQUENCE / FILTER / AMP; the lines: one lane in focus, two strips, a ghost point while a wheel is pulled, a
  shift bar with two stretch handles. Every TONE slider, GAIN, ANCHOR, EQ FOLLOW and every A / D / S / R box is a
  see-through Live control over the jsui that draws it, so a click selects it for automation (user 12-07). Saved
  state format 3 (the AMP line). CPU offline: 8 voices all wobbling 36.2 % of one core (container).
- Build **2026-12-08b** (mockup v22, gestures D and E; user 12-08): envelopes drawn to fill 85 % of their well (the
  scale frozen while dragging), dragged on their own log scale (250 px from 3 ms to 10 s, Shift 10x finer, 0.5 dB a
  pixel); FILTER envelope 5 / 600 ms / 85 % / 200 ms with AMOUNT 0; the layer envelopes 0 ms up, full, 2 s down (the
  sound as before: a 0 ms layer attack jumps). SPEED is a rate (new parameter Move Speed, 0.35x .. 2.8x, right =
  faster). The EQ picture is pinned to where the EQ sits (EQ FOLLOW 0: the handles stay still); the grey partials are
  what the newest note plays now (`Engine::readLive`, after EQ, filter, TONE and every envelope). The lines: lanes
  keep their order (TIMBRE, MOVEMENT, AMP) and open in place; FADE a vertical slider at the TIMBRE well's wall; a
  click on a tag opens the list of times (1/32 .. 4 bars; 1/32 and 4 bars appended as indices 6 and 7), a click
  picks; hover a leg to light it up, a click in its bracket takes it out (a Road leg with its end marker, the first
  with its start marker); legs that overlap share the height in equal rows. 5 px margins on every page; GAIN's word
  on TONE's line. The A / D / S / R boxes draw their own values (so typing shows); the strip leaves their insides
  bare. ANCHOR: a click opens an OCTAVE (1..5) and NOTE menu (`sshaper.anchor.js`, a jsui in front shown by
  [thispatcher]); the box is an invisible live.text, so ANCHOR is no longer clicked into automation. SOUND's WHEEL |
  SWEEP switch (new parameter Sound Gesture): SWEEP is one held press for ADD, BLEND and PRUNE over a band of the
  spectrum, candidates dealt once at the press (`Brain::sweep`).
- Build **2026-12-08c** (mockup v23 and gesture F; user 12-08, "strt" and "start"): SWEEP's aim ring (inside 40 % of
  the sweep circle the start follows the mouse with a quiet thin slice, AIM_STR 0.35; crossing it locks the start,
  further out is stronger, swinging widens; back inside re-aims; letting go inside keeps nothing). The A / D / S / R
  boxes: Live draws them in front of the strip, see-through but for their number (Menlo 6, whole ms; Custom unit
  style 9); the strip draws the box, frame and letter. Envelopes on one fixed time scale that never rescales (A, D, R up
  to a third each at 10 s); dragged steeper (150 px from 3 ms to 10 s; ms boxes exponent 3.5). Road ORDER: up (first
  marker to last), down (last to first, each leg its own time), random (each note from a random marker, on to the
  last, never the same start twice running). Layer cuts: a LO and a HI cut per layer in fixed Hz (20 / 20000 = off),
  12 or 24 dB per octave, as Butterworth levels per tone at its pitch, applied with the layer envelope (after the
  dominance cap and the level keeper); the AMP display 12 px shorter and its strip a row taller for them. CPU: moving
  sounds about 43 % lighter (8 notes of the heaviest sound wobbling 37.6 -> 21.3 % of a core, bench): a voice that only
  wobbles works its targets out every other block, its tones' ratios and levels carrying on by their last step
  between (within 0.7 cent and 0.3 dB of every block's, `Engine::halveControl`); the filter as a gain (q once a block);
  a wobble's turn cached; a tone's (cos, sin) turned by small changes. `tools/tests/null_test.cpp`: before / after
  renders, every exact change under -124 dB.
- Build **2026-12-08d** (built on 08c; user 12-08: "seamless blendy when I'm choosing the area"; "I need spread to also govern the
  blend"; the AMP slice "doesn't go far"): the sound arcs glide. A hold deals each arc once (+: rolls across the whole
  spectrum, `Brain::dealAdd`; -: the blocks there; blend: a new timbre); along every arc is the aim, and each tone takes
  a share by its distance (06a's Gaussian, SPREAD wide, against its own fixed draw, SHARE_SOFT soft), so the dot
  sliding fades tones in and out (`Brain::soundTarget`; plan entries carry their end amplitude, `Entry::ga/gb`). + and
  - take shares until EAR_TOP as before; blend moves the tones in its range toward the new timbre and leaves the rest.
  Measured: a 0.5 % slide changes the sound at most a tenth of a 30 -> 70 % move; new tones' mean octave 1.0 / 3.3 /
  6.2 (left / middle / right, as 06a). AMP pulls stack (+24 dB each, up to DRIFT_CEIL 60 dB), and the AMP arc's
  strength is straight (half a pull = 12 dB), the other arcs stay squared. The CPU test's level limit is 0.4 dB here (08d deals a different heaviest sound: 0.34 dB
  measured on one tone in one block). The first timbre (and Reset's) is a plain sine, the fundamental alone (user 12-09:
  "the first one is a sine"; `START_LO = START_HI = 0`, was 3 .. 8 rolls).
- Offline: worst case 8 voices x 326 blocks = ~52 % of one core (container); click probe 1.65 through a commit.
- Render for listening: project files `shaper/prototype/engine-demo-01.wav`.

## Structure
- `source/engine/`: `model.h` (blocks, wobbles, rolls with tension), `plan.h` (the way between two timbres or two
  movement states; `materialise` = a commit), `brain.h` (the two memory lines, cursors, deals, pull, release, undo),
  `synth.h` (8 voices, oscillators keyed by block id, noise bands, wobbles, tone / follow / stretch, EQ, filter,
  envelopes, limiter; one mailbox per command type), `controller.h` (brain + engine; the wrapper and the tests use
  only this), `state.h` (saving: the list, the split over 8 stores), `version.h`.
- `source/engine/ear.h` (05a): the ear's loudness profile (ERB bands) and how many picks reach an audible change.
- `source/display/`: `draw.h` (Painter, Carbon colours, accent `#469bc5`), `circle.h`,
  `line.h` (08a: three lanes, one in focus), `eq.h` (kind 0 the EQ, 1 the FILTER envelope, 2 the AMP page; the same
  formulas as the engine, the display test checks).
- `source/projects/`: `sshaper_tilde` (engine wrapper, saving), `sshaper.circle`, `sshaper.line`, `sshaper.eq`
  (jbox UI objects), `maxpainter.h`.
- `Sshaper/sshaper.header.js` (tabs, Undo, Reset, the FILTER page's read-out), `sshaper.tone.js` (TONE column:
  sliders, ANCHOR, GAIN), `sshaper.anchor.js` (08b: the ANCHOR menu), `sshaper.follow.js` (the FILTER page's left column: EQ FOLLOW, SLOPE), `sshaper.adsr.js`
  (the A / D / S / R strips under the FILTER envelope and the AMP page); `tools/build_device.py` (never hand-edit the `.amxd`; pages
  by [thispatcher] script show / hide), `tools/tests/engine_test.cpp`, `tools/tests/display_test.cpp`,
  `tools/ui/check_view.js`, CI `.github/workflows/sshaper.yml`, mockups in `design/` (v08 approved for 04d).

## Parameters (Live)
In order (new ones only at the end): Mode, Order, Inharm Fade (0-100 %, 40), Inharmonic, Noise (-24..+12 dB), Tilt
(-12..+6 dB/oct), Move Mode, Page, Harm Stretch (+-2 st), Inh Follow, Noise Follow (5-100 %, 100), Anchor (MIDI, 45),
Low Shelf / Low Gain, Bump 1 / Gain, Bump 2 / Gain, High Shelf / Gain (octaves over the note, -2..9; +-18 dB, 0),
Filter (-1..10 oct, 10 = open), Resonance (0..1), Fenv Initial / Attack / Decay / Sustain / Release, Amp Attack / Decay /
Sustain / Release (ms 3..10000; dB), then (04f) Move Amount (0..200 %, 100), Fenv Peak / End (oct), Fenv Att / Dec /
Rel Bend (-1..1), Amp Initial / Peak / End (dB), Amp Att / Dec / Rel Bend, then (05a) Bump 3 / Gain (5 oct, 0),
Bump 1 / 2 / 3 Q (0.3..6, 0.83), EQ Follow (0..100 %, 100), Filter Slope (12 dB / 24 dB), then (06a) Spread (0.3..4 oct, 1), then (06b) Sync (0..70 %, 0),
Fenv Amount (-6..+6 oct, +3), then (07a) Amp Drift (0..24 dB, 12). From 06b the Fenv Initial / Peak / Sustain / End levels are 0..1 of Fenv Amount (were
octaves; a set saved before 06b reads them differently) and every envelope time starts at 0 ms. Filter's default is 7.09
oct (15 kHz at A2) from 05a; Page reads Lines / Shape. Harm Stretch was removed in 04f (the engine keeps it at 0;
Later list). Then (08a) Gain (-70..+6 dB, 0; taper exponent 0.5), Speed (0.05..0.4 s, 0.14), Amp Mode, Move Order,
Amp Order, and the layer envelopes Harm / Inh / Noise Initial, Attack, Peak, Decay, Sustain, Release, End, Att / Dec /
Rel Bend (the master AMP's ranges; start 0 dB, 5 / 300 / 80 ms). From 08a Page reads Sequence / Filter / Amp; Amp
Drift is unused. Then (08b) Move Speed (0.35x .. 2.8x, 1.00x; taper 1.914; replaces Speed, which stays unused) and
Sound Gesture (Wheel / Sweep). Then (08c) per layer (Harm, Inh, Noise) Low Cut and High Cut (20..20000 Hz, off at the
ends; taper exponent 3) and Low / High Cut Slope (12 dB / 24 dB), 102 in all. From 08b the layer envelopes start at -60 / 0 ms / 0 dB / 2000 ms / -60 and the FILTER
envelope at 5 / 600 ms / 0.85 / 200 ms with AMOUNT 0 (Reset uses these). Plus 8 hidden stores State 0..7 (blobs).

## Decisions (and why)
- Plans are compiled on the main thread and handed over by pointer; the audio thread only evaluates them (no
  allocation). Oscillators are keyed by block id so glides and commits keep phase.
- While a circle is held every voice hears the preview (what is being shaped); the base is the sound at the cursor.
- A commit snaps the engine's cursor (a glide from the old place swept the line in 5 ms: a click).
- Blend uses the road rules; prune / add / movement use linear fades by the strength.
- Hand-picked numbers are marked HAND-PICKED in the code (deal sizes, 8 voices, caps, envelope, level keeper).

## Known issues
- Saving in the set is new in 04d and not yet tried in Live (the pattern is Lifegiver 15e's, proven).
- Page switching by [thispatcher] script show / hide is new here: to be confirmed in Live.
- The quiet-tone skip (04f) is a switch on a threshold, which RULEBOOK discourages; it sits 100 dB under the voice
  and the measured difference is -91 dB, so it is kept. `Engine::quietSkip` turns it off for tests.
- A chord in Seq mode is one step only if its notes arrive within 15 ms.
- Since 05b every + takes its whole deal, so sounds grow fast (500-1000 blocks after ~20 adds) though only the
  loudest 256 sines and 48 bands play; very long lines of such sounds may outgrow the 8 stores (232k numbers).
- Reset and its Undo set Live's parameters from sshaper~ (outlet 8 -> the dials): new in 05a, to be confirmed in Live
  (Live's own undo history gets an entry per parameter).

- 08a: the see-through Live controls (live.slider, live.numbox with every colour at alpha 0) are new: to be confirmed
  in Live that they draw nothing, take clicks and drags, and show in the automation chooser. The A / D / S / R
  number boxes are 9.5 px tall.

- 08b, to be confirmed in Live: a jsui leaves the A / D / S / R boxes' insides unpainted so the Live number boxes
  show through (their own text colour, 7 pt, Live's format: e.g. "5.00 ms", the FILTER sustain as "0.85"); the
  ANCHOR menu (a foreground jsui shown and hidden by [thispatcher], an invisible live.text under the box); the
  lines' hover (mousemove / mouseleave on sshaper.line).

- 08c, to be confirmed in Live: the A / D / S / R and cut boxes see-through but for their number (Menlo 6), over the
  strip's box, frame and letter; the cut boxes read plain Hz ("300", "20000": Live's Hz style did not fit); the 12 | 24
  buttons are drawn by the strip (a click sends "p <name>" to the hidden slope parameter). The master AMP envelope is
  as short as the layers' now (its boxes sit level with the layers' S / R and cut rows, a gap above them).

## Next step
The user's Live test of 2026-12-08d (`INSTALL.md`'s lists for 08d and 08c): the plain sine start, the glide on every sound arc, BLEND with SPREAD, AMP pulls going deeper, the SWEEP aim ring, the boxes' look and typing, the fixed
envelope scale and steeper drag, Road ORDER, the layer cuts, and CPU in Live's meter against 08b.
