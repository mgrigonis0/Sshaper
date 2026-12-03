# Sshaper — Handoff

_Last updated: 2026-12-03 (build 2026-12-03a)_

## What it does
A Max for Live instrument that builds timbres sine by sine (harmonic, inharmonic and noise layers plus movement
groups) and shapes them with two circles; every kept change is a point on a memory line that notes play from
(drag, road, sequence). The design is in the project's `shaper/timbre-test/RULES.md` (agreed decisions).

## Current state
- Build **2026-12-03a** on branch `claude/project-thread-n4v31z`: engine, displays, view and generator done; offline
  tests pass. Not yet built on a Mac by CI or tried in Live.
- Offline: 8 voices x 95 blocks = 12.5 % of one core (2.1 GHz container); click probe 2.3 through a blend commit
  (clean low sine ~2; a 1 % step > 12).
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
  `tools/tests/engine_test.cpp`, `tools/tests/display_test.cpp`, `tools/ui/check_view.js`, CI
  `.github/workflows/sshaper.yml`, mockups in `design/` (v04 approved).

## Parameters (Live)
Mode (Drag/Road/Seq, hidden: the line's tabs), Order (Up/Down/Random, hidden: the view's tabs), Inharm Fade (0-100 %,
40). New ones only at the end.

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
CI build on a Mac, then the Live test in `INSTALL.md`; after that, saving the line in the set (pattr blob, RULEBOOK
"Saving in the Live set").
