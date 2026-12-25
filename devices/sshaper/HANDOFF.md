# Sshaper — Handoff

_Last updated: 2026-12-25 local (released: 2026-12-25b)_

## Current state (2026-12-25, read this first in a new chat)
- **Released:** 2026-12-25b (user 12-25 19:14 local: "1. let's try. 2. yes. this logic is very necessary all throughout. 3. yes. if nothing else
  open - build"). NOT tested in Live yet: INSTALL.md "This build".
  - **RE-BLEND**, the middle tool of all six lanes (on TIMBRE in BLEND's place; the old BLEND, arc ARC2, is still in the engine, no button). As much as
    before, rolled anew; the AMOUNT = how much of what is there changes (15 .. 100 %, TIMBRE 10 .. 100 %; BLEND's "richness" is gone); the strength
    slides from the old to the new; on REVOICE the strength = how many tones have jumped, one by one (a jump to where the tone already sounds is
    skipped). Engine: arcs `REBLEND` 3, `REBLEND_AMP` 4 (brain.h), SHAPE wheel 2 (shape.h `shapeTarget`), pulls `PULL_RE`, `PULL_RE_AMP`
    (pulls.h, saved in the set). Look: mockup `/mnt/project-files/sshaper/mockups/recast_v7/`, `reRing` / `reMark` in sshaper.list.js.
    Nothing to re-blend (a plain sine, a lane with nothing on it): it does nothing. RANDOM COMMIT does not roll it (it was not asked).
  - **In key:** with a SCALE set every overtone lands on a note of KEY / SCALE, moved by REVOICE or not, also with REVOICE muted or empty. A tone
    REVOICE does not move snaps by its harmonic's own pitch and keeps its detune. Counted from the key played plus PITCH's whole semitones, so GLIDE and
    fine PITCH move all tones alike. INHARMONIC, NOISE and FM's side tones stay free. SCALE off: bit-identical to before (null test, 9 scenes).
  - **REVOICE's stand-ins** (shape.h `standIns`): a moved harmonic that does not play on a TIMBRE point is played by the nearest free one within an octave,
    one to one, nearest pairs first; between two TIMBRE points it glides. `Plan::harm` says which harmonics play at each end.
  - Changed on the way: CALM at a partial amount finds the nearest MOVING tone on another TIMBRE point (`movers` in pulls.h; before, a still one could take
    its place and nothing calmed).
  - SPECTRUM: `soundNow` does the same stand-ins and snapping (engine_test `shown`); while RE-BLEND is held the tones it takes out are flag 32.
  - The memory lines: every commit saved all its tones again and the 8 stores ran full (the user's console, 25a). `source/engine/pack.h` packs the list
    without loss; 32 stores. Old sets open; a set saved with 25b does not open in 25a. Test: `engine_test save`.
  - `sshaper.pad.js` "text_measure(...) is null": names are measured only while painting. check_view.js checks every view for it, and for a function
    defined twice.
  - The optimisation of 25a (`DSP_OPTIMISATION.md` section 1): the sound engine takes about 36 % less time. SPECTRUM draws in three stored / live layers.
  - New tests: engine_test `testReblendKey`, `test25bStandIns`, `test25bReblend` (`engine_test 26` runs just these), wrapper_test `testReblendTool`.
- **Released:** 2026-12-25a (user 12-25 02:41 local: "I think we can build for now. remember to check for errors, bugs"): everything in
  "Next step"'s notes of 12-24 / 12-25 (mockup next_v5). NOT tested in Live yet: INSTALL.md "This build".
  - Engine: cuts at exact Hz and on FM's side tones (`CutFilter`, `fmCut_`); levels to `LEVEL_OFF`, `fundMute`; CURVE on Drag; Loop (`padLoop`, a
    closing segment in every line, `wrapPos`); portamento (`startNote`, `prevP_`); VELOCITY (`velLevel`, `velFenv`, `velFmAmt`,
    `velShare`); MEMORY (`ring()`, `memS`, `MEM_MIN` off, `MEM_HOLD` hold): what a lane takes away rings on, at most RING_MAX tones a voice.
  - SPECTRUM: `Controller::soundNow` (nothing sounding) and `Engine::readLive` (a note sounding), message `shown`; the tools aim at the committed tone.
  - Undo: `source/engine/hand.h`: [mousestate] tells a hand from automation; one move = one HIST_PARAM in the brain's order; the
    wrapper puts the controls and cursors back. RANDOM ACTION: all its lanes in one Undo (it had none). A Reset under later moves is
    undone after them. Not covered: typed values, MIDI controllers (they look like automation), the page, the tools' amounts, RANDOM's switches.
  - Cmd+Z on a save: state format 8 has a sum over the list (`stateIntact`); once a save of ours exists, another whole save in the stores is
    loaded; parts of two saves wait 10 s for the rest, then the stores are written anew.
  - Found on the way and fixed: a RANDOM batch's marks came back from a set as TIMBRE commits (Undo after a reload took one too many away).
  - New test: `tools/tests/wrapper_test.cpp` runs sshaper~ itself against a stand-in for Max (`fakemax/`) and Live's undo; in CI.
- **Before that:** 2026-12-24b, the second build of the same "build" (user 12-24 13:30): the PAD page, and two of the user's 22a
  Live notes (12-23 10:46): KEY / SCALE's empty menus, KEY FOLLOW's missing fill.
  - PAD (mockup `pages_v4/page_pad.png`; page 4): `sshaper.pad.js` + the parameters padx, pady (0 .. 100, 50 = the middle), per
    lane <pre>turn / fol / pcv (end of PARAMS). Engine: `synth.h padPush` (share of the lane: curveT(|p|) x FOLLOW x 0.5, on
    evenly past the line's end), `Engine::push` glided as the cursors, `pushed()` on top of positionOf, clamped to the lane's
    ends; no push while a tool is held (a commit lands at the cursor, so that is what is heard). `ownPos / outPos` -> sshaper~
    "padpos" -> the bars. In the middle bit-identical to no PAD. A lane with one point cannot move.
  - Mine, not asked (tell the user if he questions them): a press jumps the dot there, a double-click = the middle; Reset lines
    resets TURN only (as in the prototype); lines 53 px instead of 56 so the dot clears the names; names of lines at the same
    TURN move apart; hover links shelf, row and line.
  - KEY / SCALE: hidden parameters, `sshaper.keymenu.js` in front (as ANCHOR's). Cause of the empty lists: 22a made
    live.menu's textcolor see-through and Live draws the open list in it.
  - Next: the user's Live test of 24a + 24b (INSTALL.md).
- **Before that, the same day:** 2026-12-24a (user 12-24 13:30 local: "build. but before building, check for logic errors, bugs, etc. if the
  check comes back good, then build"): the new look, mockups `/mnt/project-files/sshaper/mockups/pages_v4/` (NOTES.md there;
  the tools' pictures: `tools_v13/`; how the pages work: `pages_v2/NOTES.md`). Agreed as two builds: this one, then the PAD (24b).
  - Layout (`build_device.py`): icon strip 26 (`sshaper.header.js`: EDIT, FILTER, AMP, Undo, Reset; room at y 112 for PAD's
    icon), list 198 wide on the lane page / 96 on the others (`sshaper.list.js`: six shelves + the lane's tools), SPECTRUM 428 x 64
    and POINTS 428 x 105 as two boxes, pages 530 x 169, sound column 256 x 169. Dark pages x 122.6 .. 649.6, y 6.4 .. 162.6.
  - The lane's mode and ORDER are a click on the shelf (word: Drag -> Path -> Seq; arrow: up -> down -> shuffle); their Live
    parameters are hidden but automatable. The mode / ORDER / slot rows under the tools are gone.
  - Tools: nine bars per picture, redrawn by the amount; a relative drag, 88 px the full travel, double-click = the usual
    amount; one tool always picked. The percent is the engine's own thickness (display_test compares them).
  - Label only: PITCH MOD reads VIBRATO; long names, varnames and messages keep "Pitch Mod" / m (old sets' automation).
  - CALM's amount sets how many of the place's moving tones go still (takeShare, random per press); it was sent nowhere, so
    every press stilled all. (The 12-15 note, one CALM puts a point on both VIBRATO and AMP, is still only a note.)
  - Found by the check before the build and fixed: a hidden ORDER control under POINTS' line start changed ORDER on a press.
  - User's look rules from this round: greys and the one blue (lit M stays amber); lane names never smaller than 6.2 bold;
    symmetric edges; a line between separate settings, none between boxes that work together; no hint texts for plain
    controls; no colour per lane.
- **Before that:** 2026-12-22a (user 12-21 22:40 local: "build"): everything agreed 12-21 after 21a (Known issues, the
  12-21 entries). Engine `synth.h`: `slopeOf / slopeStages` (12 / 24 / 48 = 1 / 2 / 4 stages; cutPow, filterQ
  2^(0.5 + 2 / stages) per stage, stagesGain); lane RANGE `rangeLo / rangeHi / rangeLoS / rangeHiS[NLANES]`,
  `rangeW(l, hz)` = cutGain at the tone's pitch before the lane moves it (PITCH MOD cents + its dB, AMP's drift dB,
  REVOICE cents, VOWEL dB, FM depth at the carrier; TIMBRE none: user 22:46 "timbre doesnt need an extra cutoff");
  GLIDE `glideS`, `startNote` -> legato chord logic (`assignChord`, `takeOver` rescales the oscillators' ratios to the
  new key, `closeChord` after STEP_CHORD_S lets the unmatched old voices go), `startVoice` (the old startNote),
  `Voice::gst/gFrom/gLeft/gLen` (noteHz times 2^(gst/12)); `voiceControl(vi, dt, stepN)` (control()'s per-voice body)
  also runs at once for a note that starts inside a block (stepN 0). Wrapper: `slopeDb`, FILTER envelope levels times
  FE_OCT (feamt ignored), `<pre>rlo/rhi/rlos/rhis`, `glide` (ms). Views: edit.js RANGE + slope boxes + GLIDE + KEY /
  SCALE values (MENU_W / MENU_LW), list.js M click (the mutes are hidden params now: the load bang flipped the
  live.text toggles), sound.js slopeBox, follow.js 3 segments, header tabs, adsr / eq.h dark pages. Tests:
  engine `test22a`, display FILTER envelope rewritten, check_view list / edit / sound / header.
- **Before that:** 2026-12-21a (below).
- **Released:** 2026-12-21a (user 12-21 10:50 local: "good, build"): the whole EDIT redesign (the section "Built as
  2026-12-21a" under "Agreed and not yet built" lists it). How it is built: engine `synth.h` per-lane clocks
  `Voice::lt[NLANES]`, atomics `laneCurve / laneRateL / laneOff / curveAmt / offAll / muteBits / restarts`, `curved()`
  on Path / Seq positions, Seq start `si = (st + floor(frac(laneOff + offAll) * n)) % n`, mute = an empty MovePair /
  ShapeTable (positions still advance); wrapper messages `tcurve.. / tlr.. / toff.. / mmute.. / gcurve / goff / restart`;
  build_device.py: params at the end of PARAMS, the EDIT controls from `sshaper.edit.js` constants, Live's play via a
  second `live.observer` (is_playing) -> "restart 1"; device 908 wide. Tests: engine `test21a`, check_view `edit`.
  Not checkable here: the Max wrappers (CI's mac build), how Live draws the see-through controls (fonts, baselines).
- **Released:** 2026-12-15e on `main` and `claude/amp-rhythms`, release `sshaper-latest`: the 8 local commits held
  after 15d (point delete on POINTS with Undo, Road/Seq edits undoable, RATE 1/16x..16x, the stretch reading in the
  bar's middle, RANDOM lane click to its tools, slot sliders without the bottom line) plus the CPU work from the
  optimisation thread (user 12-15: "One release from the CPU thread", then "build"). The local-commit bundle in the
  project files (`/mnt/project-files/sshaper/handoff/`) is superseded by this release.
- **CPU (15e, `DSP_OPTIMISATION.md` at the repo root, section 1):** SHIMMER's sine loop vectorised (bit-identical);
  the sine and band loops run group outer, sample inner with 16 tones side by side; FM carriers eight at a time with a
  polynomial sin / cos; flush-to-zero while rendering (`fpmode.h`). Null test (now 9 scenes, SHIMMER / WIDTH / FM
  included, and it says when a scene is bit-identical): 132-137 dB under the sound. CPU bench (container, -O3 -mavx,
  mean % of a 128-sample buffer, 15d -> 15e): moving chords 13.0 -> 11.4, road 12.8 -> 11.6, still 7.0 -> 5.5;
  WIDTH 1: 14.9 -> 12.6; SHIMMER 30: 32.9 / 30.5 / 27.0 -> 15.5 / 14.9 / 10.0; FM: 15.5 -> 12.9.
  Tried and dropped (no gain in the engine): the Reinsch one-multiply sine (no faster at 16 wide, and only 68-100 dB
  under); inline exp2 / pow (libm's are as fast).
- **CPU, next if wanted:** the per-block work is now ~70 % of a moving sound (callgrind: `control()` 8.5 G of 12.1 G
  instructions; `targets`, `wobbleBoth`, `driftBoth`, `findE`). It is spread thin, so the gain needs a restructure:
  the per-tone maths as arrays, eight tones at a time (DSP_OPTIMISATION.md 9.1). Not agreed yet.
- **Open questions:** none. The Max wrappers' new code (sshaper.line `delpoint`, sshaper~ `delpoint` and its Undo) is
  only checked by CI's mac build: read the build log.
- **User working rules (this chat):** no build/push before the literal "build"; no own calls without the user agreeing;
  every change gets a mockup first, made on the real render for a C++ display; short answers; no probes; "mental
  notes" go in this file.

## Start here (a fresh chat)
1. Read the repo's `RULEBOOK.md` first, then `CONVENTIONS.md` (this device's own working rules), then this file. The design's agreed decisions are in the project files
   `shaper/timbre-test/RULES.md`; the latest mockups in `design/` (v23 is current).
2. Code lives on `main`; `claude/amp-rhythms` is the working branch and is level with main after every release
   (2026-12-15: both at 15d). Work on it, push it, then push the same commit to `main`. Earlier thread branches are
   merged in; `claude/sound-wheel-archive` keeps the last commit with SOUND's WHEEL in the UI.
3. Build and release: every push to `main` or `claude/project-thread-n4v31z` that touches `devices/sshaper/**` runs
   `.github/workflows/sshaper.yml`: the offline gate (engine_test, display_test, build_device.py, check_view.js on every
   view), then the macOS build, then it replaces the release `sshaper-latest` (`sshaper-mac.zip`). Build only on the
   user's literal "build" (user 12-12; RULEBOOK), then push without asking (user 12-12: "push without asking please") once every local check passes, then watch the run to the end and tell
   the user it is released. Only from one branch at a time: a push from a branch without the newest build overwrites
   the release (12-08: 08b replaced 08c). Tag pushes and `gh api` ref writes are refused here (403).
4. Every build: bump `source/engine/version.h` (`YYYY-MM-DD` + letter), update this file and `INSTALL.md`, commit
   subject `Sshaper <version>: ...`. Before an engine change that should not change the sound, render references with
   `tools/tests/null_test.cpp` and compare after.
5. Local checks (from `devices/sshaper`): `g++ -std=c++17 -O2 -Wall -Wextra -o et tools/tests/engine_test.cpp && ./et`
   (about 30 s), `g++ -std=c++17 -O2 -o dt tools/tests/display_test.cpp && ./dt /tmp`, `python3 tools/build_device.py`,
   `node tools/ui/check_view.js Sshaper/sshaper.<view>.js` (header, sound, list, edit, follow, adsr, anchor, pad, keymenu). 15c: to look at
   a page as Live shows it: `node tools/ui/render_device.js Sshaper/Sshaper.maxpat <display_test out dir> out.svg <page 0..3>`.

## Agreed and not yet built
- **Built as 2026-12-21a: EDIT page redesign (user 12-16 09:00 .. 15:00 local; mockups `/mnt/project-files/sshaper/mockups/edit_v1..v9/`
  and `queued_build/`; user 12-21: "good, build"). One difference from the queued_build SOUND render: the lanes'
  slots are gone from the tool column (they live on EDIT, as agreed), so the tools run down to the mode row:**
  - Header: title SOUND (was LANES) over the list; an EDIT tab right of it ending on the list's right edge (92); a gap,
    then FILTER | AMP. EDIT replaces the RANDOM page.
  - EDIT: one row per lane, level with the narrow list: CURVE (per lane, like REVOICE's; dim in Drag), RATE (per lane,
    times the global; dim in Drag), OFFSET (Seq start step, rotates; dim when not Seq), the lane's own slot (INHARMONIC
    FADE / KEY + SCALE / STRENGTH; moved out of the tool column), RANDOM commit / action switches. Right column: RANDOM
    COMMIT and RANDOM ACTION Rolls with a count set by dragging (x1..x64, a fill), then GLOBAL: Drag / Path / Seq and
    up / down / random setting every lane (none lit when lanes differ). No hint texts (RULEBOOK).
  - Master section: FOLLOW column becomes LANES: RATE (moved from OUT), CURVE AMT (a scaler -100..100 % on every lane's
    CURVE), OFFSET (added to every Seq lane's offset). OUT keeps TRANSPOSE and GAIN.
  - LANES list: an M (mute) on every lane but TIMBRE (user: "dont give timbre a mute button"); muted = bypassed.
  - Road is renamed Path everywhere.
  - The random ORDER icon: two crossing arrows, heads on the right (a shuffle), not a plain X.
  - Seq: pressing play in Live sends every Seq lane to its start step (+ offset) (a bug: today only a lane change does).
  - Seq draw indicator: at the top of the lane, above the legs, never hidden.
  - AMP page: dragging an envelope point follows the mouse exactly (no curve); the numboxes keep their curved feel.
  - (Resolved 12-16: the layer FOLLOWs and ANCHOR sit on FILTER's KEY FOLLOW; the LO / HI cuts in TONE, below.)
  - The full current set rendered together: `/mnt/project-files/sshaper/mockups/queued_build/` (12-21).
  - FILTER page (mockups edit_v4..v8): KEY FOLLOW holds EQ, INHARMONIC and NOISE follow and ANCHOR (NOTE renamed;
    the header reads "anchor A2"), then the LP / HP slopes; the EQ well spans its box (eq.h GW 311). FILTER envelope
    AMOUNT in % (-100..100 % = the old -6..+6 oct), chosen option B (user 12-16 15:25 local): no control of its own;
    the envelope is drawn bipolar from a middle line, its height and sign are AMOUNT, dragging the curve up / down
    sets it; "AMOUNT +50 %" readout in the title row. (Rejected: a small knob, a vertical slider, a top slider, a
    strip number box.)
  - TONE (master): each layer's HI (top) and LO (bottom) cut beside its level dial: short boxes (24 px, number close to
    its word) and a 12 | 24 slope; the TONE column 38 px wider, the device 908 wide (870 before; user 12-16 15:28: keep the pages as wide, the lanes must not be squeezed); TONE's title centred
    on the dials. The AMP page loses its cut row: every A / D / S / R pair, master too, sits on FILTER's bottom line,
    the four envelopes grow evenly (AMP display 108 high, strip 34).
  - Mute M: drawn as a shape so it sits centred. Labels and numbers in a box share one baseline (check in Live).
  - (user 12-16 15:31..15:33 local) RATE (global and per lane) stays continuous, as today (user 15:35: "keep it as is"). Lane RATE x global RATE is not capped (user 15:44: 1/256x .. 256x, "might produce some interesting results"). OFFSET is a share of the lane (user 15:38:
    "that way is clean"): the dial's whole travel is one lap of that lane, snapped to whole steps (8 steps: each 1/8 of
    the travel is a step); the per-lane box shows the step it lands on ("+3"); the global OFFSET works the same on every
    lane at once and reads in % (the lanes differ in length). Mute:
    a Live parameter (user 15:43: yes); only the sound is bypassed; the lane is still edited, rolled, undone, saved, and its Seq keeps stepping (test the
    chain). Seq draw indicator: an arrow along the lane's top over every leg, dotted drops to its two points (mockup
    edit_v9). POINTS solo: the line at LYF h-28 (52) so the bar sits ~3 px over the well's foot (was h-32).
  - Not doing: an LFO / mod matrix (user: "we dont do lfos now"; external Live modulation covers it).
- **Done locally, not built (user 12-15 20:12 local):** a lane's click on RANDOM also goes back to its tools (was: only
  from FILTER / AMP); the slot sliders lose their blue bottom line (user 20:15: "redundant"); every Road / Seq edit by the mouse is an
  Undo step, once a press (user 20:28: "at least the last 5 actions"; line.h beginGesture / publish -> "cleared", the
  wrapper keeps the lane before; a double-click's clear keeps one step); RATE 1/16x .. 16x (user 20:29: "x16 both
  ways"; LRATE_EXP 4.0875, 1x at the middle). Wait for "build".
- **Done locally, not built (user 12-15 23:15 local: "middle is best"):** the stretch reading (1.00x) in the bar's
  middle, an arrow each side (it ran under the right handle).
- **Done locally, not built (mockup v6, user 12-15 23:31 local: "yeah, points are good", "1. yes. 2. yes"):** a small
  x per point in a row between the points and the stretch bar deletes that point (solo POINTS only, a lane with more
  than one point; hover lights it red). The line sits at 48 (LYF h-32), the bar 17 under it. The markers / steps on the
  point go with it, the others stay on their points (state.h laneWithout); a lane's last point can't go. Undo brings
  the point back with its markers / steps (brain HIST_DEL + dels_, the wrapper's clears stack). Path: line.h
  delAt / LineSink::delPoint -> sshaper.line "delpoint l k" -> sshaper~ -> Controller::deletePoint. Tests: engine
  test15e, display_test's 15e block. Mockup: `/mnt/project-files/sshaper/mockups/redesign_v6/points.html`. Mockups of
  a C++ display: build them on its real render (user 23:09).
- **Note for later (user 12-15 20:10 local: "make a mental note for when I ask for mental notes"; not to build now):**
  CALM puts one point on both PITCH MOD and AMP, so RANDOM COMMIT xN gives those two lanes more than N points. Option:
  CALM only on its own lane.
- **Built as 2026-12-15d (user 12-15 18:42 local: "please check if any memory leakages appear, build"), mockup v5
  (user 12-15 17:07 .. 18:42 local, `/mnt/project-files/sshaper/mockups/redesign_v5/`):** no SOUND tab (a LANES title over the list; the list on every page, a lane's click goes to its tools;
  FILTER / AMP start at the tool column); OUT's middle cell RATE (every Road / Seq interval, 0.25x .. 4x); two slot
  rows on every lane, REVOICE's second CURVE (bipolar -100 .. 100 %: -100 a step at the start, +100 a step at the end,
  0 even, curves between); RANDOM "x16" count beside each Roll (1 .. 64), a stroke that changes nothing rolls again
  (user: "yes, make it retry"), one Undo takes back the whole batch; fix the offset numbers (A / D / S / R, LO / HI,
  KEY / SCALE values).
  How it is built: RATE is `lrate` ("Lane Rate", 0.25 .. 4, 1x at mid-travel; `rate` stays MOTION SPEED), each voice
  keeps its own lane clock `Voice::lt` advanced by RATE per block (a change mid-note keeps the place); CURVE is
  `rvcurve` ("Revoice Curve", -100 .. 100 %), `curveT()` in synth.h. `Controller::randomCommits(bits, n)` wraps the
  batch in HIST_GROUP .. HIST_GROUP_END (state.h saves the markers); a stroke that changes nothing is rolled again up
  to RANDOM_TRIES. RANDOM ACTION's n repeats in sshaper.line. The list jsui is one box: the page script sets it 210
  (SOUND, RANDOM) or 96 wide (FILTER, AMP; `PAGE_RECT` in build_device.py). FILTER follows the mockup: KEY FOLLOW
  (94 px), EQ 320 (eq.h EQ_W), AMP 552 (AMP_W). Number boxes: `textjustification` 2 and 1.5 px shorter (the number
  sat low, a guess: check in Live); KEY / SCALE menus Ableton Sans Medium 7. Leak check: ASan + LeakSanitizer + UBSan on the
  engine and display tests: one real leak fixed (~Engine never freed the SHAPE lines `shape_` / `spreview_`, since 12h:
  each closed device left them), and a test-only dangling pointer (testMoveSweep). Both clean now. Run it with
  `ulimit -s unlimited` (ASan's frames overflow the default stack in test08a).
- **Built as 2026-12-15a (user 12-15 10:41 local: "build"):** TONE sliders show Live's (see-through)
  number, so typing + Enter and right-click Show Automation work; control block 64 samples (CPU); Reset turns RANDOM's
  lane toggles back on; VOWEL keeps the note's loudness (make-up gain, dominance cap measured before VOWEL). SHIMMER
  stays as copies (the delay version was auditioned and turned down: "it's got more quality to it").
- **Selective FM (idea, user 12-15, not a build yet; a mockup first):** a SHAPE line in SIEVE's place (user 05:31:
  "FM replaces sieve"; the controls not yet agreed). Agreed so far: cross-FM, the modulator one of the note's own harmonics
  (harmonics only, so it stays in tune and in the HARMONIC layer); uncapped sidebands (05:19); "true" sidebands, each
  its own sine at its real moving pitch, following PITCH MOD (the modulator's wobble times the sideband's order) and
  AMP (the depth follows the modulator's level) (05:31: "true only, cheap sounds cheap"). Must follow CONVENTIONS'
  stand-in rule (carrier and modulator). Auditions: `tools/tests/fm_audition.py`. Mockup (interactive, `/mnt/project-files/sshaper/mockups/fm_wheel_13d/`):
  the FM arc's along picks the modulator, h1 (near) .. h32 (user 05:50: "64 too much, 32 is good"); a full pull
  depth 12 on up to 8 carriers (05:41: the first try was too conservative); the take-away arc must prune FM down (05:50: WARM and FILL "arent ways to prune down the fm"); LESS (how many
  FM'd carriers / how much depth goes) in the mockup. Stacking (12-15 08:19 local, "go with 2"): at most 2 modulators
  per carrier; a pull with the same modulator adds depth (up to 12), a different one stacks, over 2 the weaker drops
  (a 3rd costs ~61x per carrier and mostly adds density: two harmonic modulators already fill the harmonic grid ~60% of
  the time, three ~83%). Open: the take-away arc (LESS proposed), then the device mockup and audition.
- **Picker: three stacked lines instead of arcs** (user 12-15 08:35 local: "yes, note it down, but we'll need to mock it
  up first"). On the wheels the press place along a slice means "more" in a different direction per slice. Instead:
  one horizontal line per action (e.g. ADD, BLEND, PRUNE), left = less, right = more, same on every line. On TIMBRE
  ADD and PRUNE gain an amount by the press place (thickness: how many of the area's tones come in / go; BLEND keeps
  its complexity). After the press the sweep stays as it is (aim, strength, swing to widen). Comparison mockup:
  `/mnt/project-files/sshaper/mockups/picker_compare/` (B). Next: a full device mockup. Not built.
- **Built as 2026-12-15c (user 12-15 14:40 local: "build", mockup `/mnt/project-files/sshaper/mockups/redesign_v4/`):** the redesign below.
  Kept beyond the mockup: RANDOM ACTION's Road / Seq buttons (13b) under its Roll. The circles (sshaper.circle) and SPREAD
  are out of the UI (SPREAD's parameter stays, unused by the new picker's band). Earlier notes:
- **Redesign (12-15, mockup `/mnt/project-files/sshaper/mockups/redesign_v3/` then `redesign_v4/` at Live's knob sizes):** tool +
  spectrum after-press (pick a tool line at an amount, then aim/spread on the spectrum; a fixed "re-roll / cancel"
  strip on the spectrum's bottom quarter); lane list with a small "POS" (50 %) before each POS dial; the same tool
  area on every lane (an empty slot where a lane has no settings: PITCH MOD, AMP this build); INHARMONIC FADE
  (was FADE); STRENGTH on FM (0..200 %, a test) and VOWEL (bipolar -200..200 %, make-up gain covers it); sound
  column as knobs in one grid, titles TONE / FOLLOW / MOTION (was MOVEMENT) / VOICE / OUT, accent bars on the
  dividers; L|R level meter after OUT, full height, clip mark between titles and columns. The lanes tab is named
  SOUND. Later, not this build: REVOICE STRENGTH (scales each
  partial's move in cents, snapped to SCALE); FILTER / AMP page redesign.
- **REVOICE must follow the stand-in rule** (user 12-15 04:57, CONVENTIONS): not built.
- Everything below agreed up to 12-13 15:38 is built in 13a (the SHAPE page, RANDOM, PITCH, tabs, longer lanes, the
  undo cut, SHIMMER / DRIFT). User 15:35: the SCALE names short (off, maj, min, dor, mixo, pent+, pent-, chrom) to fit
  the box; the lane squeezes its points while a wheel is held so the ghost point fits at its end ("isnt that how we've
  done it": the line used to stop short for it).
- Not yet followed here (RULEBOOK changes from Wanderer, 12-13, after this work started; not asked for in this
  build): the knob standard (a transparent live.dial over a front-layer jsui; Sshaper uses see-through live.sliders
  over back-layer jsuis for POS / FADE / TONE) and "never bang Live controls at load" (Sshaper bangs every parameter
  at load, `tinit` outlet 1). Ask the user before changing either.
- Everything agreed up to 12-12 02:41 is built and released (12a). DRIFT is whole-note only (user 12-12: "for now just
  whole tone"), and its top stays 10 ct (user 12-12: "10 ct fine for now").
- POS dials stay 14 x 21 (user agreed 12-12); RULEBOOK's dial rule now allows a view-drawn dial under a see-through
  control at its layout's size (at least 14 px each way).
- Agreed, not built (user 12-13 11:09: "we need that pitch parameter ... smooth, so that if automated over a curve, the
  pitch follows the curve in a non-stepped fashion"): a PITCH parameter (automatable Live control) that moves the whole
  sound's pitch, +-48 semitones (user 11:10), glided per sample (no steps from the 32-sample control block or
  from automation's own steps). Its place on the panel: on hold (user). Rejected the same morning: PITCH SLIDE, CHORD ("midi dimension"),
  ARTICULATION, FILTER / SPACE / TUNING lanes, LAYER MIX (user 11:21, after the browser test).
- SHAPE page, agreed for now (user 12-13 11:21 .. 13:22; browser labs https://claude.ai/artifact/KezwESYx745zivKPj8qq4w
  and https://claude.ai/artifact/Pocc1PU5Kx5aAqrpmBZNH2; mockup `shape_page_v1.png`, before REVOICE): a 4th page tab next
  to LANES / FILTER / AMP with three lanes, each with Drag / Road / Seq:
  - REVOICE: a few tones (never the fundamental) moved by some semitones, each snapped to a KEY / SCALE (always
    quantised; the user: "it would definitely need key quantisation").
  - VOWEL: 2 to 10 peaks in fixed Hz over every tone (broad, vowel-like .. metallic comb).
  - SIEVE: which harmonics may sound (any set, a depth, an offset); the fundamental always stays.
  On this page both wheels swap out. The left wheel adds: arcs REVOICE, VOWEL, SIEVE. The right wheel takes away, its
  arcs in the same places: RETURN (a random pick of the moved tones goes home), FLATTEN (randomly softens vowel peaks),
  FILL (randomly fills sieve holes) - random on purpose (user 13:20: "variation by taking something away not the same
  way that it was added"). The LANES page stays as it is (its wheels split differently; the user: "maybe that's not
  bad"). Gestures, agreed 13:53 (along / aim / pull): REVOICE how far (near .. octave) / which tones (low .. high) /
  how many tones; VOWEL peaks 2 .. 10 / where the main peak sits / how strong; SIEVE how many harmonics stay (sparse ..
  dense) / where in the spectrum / how deep the holes; RETURN, FLATTEN, FILL how much (few .. many) / where in the
  spectrum / how strong. KEY C .. B, SCALE off (the default: no quantising), major, minor, dorian, mixolydian,
  pentatonic major, pentatonic minor, chromatic. Everything gets a mockup before it is built (user 13:53: "everything
  will need a mockup"). PITCH: a slider row left of GAIN, GAIN moved to the right half of its row (user 14:01; mockup
  `new_layout_v2.png`). The SHAPE page's REVOICE lane: two menu boxes under POS, KEY and SCALE, no labels (user 14:01, 14:03; `new_layout_v3.png`: "it needs
  two"). The RANDOM page as in the mockup ("random panel is good"): two rows, COMMIT and ACTION, each a button and 6
  lane toggles grouped BODY / SHAPE; the TONE column stays. User 14:08: the buttons read "Roll" and are not
  Live parameters (no automation); the 12 toggles are not saved with the set (no undo steps) and start all on. Hover words (user 14:08 "ok"): REVOICE the semitones ("3 st", ends near / octave), VOWEL
  "N peaks" (ends broad / comb), SIEVE sparse / medium / dense, RETURN / FLATTEN / FILL few / some / many. Agreed 13:40 (after mockup `shape_page_v2.png`): the KEY /
  SCALE box sits inside the lane, at its right end, next to FADE where FADE applies; the SHAPE lanes are as tall as
  TIMBRE / AMP / PITCH MOD. The tabs: the two lane pages first, then FILTER, then AMP, then a gap, then a new RANDOM tab
  (below). "LANES" is renamed BODY (user 13:47: "Body and Shape"), so the tabs read BODY / SHAPE / FILTER / AMP,
  a gap, RANDOM.
- RANDOM tab, agreed (user 12-13 13:45 .. 13:47): two buttons, each with its own 6 lane toggles (the 3 LANES-page lanes and
  the 3 SHAPE lanes). RANDOM COMMIT: each lane whose toggle is on gets a fully random wheel commit (arc, where, how
  strong). RANDOM ACTION: each lane whose toggle is on gets one random action at a random interval (place and length
  both random): on Seq a placed dot or a dragged length, on Road a road. Lanes in Drag mode are skipped (Drag is for the
  hand or automation). Nothing mocked or built.
  Rejected on the way: LAYER MIX, STAGGER, RING, SHIFT, STACK, CONTRAST, a 3-arc REVOICE-only wheel (mimicry).
  Nothing built: wait for the user.
- Agreed, not built (user 12-13 13:50: "B for widths. and yes lanes extend to pos and fade"): the page tabs and Undo /
  Reset all 52 wide like Drag (`tabs_width_v1.png`, option B); the lanes run on to just before POS / FADE
  (`lane_longer_v1.png`, line.h RX 351, X1 = SX1 = 345, rcol 41 wide at 526; the ghost point then at the lane's end).
- HARMONIC moves harmonics 2 and up only (built 12e). It sits after the dominance cap, so HARMONIC up can lift overtones
  over the fundamental (user 12-12: "its own separate level ... not something that influences the inner workings").
- CPU, still open (user 12-12: only if the peaks stay high after 12a): the chord-change peak (a releasing note drops its
  quietest tones once well under the new chord; a new note's setup spread over its first blocks). Fewer tones per voice
  (MAX_SINES 256) was offered and not chosen.
- DRIVE: not now (user 12-11: only as a new lane, otherwise they add a drive after the device). Velocity today only
  scales each note's level (linear amplitude, VOICE_LEVEL * vel/127); nothing else reacts to it.
- The ADD / BLEND layer mix (12-10 suggestion: each press rolls its own mix around 40 / 40 / 20) is parked (user
  12-11: "let's not touch this for now").
- Everything agreed up to 12-09 11:00 is in 09a (user 12-09: "for now, no extra lines, just go build what we have
  settled"): see Current state, 09a.
- Mockup v24's after-glow of the kept band and the breathing middle ring were not built (they need a repaint clock on
  the wheel; the middle ring is lit until out instead). Say if they are wanted.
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
- Movement on TIMBRE points without the pull's tones: built in 10a (pulls, nearest stand-ins). To judge by ear: a
  stand-in that already moves plays both movements; level counts as much as pitch at 12 dB per octave
  (`STANDIN_DB_PER_OCT`, hand-picked); old sets get one pull per tone, an octave wide.
- AMP rhythms: smooth (closed 12-21 22:38: no gate, the CURVE shapes the changes; no change).
- PITCH MOD's speed (WOBBLE until 10a) is in seconds (the engine's wobble turns every 0.05 .. 0.4 s, scaled by SPEED), not beats like AMP's:
  tempo-based wobble would be a change to the engine's wobble. Closed 12-21 22:38: seconds on purpose, no change.
- MOVEMENT is sweep-only in 09a (the old movement wheel was "not handy"); SOUND too from 11a (the WHEEL code is kept).
- DRIFT's top (10 ct; whole-note since 11c) and WIDTH's pitch curve (centred under 1 octave, full from 4) are hand-picked: to judge by ear.
- The user's Live test of 09a (and what was left of 08d's).
- Instant attack: built (09c, 09d). Was (user 12-09 22:04, for the next build: "not hit instantly, even though attack is 0"). Measured: with
  attack 0 a note takes ~10-15 ms to full level: each tone's level glides from 0 over SMOOTH_S (5 ms one-pole) at a
  new note; the AMP envelope's ENV_MIN_S 3 ms; (the limiter's 2 ms look-ahead is compensated by Live). Proposed, not
  yet agreed: a fresh note's tones start at their level (the glide stays for changes while sounding), ENV_MIN_S ~1 ms,
  oscillators start at a zero crossing so the short attack can't click.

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

- Build **2026-12-09a** (user 12-09: "just go build what we have settled"; mockups I and v24 a-c): MOVEMENT is a sweep.
  Press on WOBBLE or AMP: where along the arc is the speed, free (WOBBLE the turn 0.4 .. 0.05 s, AMP 2 bars .. 1/32 per
  rise and fall, log; `display/tones.h speedAt`); small ticks along the arcs are guides only (WOBBLE .4 / .2 / .1 /
  .05 s, AMP 2 bars .. 1/32), named on the arc under the mouse, with a ghost tick, and the panel header hints what a
  press does ("-> amp ~1/8"). Both wheels' sweeps now turn the wheel itself into the sweep view (no circle round the
  press) and the dot starts in its middle; swinging either way widens the band equally on both sides of the aim
  (clamped at the ends). The sweep view draws the tones (sent by sshaper~ at the press, "tones"): dots on the ring
  fading with their level as the pull goes (PRUNE now fades the band's tones out together, the strength = how far, so
  99 % is nearly gone), ADD / BLEND candidates as empty rings filling in, noise a soft smear on an inner track; depth
  rings with their values; the arc's word and speed in the middle; no text box on the wheel (the header reads how far).
  Engine: `Brain::msweep` (WOBBLE: the band's tones take the deal's rolled wobble on top, squared, their turn toward
  the speed; AMP: a drift at the press's rate, linear to DRIFT_TOP; a tone already drifting at another rate takes it
  as its second drift (`Wob::db2 / swell2 / seed2`, `MEntry::d2A/d2B`, `synth.h drift`), the same rate deepens, a third
  rate replaces the second; CALM: the band's moving tones toward still on both lines); the plan goes all the way to a
  target with the strength in it, so preview and commit match. Saved: state format 4 appends each AMP drift's second
  drift (older sets open). The show-case (`display/show.h`, a new external `sshaper.show`): hidden over the whole
  middle section (155, 4, 510 x 161); a held sweep shows it ([thispatcher] script show / hide sh_show) with the
  spectrum (harmonic 1 .. 128), every tone a bar (noise a hill), the band shaded, the level each has while held (the old
  level dark behind, candidates dashed), WOBBLE a wavy cap and AMP the dip's range on the picked tones, a title line
  (what, speed, harmonic range, how much) and the next step on the right. MOVE moved to the MOVEMENT group (MOVE,
  SPEED, SYNC; the same Live parameter). Null test: the sound of every existing state unchanged (-330 dB).

- Build **2026-12-09b** (user 12-09 22:01: "the display in the middle section doesn't show up"): the show-case never
  showed because [route p gesture] passes the circles' "gesture ..." on without its word, as a plain list, and
  sshaper.show only knew "gesture". It now takes the list as the gesture. Nothing else changed.

- Build **2026-12-09c** (user 12-09 22:21: the show-case showed only over the TONE column; "add the attack fix too"):
  in Live the line display and the header stayed in front of the show-case, so while it shows the patch now hides
  every page's boxes and the header (sh_hdr) and shows sh_show; on let-go it hides it, shows the header and bangs the
  page dial, whose own script brings that page back (sshaper.show sends "on" / "off" to [route on off]). Attack: a new
  note's tones and level keeper start at their levels (`Voice::snap`) instead of gliding up from 0 over SMOOTH_S, so
  the AMP envelope is the onset: full level within ~3 ms at attack 0 (was ~10-15 ms; `testOnset`). The envelope's
  least time stays ENV_MIN_S 3 ms (RULEBOOK: every fade at least 3 ms; the user had asked about ~1 ms: put to them).
  Sines already start at a zero crossing (the oscillators output their sine part from phase 0).

- Build **2026-12-09d** (user 12-09 22:37: "on Ableton Operator, can you do 0 ms attack?"; 22:38 "do it, but set the
  default envelope at at least 1 ms"): the AMP and FILTER envelopes' attack has no least time (`Engine::secsA`; ENV_MIN_S
  3 ms stays for decay and release); 0 is instant (`Env::step`). The AMP attack's default stays 5 ms (at least 1 ms, as
  asked). RULEBOOK's 3 ms fade rule got this exception. Test: attack 0's first period at full level.

- Build **2026-12-09e** (user 12-09 23:21): the AMP attack's default is 1 ms (was 5; the user had asked for 1 ms in
  09d); GAIN reaches +18 dB (was +6; default 0 dB; the -1 dBTP limiter still guards the output, so past full scale it
  only limits harder).

- Build **2026-12-10a** (agreed 12-09 23:39, plan `https://claude.ai/artifact/6pknqjVUf7gvdvkDaZE757`; user: "keep
  their count of tones, and if the information is missing, apply its strength to the closest contender"): movement is
  saved as pulls (`source/engine/pulls.h`): each MOVEMENT commit keeps its kind, its place (band, octaves over the
  note), strength, speed and the tones it picked (pitch, level, own curve); a PITCH MOD / AMP point is a list of pulls
  (indexes into the brain's pool, each at a share; a point made between two points holds both sides' at their
  shares). One rule at every TIMBRE point: a pull moves the same number of tones inside its place, its own where
  they're there, else the nearest (pitch and level), one to one, sines for sines first, the fundamental when the place
  covers it; CALM calms every moving tone of its place. The audio thread gets each line once with every pull on its own
  tones (`MoveLineData::base`) plus, per TIMBRE point, only the tones that differ there (`segs`); a note between two
  TIMBRE points glides from the one's to the other's (`Engine::wobbleBoth` / `driftBoth`). Main-thread cost, measured
  on 38 TIMBRE points of ~730 tones, 52 AMP points, 61 pulls: a commit 30-75 ms, a drag's preview ~4 ms (rows and
  matchings are kept between builds; a hold keeps its base). Saved format 5 (the pulls at the end; the old per-tone
  lists written empty, so an older build opens the set still); sets before it get one pull per tone, an octave wide
  (`Brain::fromTones`). The null test against 09e passes (the sound is unchanged where every tone is there). Names
  (user 12-09 23:41: "ok, go pitch mod"): WOBBLE is PITCH MOD (the arc, the gesture words, the lane); the wheel stays
  MOVEMENT; Live parameter names unchanged. The MOVEMENT header counts tones moving on either line. The old wheel
  path for MOVEMENT (`Brain::pull(MOVE, ...)`, tests only) makes pulls over the whole spectrum; its CALM calms every
  moving tone (two glue tests now use a CALM on an empty place).

- Build **2026-12-10b** (user 12-10 01:19: "wouldn't it make sense for amp to adhere to MOVE as well? Speed should
  also scale the amp"): MOVE scales the AMP drift 0 .. 2x like PITCH MOD (was: only turned down); SPEED scales AMP's
  rate too (the AMP line has its own beat clock, `Engine::aBeats_`, at SPEED x the tempo; at 1x it is the tempo's, so
  the null test passes). SYNC on AMP (user 12-10 01:23: "yes, add"): the shared part of each drift
  keeps that drift's own rate, and all of a note's tones share one timing (`NotePhase`; was a fixed 1-bar swell), so
  at SYNC 70 % the tones pulse in step at the speed you swept. PITCH MOD's shared motion is unchanged (its turn 0.14 s
  x SPEED, a 1-bar swell). Tests `testAmpScales` (MOVE, SPEED, SYNC). Not released on its own: released with 11a.

- Build **2026-12-11a** (user 12-11 09:46: "ok, good, build"; mockup `/mnt/project-files/sshaper/tone_panel_proposal_v3.png`;
  branch `claude/sound-wheel-archive` keeps the last commit with SOUND's WHEEL in the UI; a tag push was refused):
  - TONE panel (sshaper.tone.js rewritten): TONE rows HARM. / INHARM. / NOISE, each LEVEL (and FOLLOW, the anchor
    note in FOLLOW's caption; HARM.'s reads "follows the note"); MOVEMENT DEPTH (the Move Amount parameter) / SPEED /
    SYNC; VOICE SPREAD row with DRIFT and WIDTH; GAIN at the side, its track from the first row's top to the last row's
    bottom. Fill + bottom tick; bipolar sliders fill from their normal value with a faint line there; units dimmed.
    The sliders are 10.9 px tall (the plan said ~15: seven rows in the 142 px box leave 10.9; same as the v3 mockup).
  - HARMONIC level (new parameter Harmonic, -24..+12 dB): the whole harmonic layer, the fundamental too. Note: the
    dominance cap still holds (no sine over the fundamental), so with HARMONIC far down, loud inharmonic tones are
    capped at the fundamental's level.
  - TILT removed (engine, parameter, view). The other parameters keep their varnames.
  - SYNC global and live: Engine::syncAmt is the glue at every point; pulls no longer change a point's "together"
    (kept in the saved format, not heard); a CALM pull on an empty place no longer commits.
  - DRIFT (0..10 ct): each sine of a note its own fixed random detune (hash of its key and the note); a new note, new.
    (11c: the whole note one amount instead.)
  - WIDTH (0..100 %): stereo. Each tone a fixed place from its key, scaled by its pitch (none up to 1 octave over the
    note, all from 4 octaves); equal-power gains, 1 / 1 in the middle, so WIDTH 0 is exactly the mono sound (the mono
    render path is unchanged: null test vs 10b passed). The limiter is linked over both sides (process2).
  - High-pass: the HP dot in the EQ (off at the axis' left end, -2 oct; sideways only, no resonance; double-click: off),
    parameters High-pass and High-pass Slope; the FILTER page's SLOPE has LP and HP rows. It follows the note like the
    filter (EQ FOLLOW), not the filter envelope.
  - POSITION knobs: Timbre / Pitch Mod / Amp Position (0..100 % of the lane, hidden parameters, automatable), drawn
    in the lane in focus left of FADE ("POS"); 1 % a pixel. sshaper~ moves a knob when the cursor moves elsewhere
    (strip drag, commit, Undo, saved set) and sets the cursor when the knob moves.
  - SOUND is SWEEP only: CircleView::SOUND_WHEEL = false hides the switch and the WHEEL mode (with its SPREAD knob);
    the code stays, display_test still tests it. The Sound Gesture and Spread parameters stay (old sets), unused.

- Build **2026-12-11b** (user 12-11 10:50: "ok, looks good, build"; mockup `/mnt/project-files/sshaper/sequence_page_11b_v2.png`):
  - Device 870 wide (+50): the middle section 560 (header, FILTER's EQ 355, AMP's envelopes, the show-case).
  - The lanes' left column is its own jsui (`sshaper.lanes.js`, 62 x 142 at 155, 27) under real Live controls: each
    lane's mode (live.tab, 3 rows) and ORDER (live.tab) for the lane in focus, a POS dial (live.dial) right of each
    Drag lane's Drag button, invisible buttons over the strips. The jsui places and shows them through [thispatcher]
    ("script sendbox ... presentation_rect", show / hide) on every focus, mode or page change; the show-case hides
    them and the page message brings them back. sshaper.line shows its view from x 42 on (box 350 wide at 217; its
    logic keeps 392 px; X0 in sshaper.line.cpp), sends "focus <lane>" when a strip is clicked there and takes "focus".
    The drawn POS knob is gone (LineView::POS_KNOB = false). Mode / Order / positions are now visible Live controls.
  - TONE (148 wide): two columns of one slider a row (name inside, value right), TONE / FOLLOW and MOVEMENT / VOICE,
    GAIN a horizontal slider across the bottom (was vertical). The EQ's FOLLOW stays on the FILTER page (user 12-11:
    "I dont want eq elements moved into the main page"; the v2 mockup had drawn it in TONE).
  - Re-deal: the round arrow is gone (CircleView::REDEAL_ARROW = false); in a held sweep, coming back from out into
    the middle (aim) ring deals that circle again (the middle flashes 150 ms) and the press goes on.
  - BLEND: a sweep press on BLEND rolls its new sound with blendRolls(along) rolls, 12 at the arc's left end .. 320 at
    its right (log); the circle sends its press's along with every sweep.
  - Seq / Road legs: a row is LEG_ROW (13 px) from the line up (squeezed only when the rows don't fit); a leg takes
    clicks only on its bar (4 px), tag and uprights, so the lane stays free to draw in.
  - CPU: a still tone's missed movement lookup is remembered (WobCache idx -2, with the plan count).
  - RULEBOOK: automated controls are real Live controls (moving ones placed by their jsui); sliders sharing a row
    at least 9 px apart.

- Build **2026-12-11c** (user 12-11 11:25: "I expect a 10ct randomised to be heard pretty clearly when triggering a
  note"): DRIFT detunes the whole note by one random amount (-DRIFT .. +DRIFT, hash of the note's dseed), every tone
  the same; 11a/11b gave each tone its own, which left the note's pitch nearly where it was. Measured (engine_test):
  10 ct averages 4.8 ct off, notes 5.4 ct apart from one to the next. DRIFT 0 is unchanged (null test).

- Build **2026-12-12a** (user 12-12 02:41: "yeah, and can you build all this in one go?"; CPU, three steps; the user's
  peaks of 70 %). New bench `tools/tests/cpu_bench.cpp`: the audio thread's time per 128-sample buffer on 4-note chords
  of the heaviest moving sound (PITCH MOD + AMP drift, EQ, filter envelope), each chord starting while the last rings out
  (1 s release); scene 2 the same on a TIMBRE road. Results at -O3 (the Mac build's), % of each buffer, mean / worst 1 %:
  chords 32.9 / 47.8 (11c) -> 27.4 / 32.4 -> 25.2 / 29.8 with AVX; road 40.6 / 56.9 -> 26.5 / 40.1 -> 24.9 / 40.5.
  Instructions in the audio thread (callgrind, steadier than the container's clock): 74.9 G (11c), 66.1 G (curves only),
  50.8 G (both).
  - Targets every other block for gliding voices too (`Engine::glideAll`): a road or POS moving t / mt / at, the filter
    envelope moving fc; not after a jump (`CTL_JUMP_POS` 0.02 a block, `CTL_JUMP_OCT` 0.25, HAND-PICKED; `Voice::ctlJump`).
    A tone born between two worked-out blocks starts one block (0.7 ms) late and its wobble moves one block's time, not
    the accumulated (`dtw`). Measured (`testHalveControl`, now 4 scenes): still sounds and wobble-only as before (within
    0.32 ct / 0.23 dB); a road without movement within 0.15 ct / 0.07 dB; a road with movement: wobbles within 3 blocks
    (2 ms of a curve turning every 50 ms or slower) of the every-block run, the sound's level -0.045 dB.
  - Cheaper curves: `findE` keeps its find (one check), the two TIMBRE points' entries compared once per pair (`sameE`)
    and passed on (`driftE`), the swell's index and offset kept per tone, and curves that are not one of the four shared
    swells (a sweep's AMP rates, the second drift) read cos from a table (`kCosT`, 4096 steps, within 3e-7).
  - AVX for the Intel half of sshaper~ (`-Xarch_x86_64 -mavx`): every Intel Mac from 2011; an older one cannot load it.
  Null test (exact mode) against 11c: unchanged (-330 dB).

- Build **2026-12-12b** (user 12-12 12:54-13:01, Live screenshots: "the invisible dials you put in are visible?", their
  edge took no clicks, "why not just put it here (where there's space)", "folded, it doesnt need to be seen"): POS sits
  by FADE on the open lane, as 11a drew it, now a real Live control. The line view's box ends at its x `RX` 344 (device
  519); the lanes' right end is a jsui, `sshaper.rcol.js` (48 x 142 at 519, 27): the wells' right ends, the open lane's
  POS (Drag only; word and value above a 6.2 px knob) and, on TIMBRE, FADE; the folded lanes' chevrons (a click there
  opens the lane). Over them see-through `live.slider`s it places through [thispatcher]: POS (relative: dragged like a
  knob, a 14 px square centred on it; a `live.dial` with alpha-0 colours still drew in Live) and FADE (Inharm Fade, now
  automatable). Folded lanes show no POS. The left column (`sshaper.lanes.js`) lost its dials; its buttons are 52 wide.
  The focused line ends at X1 310 (was 336), a strip's at 324 (was 364), so the ghost points stay left of RX.
  `tools/ui/render_view.js` renders a jsui to SVG for page pictures.

- Build **2026-12-12c** (user 12-12 13:11-13:33: "random place per note would be best ... sync at 100% would sync them up
  as well"; "layer cuts follow note too"; both "yes"):
  - Each note its own place on the swells: PITCH MOD's depth swell, AMP's drifts (both, and the second drift) and the
    note's shared PITCH MOD swell are turned by the note's place (`NotePhase::o`, a hash of the note), so a tone moves
    differently in every note (`Engine::noteFree`; per voice `vswC_ / vaswC_`, the shared swells turned once a block).
    Before, a tone sat at the same point of its swell in every note (the song's beat clock).
  - SYNC 0 .. 100 % (Live parameter range 0 .. 100, was 0 .. 70; `SYNC_MAX`): up to 70 % as before (a note's tones move
    together); from 70 to 100 % the notes' places shrink to 0 and the shared PITCH MOD curve becomes one song curve
    (`gphAll_`): at 100 % every note follows the song's one timing.
  - (UNTIL 25a, now exact Hz) The layer cuts follow the note by EQ FOLLOW (`Engine::cutFollow`): the Hz set is where the cut sits for the anchor
    note; another note's cut sits at Hz x (note / anchor)^EQ FOLLOW, like the filter and the high-pass.
  Measured (`testNoteFree`, `testCutFollow`): the same tones in two notes in step 1.00 before, 0.70 now at SYNC 0 and
  70 %, 1.00 at 100 %; a 400 Hz low cut on A3's fundamental as on A2's with EQ FOLLOW 100 % (0.006 both), 0.091 with
  0 %. Null test (both switched off) against 11c: unchanged. CPU unchanged (bench: chords 20 % mean, 27 % worst 1 %).

- Build **2026-12-12d** (user 12-12 14:11: "go for a build", on mockup `/mnt/project-files/sshaper/mockups/lanes_page_v6.png`
  after v2 .. v5; SHIMMER agreed 13:26 "yeah, lets do that"):
  - SHIMMER (new Live parameter Shimmer, 0 .. 25 ct, 0; `SHIMMER_MAX` HAND-PICKED): each sine wanders on its own slow
    random path (two cosines, 0.12 .. 0.5 Hz and 1.4 .. 1.9x that, from its key and the note's dseed: new paths every
    note), the fundamental and low harmonics SHIM_LOW 0.35 of the depth, the whole from SHIM_FULL 2 octaves up; noise
    bands do not wander. Wavetable's Shimmer unison done per tone (the research, user 12-12: 10 ct DRIFT "too
    conservative"; then DRIFT left as it is, Phase Sync and unison dropped). A voice that only SHIMMER moves works its
    targets out every SHIM_EVERY 8 blocks (`Voice::shimOnly`), each sine's path made once a note (`shR1 .. shSeed`).
    Measured (`test12c`): over 3 s a high tone swings 37 ct, a low one 12; the high tones 50 ct apart at one moment; at
    most 25 ct; a new note's paths up to 32 ct from the last. CPU (bench, scene 2 new: a still sound): still chords 9 % ->
    13.5 % mean at SHIMMER 25, the heavy moving chords 22 % -> 25 %; SHIMMER 0 bit-identical to 12c (null test).
  - Layout (RULEBOOK "Alignment across panels", new): the header's tabs LANES / FILTER / AMP (SEQUENCE renamed) and
    Undo / Reset five equal 44 x 12 buttons, Undo / Reset right-aligned on the wells' right wall (device x 563); on the
    LANES page the header draws the TONE column's titles TONE and MOVEMENT on the wheels' title baseline (y 19, the
    `draw.h title` style); the TONE view's rows from the wells' top (y 27): TONE 3 rows, FOLLOW (INHARM., NOISE, NOTE:
    the anchor, a row now), MOVEMENT 3, VOICE (DRIFT, WIDTH, SHIMMER), then a divider and GAIN its own full-width row
    ending on the AMP lane's bottom (y 160); rows 15 px (were 16.07). The FILTER page's readout moved to the header's
    right end.
  - POS and FADE (user 12-12: "make fade and pos both knobs lined up In a column"): two equal knobs (radius 11, was
    6.2; user: "not so big, now you're squashing the lanes" for 17) in one column centred under Reset, each its word and
    value on one line above; FADE a relative live.slider on its knob like POS (was a click-to-set vertical slider). The
    lanes keep their length.

- Build **2026-12-12e** (user 12-12 13:39 / 14:05: "the harmonic layer level not to raise the fundamental ... its own
  seperate level raising, not something that influences the inner workings"; "go for a build" 14:11):
  - HARMONIC (-24 .. +12 dB, unchanged range) is now a plain output level on harmonics 2 and up, multiplied in with the
    layer cuts (`scut`), so the dominance cap, the level keeper and the missing fundamental do not see it; the
    fundamental, the inharmonic and the noise layers never move with it. (11a moved the whole layer, the fundamental too.)
  - Measured (`testTone`): -12 / +6 move harmonics 2+ by -12.00 / +6.00 dB as heard; the fundamental and the inharmonic
    layer +0.000 dB; the duck and h234 identical. HARMONIC 0: null test identical to 12d.
- Build **2026-12-12f** (user 12-12 14:56: "build and push", on mockup `/mnt/project-files/sshaper/mockups/tone_tidy_v7.png`;
  the list 14:31-14:33, user: "the bigger gap above gain Is fine ... shimmer length Is fine. all of the others, correct"):
  TONE panel tidy-up (view only): FOLLOW and VOICE titles spaced as TONE and MOVEMENT (bar 7 under the rows above, 6
  over the rows below; rows 14, were 15); every number one decimal (100.0 %, 1.0x) ending on one line per column, the
  units in their own column after it (`numEnd`); NOTE's note in the number colour on that line, its arrow in the units'
  column; GAIN's taper 0.5 -> 0.5656 (Live parameter exponent too) so 0 dB sits at 2/3 of its slider, as the levels'
  0 dB. check_view: the number line, one decimal and the titles' spacing.

- Build **2026-12-12g** (user 12-12 16:01: "yeah, that makes sense. go", on mockup
  `/mnt/project-files/sshaper/mockups/blend_hover_v2.png`; 15:31: "I originally wanted it to have the same indicator that
  amp and pitch mod have"): SOUND's BLEND arc gets MOVEMENT's hover guide (circle.h `guided`): five unnamed ticks along
  it, the dashed ghost tick under the mouse, the header "-> blend simple / medium / rich" (thirds of the arc), the word
  under BLEND in the sweep view. BLEND's end words read simple .. rich (were low .. high; user 15:57: placed as ADD's and
  PRUNE's low / high). Display only: the complexity itself is 11b's (`blendRolls`, 12 .. 320 rolls).

- Undo cut (user 12-13 10:15-10:44: "is something eating up undo history?"; "keep the knob as it is, just stop turning
  it"; "yes, all ship with shimmer and drift"; plan points 1-6), in the build after 12g together with SHIMMER copies /
  DRIFT 50 ct: (1) the device never sets POS (`POS_FOLLOWS` false; a strip drag used to write it every mouse step);
  (2) a POS move, by hand or automation, does not save (it goes with the next real change); (3) the state saves after
  10 s of quiet (was 1.5 s); (4) `splitState2`: the timbre commits fill the stores from 0 up, the rest from store 7
  down, so a commit rewrites two stores (three where a store fills); old saves still read; (5) Reset / its Undo set only
  the controls that differ, never POS or the page; (6) the page is a Hidden parameter (no undo, not saved: a set opens
  on LANES). Trade-off: the POS knob can show an old place after a drag or commit until it is turned.
- Build **2026-12-13a** (user 12-13 15:38: "build"; one build with everything since 12g, user 14:40: "we were going for
  everything in one build"; mockups `new_layout_v3.png`, rendered from the code as `one_build_12h_real.png`; code
  comments call it 12h): the undo cut above; SHIMMER as two whole-note copies (0 .. 50 ct, pan +-60 %, noise copied),
  DRIFT to 50 ct, both knobs curved (the SHIMMER thread's patch, same commit as branch `claude/shimmer-copies`);
  five tabs BODY / SHAPE / FILTER / AMP, a gap, RANDOM, all 52 wide with Undo / Reset (option B); the lanes run on to
  POS / FADE (line.h RX 351; rcol 41 wide at 526). SHAPE page (`shape.h`): lanes REVOICE, VOWEL, SIEVE (3 .. 5, each
  Drag / Road / Seq, ORDER, POS; saving format 6), the left wheel SHAPE (REVOICE / VOWEL / SIEVE add), the right TAKE
  AWAY (RETURN / FLATTEN / FILL), gestures as agreed 13:53, hover words as 14:08; REVOICE's KEY and SCALE live.menus
  under its POS (SCALE off = no snapping, the default). PITCH -48 .. +48 st (TONE's last row, left of GAIN), glided.
  RANDOM page (`sshaper.random.js`, no Live controls): COMMIT and ACTION rows, Roll plus six lane toggles each (all on,
  not saved); COMMIT a random wheel commit per lane on, ACTION one random road (Road) or dot / short road (Seq) at a
  random place and length, Drag lanes skipped. The page parameter now has five values (Hidden, not saved). Null test
  vs 12g bit-identical with the new features at rest.

- Build **2026-12-13b** (user 12-13 16:48: "build"; mockups `knobs_lanes_13b_v1.png`, `random_modes_13b_v1.png`):
  RANDOM ACTION gives every lane asked for one random road leg and one random Seq step, whatever its mode (user 16:40:
  "being in drag doesnt mean you can't commit actions to road and seq"); POS and FADE are see-through Vertical
  live.dials (RULEBOOK knob standard, 30 x 36, the ring at the drawn knob, the word and value under it; rcol in the
  front layer) so POS's click area no longer covers KEY (user 16:15); the folded lanes' buttons dimmed and the open
  lane's well under its buttons (option B, user 16:44 "yeah, good"); RANDOM: Road / Seq under ACTION's Roll set all six
  lanes' modes (user 16:46: "all six lanes").

- Build **2026-12-13c** (user 12-13 17:05: "build"; 16:59 screenshots: REVOICE without KEY / SCALE): the right-end jsui
  back in the background layer (13b's front layer covered the live.menus in Live; RULEBOOK note added). POS shows only
  on a Drag lane, as since 12b (the user's lanes were in Seq).

- Build **2026-12-15a** (user 12-15 10:41 local: "build"): the 13d contents (TONE sliders show Live's number; control
  block 64; Reset turns RANDOM's lane switches on; VOWEL make-up gain). Next in the same "build": FM, then the
  redesign (mockup `redesign_v3`).
- Build **2026-12-15b** (same "build"): FM in SIEVE's place on today's SHAPE wheels (shape.h FM: fmMod, fmDepth,
  fmStack, LESS; synth.h fmResolve / fmSetup / fmRender: each carrier's own sine with its phase pushed by its
  modulators' rotations, so every sideband is true and follows PITCH MOD; the depth follows the modulator's movement
  level; save format 7). Stand-ins at play time by harmonic number (CONVENTIONS). FM STRENGTH is in the engine
  (`fmAmt`, 0 .. 2) but gets its control with the redesign. Not heard by the user yet.
- Build **2026-12-15e** (user 12-15 / 16: "build"): the held local work after 15d and the CPU work (see "Current state"
  at the top). Sound unchanged by design (null test 132-137 dB under).

## Structure
- `source/engine/`: `model.h` (blocks, wobbles, rolls with tension), `plan.h` (the way between two timbres or two
  movement states; `materialise` = a commit), `brain.h` (the two memory lines, cursors, deals, pull, release, undo),
  `synth.h` (8 voices, oscillators keyed by block id, noise bands, wobbles, tone / follow / stretch, EQ, filter,
  envelopes, limiter; one mailbox per command type), `controller.h` (brain + engine; the wrapper and the tests use
  only this), `state.h` (saving: the list, the split over 8 stores), `version.h`.
- `source/engine/ear.h` (05a): the ear's loudness profile (ERB bands) and how many picks reach an audible change.
- `source/display/`: `draw.h` (Painter, Carbon colours, accent `#469bc5`), `circle.h`, `tones.h` (09a: the press's tones,
  the gesture, the speeds, shared by the wheels and the show-case), `show.h` (09a: the show-case),
  `line.h` (08a: three lanes, one in focus), `eq.h` (kind 0 the EQ, 1 the FILTER envelope, 2 the AMP page; the same
  formulas as the engine, the display test checks).
- `source/projects/`: `sshaper_tilde` (engine wrapper, saving), `sshaper.circle`, `sshaper.line`, `sshaper.eq`,
  `sshaper.show` (09a) (jbox UI objects), `maxpainter.h`.
- `Sshaper/sshaper.header.js` (tabs, Undo, Reset, the FILTER page's read-out), `sshaper.sound.js` (15c: the sound
  column, knobs, NOTE, the meter's wells), `sshaper.list.js` (15c: the lane list, the tool column, RANDOM's Rolls),
  `sshaper.random.js` (15c: RANDOM's switches),
  `sshaper.anchor.js` (08b: the ANCHOR menu), `sshaper.follow.js` (the FILTER page's left column: EQ FOLLOW, SLOPE), `sshaper.adsr.js`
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
ends; taper exponent 3) and Low / High Cut Slope (12 dB / 24 dB), 102 in all. 11a: Tilt removed; then Harmonic (-24..+12
dB, 0), Drift (0..10 ct, 0), Width (0..100 %, 0), High-pass (-2..10 oct, -2 = off), High-pass Slope (12 dB / 24 dB),
Timbre / Pitch Mod / Amp Position (0..100 %, 0), 109 in all; 12d: Shimmer (0..25 ct, 0), 110 (11b: Mode, Order, the three positions and the
other lanes' modes and orders are visible Live controls in the lanes' column; Gain is horizontal). From 08b the layer envelopes start at -60 / 0 ms / 0 dB / 2000 ms / -60 and the FILTER
envelope at 5 / 600 ms / 0.85 / 200 ms with AMOUNT 0 (Reset uses these). Plus 8 hidden stores State 0..7 (blobs).

## Decisions (and why)
- Nothing is built, pushed or released until the user literally writes "build" (12-12); mockups are checked against
  the neighbouring panels' edges and baselines before they are sent (RULEBOOK "Alignment across panels").
- SHIMMER, not a wider DRIFT or unison copies (12-12): a per-tone wander is the additive engine's own chorus; unison
  copies would double the sine work.
- DRIFT detunes the whole note by one random amount (11c; user 12-12 "for now just whole tone"): 11a's per-tone
  detunes cancelled out to the ear.
- Automated controls are real Live controls (11b, the POS dials): a hidden parameter drawn in a C++ view has no
  "Show Automation". The lanes' column is a jsui that places its Live controls by [thispatcher].
- The EQ's FOLLOW stays on the FILTER page (user 12-11: "I dont want eq elements moved into the main page").
- The wheels have no re-deal arrow (11b): a held sweep that comes back into the middle ring deals again.
- Plans are compiled on the main thread and handed over by pointer; the audio thread only evaluates them (no
  allocation). Oscillators are keyed by block id so glides and commits keep phase.
- While a circle is held every voice hears the preview (what is being shaped); the base is the sound at the cursor.
- A commit snaps the engine's cursor (a glide from the old place swept the line in 5 ms: a click).
- Blend uses the road rules; prune / add / movement use linear fades by the strength.
- Hand-picked numbers are marked HAND-PICKED in the code (deal sizes, 8 voices, caps, envelope, level keeper).

## Known issues
- **Built in 2026-12-22a:** every 12-21 entry below (tabs v2..v4, 48 dB, the Live notes, the FILTER envelope, the mute
  bug, RANGE, GLIDE, instant start). Kept for the reasons.
- **Tabs v3 (user 12-21 21:26 local, "thats pretty good"; mockup `/mnt/project-files/sshaper/mockups/tabs_v3/`, not
  built):** the three AMP layer envelopes get thin dividers between them (as the master's); the EDIT tab's left edge on
  the page's left edge (tabs at 96, 152, 208, 52 wide). 12 / 24 / 48 dB slopes wanted everywhere: FILTER's LP and HP
  slope rows (three segments), TONE's HI / LO cuts, and the per-lane RANGE LO / HI if that is built ("same as on per
  lane, same as ... harmonic/inharmonic/noise lo/hi"); the lit one blue.
- **Tabs v2 (user 12-21 21:22 local: FILTER and AMP "not placed in one unified black background, like the edit is";
  mockup `/mnt/project-files/sshaper/mockups/tabs_v2/unified_pages.png`, not built):** every page one dark field (the
  well colour) to the columns' foot (device y 160), as EDIT; the sections apart by thin dividers only; the open tab
  in the same dark colour, so it joins the page flush. How: eq.h drawEq / drawEnvs backgrounds well instead of panel,
  sshaper.adsr.js and sshaper.follow.js the same (their panel below y 160 stays).
- **Asked 12-21 18:31 local (not built; mockups `/mnt/project-files/sshaper/mockups/range_v1/` and `tabs_v1/`):**
  (1) EDIT / FILTER / AMP tabs all one width, starting at the pages' left edge (96), the open one running down into its
  page as a picked lane runs into its tools (tabs_v1: dark tabs, the open one with an accent top line; KEY FOLLOW's
  background dark like the tool column so FILTER's tab joins it). (2) "the cutoffs at the moment dont have a 12/24
  flip": the click path is wired (sh_sound -> route p -> hlcs ..); only the digits change, the planned fix is 24 on the
  accent fill (above); check with the user that the click registers at all. (3) A 48 dB slope (12 / 24 / 48) for the
  cuts and filters: the user dropped 48 on 12-05 ("12 / 24, drop 48") for the filter; cheap here (the cuts and
  filters are gains per tone, not real filters: one more power in cutGain / filterDb / hpDb); the slope parameters
  become 3-item enums (old sets keep 12 / 24). A device-wide RANGE column (range_v1) is also mocked up.
- **Ideas (user 12-21 18:02 local, not agreed for a build yet):** GLIDE (portamento) is wanted ("this is needed").
  Per-note variation dropped ("too limited as a parameter"; randomisation, if ever, would be a bigger design).
  Asked about: a frequency RANGE for PITCH MOD and AMP in their empty EDIT slots ("highpass 250: nothing under 250
  gets modulated"). Feasible and cheap: synth.h targets() works out each tone's movement (wobble / drift -> cents, dB)
  tone by tone at the tone's own pitch, so a weight from the tone's Hz (a soft edge, e.g. a third of an octave, so a
  tone gliding across doesn't jump) can scale it; tones outside the range can skip the work (a little CPU saved).
  Proposed look: a LO and a HI box in each slot, as TONE's cuts. User 18:03: "250 was just an example, i'd want to
  set the cutoffs myself": LO and HI are the user's own boxes (Live parameters), read as fixed Hz (the user's example).
- **21a in Live (user 12-21 17:46 local, screenshots; "note this down", not built):** (1) EDIT's KEY / SCALE: the
  value Live's live.menu draws ("maj") isn't centred with its word in the box. Suggested: draw the value in
  sshaper.edit.js (same font / baseline as the word) and make the menu's text see-through, as the cut boxes. (2) TONE
  cut boxes: the value overlaps its HI / LO word ("15.6k" over "LO"). Suggested: no decimal from 10 kHz up ("16k",
  "9.5k", "300": at most 4 characters), and if still tight 2 px wider boxes; mockup first. (3) The 12 | 24 slope box:
  12 on the black well, 24 on the accent (blue) fill with light text, as the theme's lit switches.
- **21a checked against every decision of 12-16 .. 12-21 (user 12-21 13:34 local: "re-check if you got everything
  wrong"):** everything matches but these: (1) the FILTER envelope AMOUNT, below (the real drift); (2) the exact-mouse
  point drag was asked for AMP only, 21a also gave it to the FILTER envelope's points: user 12-21 14:10 local "yes
  filter too, thats good" (kept); (3) the ANCHOR menu opens under its box on KEY FOLLOW: user 14:10 "thats good" (kept).
  User 14:10: "dont build anything yet, im still checking".
  Not checkable here: whether Live draws the numbers in its boxes level with their words (the user's 12-16 "no
  offsets" ask; A / D / S / R, RATE / OFFSET are Live-drawn or view-drawn, check in Live).
- **FILTER envelope flat while a point is dragged (user 12-21 13:29 local, 21a: "it shows that im lifting it, but the
  visual doesnt change"; 13:32: "we said there is no amount, amount is how I shape the filter envelope"):** the build
  drifted from what the user agreed. The user's option B: no AMOUNT at all; each point's height IS how far the filter
  moves there (up opens, down closes, from the middle line). What 21a built: the points are still 0..1 shares of a
  hidden AMOUNT (feamt) that starts at 0 and is set by dragging an empty spot of the curve, so at AMOUNT 0 every point
  is drawn on the middle line (eq.h yOfLevel: `yBase - level * amtF() * half`) and does nothing to the sound.
  Fix for the next build (mockup first, not built): the points' levels bipolar, -100..+100 % each (fes, fep, feh, fee:
  ranges 0..1 -> -1..1, so an old set's values stay as they were), drawn straight from the middle line, the drag sets
  only the point; the engine's scale fixed at full (100 % = 6 octaves, FE_OCT); the empty-well AMOUNT drag, its
  double-click and the "AMOUNT" readout go; feamt stays a parameter only so old sets open (unused, as adrift).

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

- 09a, to be confirmed in Live: the show-case (a hidden C++ display over the middle section, shown and hidden by
  [thispatcher] while a sweep is held; it is last in the patch so it draws in front; the see-through Live controls
  under it must still take clicks while it is hidden, e.g. the TONE sliders and ANCHOR); the wheels' hover
  (mousemove / mouseleave on sshaper.circle); the Max wrappers were only syntax-checked here (CI builds them).

- 21a bug (user, Live): every lane mute is On at load. Cause: tools/build_device.py `wire(tinit, 1, d, 0)` bangs every
  parameter control at load, and a bang toggles a live.text in toggle mode. Fix for the next build: leave the mute
  toggles out of that load bang (Live restores and outputs their stored value itself); check they load Off.
- Tabs v4 mockup agreed so far (mockups/tabs_v4/unified_pages_v3.png, /tmp/mock6 sandbox): FILTER box widened so
  its divider meets the master AMP divider at 505 (EQ_R 190,27,315,142; FENV_R 505,27,143,108; FSTRIP_R
  505,135,143,34; EQ GW 306); EDIT gets per-lane RANGE LO / HI (fixed Hz, user-set) each with a 12 / 24 / 48 slope box
  (12 dark; 24 = accent at 25 % over the well, the slider-fill blue #1F323D; 48 = full accent; the same for every
  12 / 24 / 48 slope box: EDIT RANGE, TONE cuts); EDIT columns narrowed (CURVE 62, RATE 46, OFFSET 46, RANGE 178..262, LX 268 LW 84).
  Not built; waiting on the user's verdict.
- User 12-21 19:47: lane RANGE goes in the next build; GLIDE goes in the next build (design proposed, not agreed:
  GLIDE knob in TONE's free slot column 4 row 1 above GAIN, 0 = off .. 2 s, constant time, linear in semitones; each
  new voice starts at the last played note's pitch; a small Legato / Always box). The HI / LO overlap: the user keeps
  decimals ("no way to tell whether im dragging it up or down"); another fix is needed (proposed: wider box + L / H).
  The FILTER envelope note (points -100..+100 %, no AMOUNT) is enough, no mockup.
- 19:55 proposals (mockups/glide_v1, not agreed): HI / LO overlap: L / H rejected ("bad practice"); proposed cut box
  CUT_X 47 (the dial's Live box ends at 47), CUT_W 28 (from 49 / 24), labels and decimals kept. GLIDE: not in OUT
  (user); proposed in EDIT's PITCH MOD row slot (empty 4th column), a slider 0 .. 2 s; legato only (user: "always
  isnt needed"); chords glide voice to voice: old and new chords sorted by pitch, lowest to lowest; extra new notes
  slide from the nearest old note, extra old notes just stop; a chord = notes within 15 ms (as Seq).
- User 12-21 19:57: "yeah, these are great": the wider cut box (47 / 28) and GLIDE (PITCH MOD row slot, legato,
  chord voice-to-voice) are agreed for the next build, as is the tabs v4 mockup with the 24 dim blue.
- User 12-21 20:07, agreed for the next build: KEY / SCALE value drawn centred by the view (Live's menu text hidden);
  GLIDE slider with a time taper (more room for short times, as Live's time knobs); lane RANGE defaults LO 20 Hz /
  HI 20 kHz, 12 dB. Instant attack, AMP rhythms smooth / gate and PITCH MOD speed in beats: being explained, open.
- User 12-21 22:38, for the next build: attack 0 = a true instant start ("I can always make attack a few ms"): a
  fresh note's tones start at their level (no SMOOTH_S glide from 0), ENV_MIN_S to ~0, oscillators from a zero
  crossing so it can't click. AMP rhythms and PITCH MOD seconds: closed, no change.

## Next step
- **LENGTH: READY FOR THE NEXT BUILD, not pushed (user 12-25: "limit wouldn't actually be limit, but length. say 64 possible steps, but length of
  four would just repeat the same 4"; on GLOBAL's place: "sure, let's keep it there for now"; no "build" yet):** on top of the PAD line fix below, both in
  `/mnt/project-files/sshaper/handoff/sshaper-length-after-25b.bundle` (branch `length`, from fc9dd56; it replaces the pad-lines bundle). Mockup: `mockups/length_v1/`.
  - Parameters `tlen` .. `svlen` (0 .. 64, 0 = all, at the end of PARAMS; old sets: all). `source/engine/seq.h` counts the steps for the engine, POINTS and the
    wrapper: from OFFSET's step (the lane's plus the global), around the lane's end; up / down / random stay inside.
  - OFFSET stays on its step when steps are added or taken out (`seqKeep`, the wrapper's `keepStep`; the coordinator's go, NOT confirmed by the user: tell
    him). It is still a share: the wrapper sets Live's OFFSET once after such an edit, so an OFFSET automated in Live gets overridden there. Undo puts both back.
  - EDIT: LENGTH beside OFFSET; GLOBAL's LENGTH is the view's own drag (up = more, 3 px a step HAND-PICKED, double-click = all; "-" when the lanes differ):
    "live" while dragged, the six parameters on letting go, one Undo. OFFSET, CURVE, the switches and the right column are narrower.
  - POINTS: the steps left out are grey. Seq plays steps in the order they were added, so the ones that repeat need not be neighbours.
  - Checked: engine / display / wrapper tests, check_view, build_device, the Max wrappers' syntax (with stand-ins for Apple's headers), null test
    bit-identical with LENGTH at all. NOT seen in Max. For INSTALL.md: "LENGTH: 4 on a Seq lane with more steps: the same 4 repeat, the rest grey; add a step:
    the same 4 still; GLOBAL's LENGTH dragged: every lane, one Undo; double-click: all; type a number in a lane's box; an older set sounds as before".
- **READY FOR THE NEXT BUILD, not pushed (user 12-25, on the PAD's dim TIMBRE line: "yes, fix dimmed line"; no "build" yet):** one commit on top of
  25b (fc9dd56), `/mnt/project-files/sshaper/handoff/sshaper-pad-lines-after-25b.bundle` (branch `pad-lines`: `git fetch <bundle> pad-lines`, then
  cherry-pick its first commit, "Sshaper: the PAD's flat and upright lines..."; the second is this note). Only `sshaper.pad.js`: `thin` / `onPixel`.
  A line exactly flat or upright on a pixel's edge was smeared over two pixels at about a quarter strength each (read from his screenshot): the thin
  blue lines to TIMBRE's and FM's places, those lanes' own lines, their dashed halves most. Now each is moved by at most a quarter of a unit onto a
  pixel; the dashes there are 0.42 wide instead of 0.35, so as strong as the slanted ones. Slanted lines unchanged. check_view and build_device pass.
  NOT seen in Max: add to INSTALL.md's checks "PAD: TIMBRE's and FM's lines as bright as the others, also while the dot is dragged".
The user's Live test of 2026-12-25b (INSTALL.md "This build", points 1 .. 5 first). Then what is left of 25a's:
The user's Live test of 2026-12-25a (INSTALL.md "This build", points 1 .. 5 first). User 12-25 03:02 local: an optimisation run of the whole
device in its own thread, starting from the released 25a. The notes below (12-24, 12-25) are built unless they say otherwise. Older:
The user's Live test of 2026-12-22a (INSTALL.md "This build"). Then what is left of 2026-12-21a's. Then the user's Live test of 2026-12-15e (INSTALL.md: Live's CPU meter with SHIMMER on, and the 15e UI items). Then the
user's Live test of 2026-12-15c (the redesign, INSTALL.md). To confirm in Live (not measurable here): the list's POS
knobs as Live's Tiny dial (15 x 15, no number); the live.meter~ colours and orientation; the tool column's hover marker
(jsui onidle); the NOTE menu over the sound column (the dials under it are hidden while it is open); KEY / SCALE
live.menus inside their slot boxes; the SPECTRUM always showing the sound at the cursor. Then the earlier lists:
2026-12-15b (FM), 2026-12-15a, 2026-12-13c / 13b, 2026-12-13a and older (INSTALL.md).
- **MEMORY, the global processing layer (user 12-24 21:04: "ok, ill give memory my go, dont build anything yet"): the idea is agreed, NOTHING is in the device.**
  After all six lanes, on every tone while the note is held: a tone gets louder at once but quieter only slowly; its pitch
  drifts to a new place the same way. One knob for how slowly (0 = exactly as today, full = freeze). After key-up the normal
  release takes over. The PAD stays. Proposed, not agreed: the knob in the free middle place of the OUT column; AMP's level
  movement left out of the memory so its chops stay sharp. Offline sketch: /mnt/project-files/sshaper/audition/global_v1/
  (src/synth_gp.h, gpStage). GRAVITY (same folder) was not picked. He did not ask for the clips: ask before making more.
- **User's Live test of 24b (12-25 00:15 local; 00:16: "just dont build anything yet, just check everything, note everything down"). CHECKED IN THE CODE, NOTHING FIXED OR BUILT YET:**
  1. BUG KEY / SCALE menus open the script file: `sshaper.edit.js` sends "open <k>" to the keymenu jsui, and `open` is Max's own
     message to a js / jsui (it opens the script in the editor). Fix: another word (as ANCHOR's), on both sides.
  2. BUG INHARMONIC FADE does not react: its varname "Inharm Fade" has a space, so `script show Inharm Fade` (build_device.py,
     page messages) names no object and the slider stays hidden; the view still draws it. Fix: quote the name in the
     message (varnames never change); assert it for every scripted name.
  3. BUG HI / LO cuts leak FM: the cut lowers a carrier, but its sidebands are made after it (fmRender). Measured, E2, harmonics
     alone, HI 1 k / 48: above 2 k -66 .. -148 dB without FM, -31 dB with FM at 100 %. Also by design (12c): the cuts slide
     with the note by EQ FOLLOW (100 % by default) from ANCHOR (A2): "1k" is 2.4 k on C4, 4.8 k on C5. Whether the TONE cuts
     should follow is an open question. INHARMONIC / NOISE at -24 dB with HI 20 k add about -45 dB there.
  4. TURN endless (wanted): the box's Live control stops at 0 / 359; the view must take the drag and wrap, the parameter
     stays 0 .. 359.
  5. PAD push looping past the ends (wanted; how is open): suggested a closed loop, the last point gliding into the first, so no jump; a
     Stop / Loop choice on the PAD.
  6. POINTS: the lane's own place against where it is played (the small blue arrow is too small; Seq and Path too): a mockup.
  7. The fundamental's place: REVOICE moves h2 up to 24 st down, so an octave under the note at most. FILTER's axis starts 2 octaves under
     it: enough. The lane pages' SPECTRUM starts AT the note and draws TIMBRE's tones as they are before REVOICE
     (sshaper~ sendTones / sendShapeTones clamp to ratio 1): needs room on the left and the moved tones.
  8. VELOCITY: today only the level (vel / 127, always full). Wanted: filter envelope amount, level amount; maybe its own
     section. Suggested on top: a curve, FM depth, each lane's position, attack.
  9. HARMONIC / INHARMONIC / NOISE down to -inf (wanted; now -24). HARMONIC never touches the fundamental (12d): at -inf it should
     go too, or the layer is not silent (to confirm).
  10. CURVE on Drag lanes (asked: any reason not?): none; `curved()` is only used for Path / Seq. A Drag lane that already has
     a CURVE would sound different in old sets.
  11. GLIDE is not monophonic (legato, chords note to note).
  12. Undo: Sshaper's button covers commits, RANDOM batches, point deletes, Path / Seq edits, clears, Reset. Not: PAD's Reset lines
     and EDIT's GLOBAL (up to six parameters each, so six steps in Live's own undo), the mode word, arrow, M, KEY, knobs, the dot.
     Suggested: the two that change six at once join Sshaper's Undo.
- **Answers and checks after it (user 12-25 00:29 local). STILL NOTHING BUILT; "no mockup before we figure every question or open thought out":**
  - Agreed: PAD Stop / Loop; CURVE works on Drag too, never dimmed; HARMONIC / INHARMONIC / NOISE down to -inf; a mute for the
    fundamental only; the position markers on Drag, Path and Seq (he sees a mockup before the build). FILTER's room under the note is enough.
  - HI / LO cuts: he expected exact Hz. They follow by EQ FOLLOW since 12c (his "layer cuts follow note too", 12-12). To do: fixed
    Hz (`Engine::cutFollow` false; testCutFollow and INSTALL.md with it).
  - KEY / SCALE offset: the code puts word and value 0.1 px apart, his screenshot (2x) shows about 0.75 .. 1 px, the value low, the
    word slightly high. So Live places each font / size on its own (likely snapping to pixels; NOT confirmed, not visible in our renderer); a nudge
    can't hold on every row. To do: whole-pixel baselines for boxes, the value at the other cells' 6.3, then compare in Live. The
    INHARMONIC FADE cell in his earlier picture has word and value centred alike.
  - GLIDE swallows notes (read in startNote / assignChord / closeChord, not yet a test): above 0, a note more than 15 ms after
    the last chord opened takes over a held voice and the other held ones are released; a rolled chord ends as one note. The
    taken voice also keeps the old velocity. Proposed (open): portamento, every key its own voice, sliding in from the note before.
  - SPECTRUM on the lane pages (sendTones / sendShapeTones) draws TIMBRE's stored tones: no REVOICE, VOWEL, FM sidebands, layer
    levels, cuts, or AMP / VIBRATO movement; nothing under the note, nothing over 7 octaves (7 k on A1). FILTER's live partials have
    all but the FM sidebands. Proposed: SPECTRUM draws the sound as played.
  - User 12-25 00:35 local: portamento for GLIDE "yes, we do that"; KEY / SCALE baselines "okay"; SPECTRUM as played "yes"; HI / LO at
    exact Hz "logical" (backed; FILTER keeps EQ FOLLOW). VELOCITY: settled last, just before the mockup.
  - User 12-25 00:37 local: HI / LO "good"; MEMORY is talked about separately, after VELOCITY. Cmd+Z asked about. Found by reading (NOT
    tested in Live): a Cmd+Z on a save's step puts the stores back, but loadChunk drops anything later than LATE_MS, so the device keeps
    its lines while the stores hold the old ones, and nothing marks it dirty: a set saved then may reopen without the latest moves.
    Proposed (open): follow it, restore() the older state when the stores step back (Redo likewise); a knob's Cmd+Z is
    dropped from Sshaper's own list, not added as a new action. One save writes several stores: check how many steps Live makes.
  - User 12-25 00:38 local, agreed for the next build: the fundamental's mute at the HARMONIC dial (HARMONIC at -inf = overtones only);
    Undo: Sshaper's button covers every hand action in order, and the device follows Cmd+Z / Redo ("let's try it": to be tested in Live).
  - User 12-25 01:02 local on VELOCITY: LEVEL and FILTER ENV yes; FILTER ENV goes negative (reverses); attack and lane position only a mental
    note; "dont worry about old sets, there are none" (defaults are free); he wants to be able to reverse the reading globally; he asks why FM and no other
    lane, and doubts the AMP page. Proposed back (open): a flip on CURVE; velocity scales a lane's own strength (FM, VOWEL STRENGTH, VIBRATO DEPTH); its own page.
  - User 12-25 01:08 local: velocity on FM's STRENGTH "yes, thats a good idea"; "do we need all of those?". Proposed back (open): only LEVEL,
    FILTER ENV, FM (the last two -100 .. 100); no CURVE (Live's Velocity effect does it), no flip, no own page: a small section, place in the mockup.
    This replaces the two proposals around it.
  - User 12-25 01:48 local, agreed: VELOCITY = LEVEL, FILTER ENV, FM ("these three for now"). No CURVE, no flip, no page of its own.
  - User 12-25 01:50: Memory leaves AMP and VIBRATO alone, "yes". 01:52 "let me hear the difference": clips off / rings on / slides in
    /mnt/project-files/sshaper/audition/memory_ring/ (src: a jump leaves a copy of the tone at the old pitch that dies away). Waiting for his pick.
  - User 12-25 02:15 "slides are bad. just rings on": MEMORY = one knob in time (off, 0.1 .. 20 s, top = hold until key-up), per note, on
    TIMBRE / REVOICE / VOWEL / FM; AMP and VIBRATO alone; a moved tone's old pitch rings on under the new. Measure its CPU before the build.
  - User 12-25 02:39 on next_v4: "ok, let velocity stay there for now"; asked if the columns' order is logical. Suggested (mockups/next_v5/
    column_order.png, src/sshaper.sound.js over next_v4): TONE, VELOCITY, LANES, MOTION, VOICE, OUT. His pick, 02:40: VELOCITY between
    MOTION and VOICE: TONE, LANES, MOTION, VELOCITY, VOICE, OUT (that is what next_v5/src/sshaper.sound.js holds now). The look is settled
    unless he adds to it; the switches quiet (A) as drawn, he was told so. WAITING FOR THE WORD "build".
  - User 12-25 02:33 on next_v3: the space beside M 1.5 x wider; VELOCITY on EDIT "looks like a duct tape fill, it lacks logical uniformity" (he did not
    pick A or B). Drawn in /mnt/project-files/sshaper/mockups/next_v4/ (src/): VELOCITY a field of three dials between VOICE and OUT (LEVEL,
    FILTER ENV, FM), on every page; EDIT's right side only RANDOM and GLOBAL, on the lanes' own rows; the device 950 wide (908 + 38.4 the
    field + 3.6 the shelves), the pages as wide as before; shelf: name 4, POS 61, mode word 71.8, arrow 90.4. Waiting for his answer.
  - User 12-25 02:29 on next_v2: EDIT's random / global / velocity part "looks outdated"; more room between M and POS, the same between the longest
    name and M. Drawn in /mnt/project-files/sshaper/mockups/next_v3/ (src/ has all of the mockup so far): one dark page to its end; RANDOM
    (COMMIT x16 | Roll, ACTION x1 | Roll), GLOBAL, VELOCITY with the lanes' title style and a line between; the switches A dim blue or
    B solid; M placed midway between the longest name (measured in the font as drawn, so it holds in Live) and the POS ring. Asked: A or B.
  - User 12-25 02:26 on next_v1: every M the size of the 12 dB box (10.4 x 11) and aligned; Reset lines centred; the position markers at the TOP
    of their lines (the foot is crowded). Drawn in /mnt/project-files/sshaper/mockups/next_v2/ (src/mockup.diff against this branch; it has a
    render_device.js that measures with the real stand-in fonts: take it over at the build). Shelf: M 36.7, POS 56.8, mode word 66.9,
    arrow 86.4; the POS dials move with it. Waiting for his answer. What it replaces of next_v1:
  - Mockups shown 12-25, waiting for his answer: /mnt/project-files/sshaper/mockups/next_v1/ (1_markers, 2_pad, 3_edit_sound; src/mockup.diff
    against this branch): hollow box = the lane's own place, solid blue = what plays, blue line between; the small arrow only on
    Path / Seq (the point the tools shape). PAD Stop | Loop between Y and Reset lines. FUND M over HARMONIC's cuts; MEMORY between
    TRANSPOSE and GAIN; VELOCITY under GLOBAL on EDIT (the column's titles moved up to make room); CURVE lit on Drag.
