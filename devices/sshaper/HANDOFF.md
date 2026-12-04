# Sshaper — Handoff

_Last updated: 2026-12-04 (build 2026-12-04c)_

## What it does
A Max for Live instrument that builds timbres sine by sine (harmonic, inharmonic and noise layers plus movement
groups) and shapes them with two circles; every kept change is a point on a memory line that notes play from
(drag, road, sequence). The design is in the project's `shaper/timbre-test/RULES.md` (agreed decisions).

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
- Proposed 12-04 (Claude Doc "Sshaper: movement on its own line"): movement as its own memory line, groups by region,
  slow tempo-synced swells; waiting for the user's OK on the numbers, then mockup v06.
- Offline: worst case 8 voices x 326 blocks = ~52 % of one core (container); click probe 1.65 through a commit.
- Render for listening: project files `shaper/prototype/engine-demo-01.wav`.

## Structure
- `source/engine/`: `model.h` (blocks, groups, rolls with tension), `plan.h` (the way between two timbres: road
  rules and the circles' linear fades; `materialise` = a commit), `brain.h` (memory line, cursor, deals, pull,
  release, undo), `synth.h` (8 voices, oscillators keyed by block id, noise bands, movement curves, limiter),
  `controller.h` (brain + engine; the wrapper and the tests use only this), `ring.h`, `version.h`.
- `source/display/`: `draw.h` (Painter, Carbon colours, accent `#469bc5`), `circle.h`, `line.h` (drawing + mouse).
- `source/projects/`: `sshaper_tilde` (engine wrapper), `sshaper.circle`, `sshaper.line` (jbox UI objects),
  `maxpainter.h`.
- `Sshaper/sshaper.view.js` (jsui: MEMORY's lower part), `tools/build_device.py` (never hand-edit the `.amxd`),
  `Sshaper/sshaper.tone.js` (jsui: the TONE panel), `tools/tests/engine_test.cpp`, `tools/tests/display_test.cpp`,
  `tools/ui/check_view.js`, CI `.github/workflows/sshaper.yml`, mockups in `design/` (v04 approved, v05 for round 2).

## Parameters (Live)
Mode (Drag/Road/Seq, hidden: the line's tabs), Order (Up/Down/Random, hidden: the view's tabs), Inharm Fade (0-100 %,
40), Inharmonic (-24..+12 dB, 0), Noise (-24..+12 dB, 0), Tilt (-6..+6 dB/oct, 0). New ones only at the end.

## Decisions (and why)
- Plans are compiled on the main thread and handed over by pointer; the audio thread only evaluates them (no
  allocation). Oscillators are keyed by block id so glides and commits keep phase.
- While a circle is held every voice hears the preview (what is being shaped); the base is the sound at the cursor.
- A commit snaps the engine's cursor (a glide from the old place swept the line in 5 ms: a click).
- Blend uses the road rules; prune / add / movement use linear fades by the strength.
- Hand-picked numbers are marked HAND-PICKED in the code (deal sizes, 8 voices, caps, envelope, level keeper).

## Known issues
- The memory line, markers and steps are not saved in the set.
- A chord in Seq mode is one step only if its notes arrive within 15 ms.

## Next step
The user's Live test of 2026-12-03c (`INSTALL.md`); after that, saving the line in the set (pattr blob, RULEBOOK
"Saving in the Live set").
