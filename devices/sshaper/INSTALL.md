# Sshaper: install and first test

## Install
1. Download `sshaper-mac.zip` from the "Sshaper — latest build" release and unzip it.
2. Move the `Sshaper` folder into `~/Documents/Max 8/Library/` (replace the old one).
3. Once per download, in Terminal: `xattr -dr com.apple.quarantine ~/Documents/Max\ 8/Library/Sshaper`
4. Quit Live completely if an older Sshaper was loaded (Live keeps loaded externals in memory), then drag
   `Sshaper.amxd` onto a MIDI track. Use a fresh copy: a copy saved inside an older set keeps the old layout.

The Max window should print `sshaper~ 2026-12-26a`, `sshaper.line: 2026-12-26a`, `sshaper.eq: 2026-12-26a`,
`sshaper.show: 2026-12-26a` and `patch 2026-12-26a`.

## This build (2026-12-26a): what to check
LENGTH for Seq lanes, and the PAD's dimmed lines. Use a fresh copy of Sshaper.amxd.
1. **LENGTH** (EDIT, beside OFFSET): on a Seq lane with more than 4 steps, drag LENGTH from "all" to 4: the same 4 repeat, from OFFSET's step. Up,
   down and random stay inside them. Try typing a number in the box too. 0 reads "all".
2. **POINTS**: the steps that play are blue, the others grey. Seq plays steps in the order you added them, so the ones that repeat can lie apart.
3. **OFFSET** stays on its step: add or take out a step on that lane: the same ones play on; Undo puts both back. If the lane's OFFSET is automated in
   Live, such an edit overrides the automation until you re-enable it.
4. **GLOBAL's LENGTH** (beside the GLOBAL title): drag up for more, on every lane at once, heard while you drag; one Undo takes it back;
   a double-click: all. It reads "-" when the lanes differ.
5. **EDIT's narrower boxes** (CURVE, OFFSET, LENGTH, commit / action, the right column): every word and number clear of the other, and each answers a drag.
6. **PAD**: TIMBRE's and FM's lines as bright as the others, also while the dot is dragged.
7. An older set sounds as before.

## 2026-12-25b: what to check
RE-BLEND, overtones in key, REVOICE's stand-ins, the two console errors of 25a, and the lighter sound engine. Use a fresh copy of
Sshaper.amxd. A set saved with this build does not open in 25a, so keep a copy of the sets you care about.
Only Live can show these, please try them first:
1. **CPU**: it should be clearly lower than 25a with the same set.
2. **Saving**: a set with many commits: save, close, open: every point is there, and the Max window has no "memory lines are too long" any
   more. Open one of your older sets too.
3. **PAD**: point at the lanes: no "text_measure" error in the Max window.
4. **SPECTRUM** and the lane display while notes play: they draw as before.
5. **RE-BLEND's picture** on each lane: drag its amount: the ring makes half a turn and fills blue.

The rest:
6. **RE-BLEND** (the middle tool of every lane; on TIMBRE in BLEND's place): as much as before, rolled anew. First put something on the lane with
   ADD, then press RE-BLEND on the SPECTRUM. The amount: how much of what is there changes. Higher on the SPECTRUM: further from the old to the
   new. On REVOICE the tones jump to their new notes one by one instead. It has nothing to do on a plain sine or an empty lane.
7. **SCALE** (EDIT): with a scale chosen every overtone is in key, also where REVOICE does nothing or is muted. INHARMONIC, NOISE and FM's side
   tones stay free. SCALE off sounds as before.
8. **REVOICE over TIMBRE points**: PRUNE the sound after a REVOICE commit: the moves now go to the nearest tones that are left (before, they went silent).
9. **CALM** under 100 %: on another TIMBRE point it now calms the nearest moving tone. An old set with such a CALM can sound a little different there.

## 2026-12-25a: what to check
Everything agreed on 2026-12-24 and 25. Use a fresh copy of Sshaper.amxd: the device is now 950 wide.
Only Live can show these, please try them first:
1. **Undo** (Sshaper's button): turn a few knobs, drag a point, commit, move the PAD's dot, Reset lines, GLOBAL, RANDOM ACTION. Each
   press takes back the last thing you did, one at a time and in order. Automation must not end up in it. (Values typed on the
   keyboard or turned by a MIDI controller can't be told from automation: they are not in it.)
2. **Cmd+Z / Redo**: after a commit wait about 12 seconds (the device saves), then Cmd+Z: the point goes, Redo brings it back. A save
   can be two steps in Live; then it takes two presses. Whatever you did after the last save (up to 10 s) goes with it.
   A knob's Cmd+Z puts the knob back and leaves Sshaper's own Undo list too.
3. **KEY and SCALE** on EDIT open their own small menu now (they opened a script), and the values sit level with their words.
4. **INHARMONIC FADE** on EDIT moves.
5. **CPU** with MEMORY up: about the same as before while it is off; a few % more on fast Paths with it on (measured here, not in Live).

The rest:
6. PAD: **Stop | Loop** (Loop: a lane pushed past its end goes on into its other end, no jump); **TURN** goes round without end.
7. POINTS: at the top, a hollow box is the lane's own place, the solid blue one what plays (PAD, CURVE), a blue line between.
8. The tools' amounts: a click on a picture jumps there, a drag goes on; the fill shows how much. The PAD's new dot.
9. CURVE works on Drag too.
10. TONE: HARMONIC, INHARMONIC and NOISE go down to -inf (HARMONIC: the overtones only); FUND's **M** mutes the fundamental alone.
    HI and LO sit at exactly the Hz they read, on every note (they followed the note before), and FM no longer gets past them.
11. **GLIDE**: every key keeps its own voice and slides in from the note before; no note is swallowed in a chord.
12. **SPECTRUM** draws the sound as it plays: REVOICE, VOWEL, FM, levels, cuts, filter; with room under the note.
13. **VELOCITY**: LEVEL (0 % = every key equally loud), FILTER ENV and FM (below 0 a harder key gives less).
14. **MEMORY** (OUT): what TIMBRE, REVOICE, VOWEL and FM leave behind rings on for that long; at the top it holds until you let go.
    AMP and VIBRATO are left alone.
15. Look: six columns TONE, LANES, MOTION, VELOCITY, VOICE, OUT; every M the size of the 12 dB box; EDIT's RANDOM and GLOBAL on the lanes' rows.

## 2026-12-24b: what to check
The PAD page and two fixes from your 22a notes. It holds everything of 2026-12-24a too (the list below). Use a fresh copy of
Sshaper.amxd.
1. PAD (the dot in a square, under AMP's icon): first give the lanes some points (EDIT, RANDOM COMMIT). Hold a chord and
   drag the dot: every lane moves from where its own Drag / Path / Seq has it. The bars on the left show each lane's own
   place (grey) and where the dot puts it (blue). A lane with one point has nowhere to go.
2. A press on the pad puts the dot there; a double-click puts it back in the middle, where it changes nothing.
3. TURN turns a lane's line, FOLLOW is how much of the push it takes, CURVE how the push grows from the middle out. Reset
   lines puts every TURN back (30 degrees apart); FOLLOW and CURVE stay.
4. Automate X and Y (right-click them): the sound should glide, no clicks.
5. Point at a lane (its shelf, its row or its line): all of it lights up white.
6. EDIT, KEY and SCALE: their menus were empty black lists in 22a. They open as the ANCHOR menu does now. (No right-click
   Show Automation on them any more; they are still in Live's automation list.)
7. FILTER, KEY FOLLOW: the three sliders have their blue fill.

## 2026-12-24a: what to check
The new look (mockups pages_v4), VIBRATO, the CALM fix.
1. Left strip: EDIT, FILTER, AMP icons, then Undo and Reset. A click opens a page; a click on a lane goes back to
   its tools. Reset asks once: it turns blue, a second click resets.
2. Lanes: six shelves with name, M, POS, mode, ORDER. A click on the mode word steps Drag -> Path -> Seq; a click on the
   arrow steps up -> down -> shuffle. The lane page has no mode or ORDER buttons any more.
3. Lane tools: ADD / BLEND / PRUNE, ADD / RETURN and so on, each with a picture. Drag up / down on one for its amount
   (the picture redraws), double-click for its usual amount. Then press and drag on SPECTRUM as before.
4. CALM (VIBRATO, AMP): its amount now works. A low amount stills a few of the place's moving tones, 100 % all of them
   (before, every press stilled all). A re-roll picks other ones.
5. PITCH MOD is called VIBRATO on the device. In Live's automation list it is still "Pitch Mod ..." so old sets keep
   their automation.
6. EDIT: lines between separate settings; INHARMONIC FADE only in the last column, over KEY / SCALE.
7. FILTER and AMP fill the full height. The filter's reading (F, res, slope) is at the EQ's top right.
8. POINTS: a press near the start of the line no longer changes the lane's ORDER by accident.
9. Check in Live: every see-through control sits on its drawing (numbers level with their words, menus open under
   their boxes). My renders can't show Live's own controls.

## 2026-12-22a: what to check
Your notes from testing 21a, plus RANGE and GLIDE. Use a fresh copy of Sshaper.amxd.
1. Mutes: every M is off when the device loads (a fresh copy and a saved set). A click on the M flips it.
2. FILTER envelope: no AMOUNT. Each point's height is the move (up opens, down closes, from the middle line; the top
   = 6 octaves). An old set's points now move the filter by their own height (the old AMOUNT is ignored).
3. Slopes: 12 / 24 / 48 everywhere. FILTER's LOW-PASS and HIGH-PASS rows have three buttons. TONE's and the lanes'
   slope boxes step 12 -> 24 -> 48 on a click: 12 dark, 24 the dim blue, 48 blue.
4. Tabs: EDIT, FILTER and AMP one width from the pages' left edge; the open one joins its page. FILTER and AMP are one
   dark page like EDIT; AMP's layers have dividers; FILTER's divider lines up with the master AMP's.
5. TONE cut boxes are 4 px wider: "15.6k" stays clear of HI / LO.
6. EDIT: KEY / SCALE values are drawn by the device (check they sit level with their words and the menu still
   opens on a click). CURVE, RATE, OFFSET are narrower.
7. RANGE (EDIT, every lane but TIMBRE): LO and HI in Hz with their slopes. Only tones between them get the lane's
   effect (PITCH MOD's wobble, AMP's movement, REVOICE, VOWEL, FM). 20 / 20k = all tones.
8. GLIDE (EDIT, PITCH MOD's row): 0 = off. Play a note, keep it held, play another: it slides. Chords: hold one,
   play the next; each note slides from its match, low to high. Let go before the next note: no slide.
9. Attack 0: a note now starts on its exact sample (it could be up to 1.3 ms late before).

## 2026-12-21a: what to check
The EDIT redesign (mockups edit_v1..v9, queued_build). Use a fresh copy of Sshaper.amxd: the device is now 908 wide.
Note: FILTER envelope AMOUNT is now % (-100..100 % = the old -6..+6 octaves). An old set's AMOUNT reads its old
octave number as % (e.g. 3 oct becomes 3 %): set it again.
1. Header: SOUND title, EDIT tab, then FILTER | AMP. RANDOM's page is gone; it lives in EDIT.
2. EDIT: per lane CURVE, RATE, OFFSET (Seq only: reads the step it starts on, "+2"), the lane's slot, the commit /
   action switches. CURVE and RATE are dim in Drag, OFFSET dim unless Seq (they still work). The Roll counts: drag on
   "x16" (right / up more). GLOBAL Drag / Path / Seq and up / down / shuffle set every lane; lit only when all agree.
3. Seq: press Live's play: every Seq lane starts from its first step (plus OFFSET).
4. M on each lane but TIMBRE: mutes its sound only; the lane still plays on, Undo, Roll and saving still work.
5. Sound column: TONE has HI / LO cut boxes per layer (drag the number; click 12 / 24 for the slope), LANES has RATE,
   CURVE AMT (scales every CURVE; 100 % = as set), OFFSET (added to every Seq lane).
6. FILTER: KEY FOLLOW has EQ, INHARMONIC, NOISE and ANCHOR (its menu opens under it), then the slopes. The EQ fills
   its box. The FILTER envelope: drag the curve (or a point) up / down for AMOUNT, double-click the empty well: 0.
7. AMP: no cut row; all A / D / S / R boxes on the same two rows. A dragged point lands under the mouse; Shift drags
   finely as before.
8. Everywhere "Path" instead of "Road"; random ORDER is a shuffle icon; the Seq indicator is an arrow on the lane's
   top.
9. Check in Live: the numbers in the boxes sit level with their words (my renders can't show Live's fonts).

## 2026-12-15e: what to check
Use a fresh copy of Sshaper.amxd.
1. CPU (Live's meter, 4-note chords, the same set as before): SHIMMER on should cost far less than in 15d (offline:
   about half); plain, WIDTH and FM a little less (offline: 10-20 %). The sound should not change: tell me if
   anything sounds different, even slightly.
2. POINTS: delete a point with its x in the row; Undo brings it back with its markers and steps.
3. Every mouse edit on a Road or Seq is one Undo step.
4. OUT RATE now 1/16x .. 16x; the stretch reading (1.00x) sits in the bar's middle.
5. RANDOM: clicking a lane goes to its tools.
6. The slot sliders have no blue bottom line.

## 2026-12-15d: what to check
Mockup redesign_v5. Use a fresh copy of Sshaper.amxd.
1. No SOUND tab: the LANES list stays on every page. On FILTER or AMP, click a lane: you land on its tools.
2. OUT, middle knob RATE: at 2.00x a Road / Seq plays twice as fast, at 0.50x half as fast; 1.00x as drawn.
3. REVOICE: CURVE under KEY / SCALE. At -100 % the new pitch comes at once, at +100 % at the very end, 0 % even.
4. RANDOM: click "x16" to step it (1, 2, 4 .. 64). Roll COMMIT with x16: every lane that is on gets 16 points; one
   Undo takes them all back. ACTION's box does the same for Road / Seq actions.
5. A / D / S / R and LO / HI numbers: right-aligned now; KEY / SCALE values larger. Tell me if they still sit low.
6. FILTER: KEY FOLLOW column (EQ, LOW-PASS SLOPE, HIGH-PASS SLOPE), the EQ narrower. AMP: four envelopes from the
   tool column.

## 2026-12-15c: what to check
The redesign (mockup redesign_v4). Use a fresh copy of Sshaper.amxd.
1. SOUND page: click a lane in the list (TIMBRE .. AMP); its tools show beside it. Click a tool at an amount (left
   less, right more), then press on SPECTRUM: aim, move sideways to widen, up for stronger, let go to keep. The new
   point shows under POINTS.
2. While pressing, move down into "re-roll / cancel": the pull is dropped. Move back up: a new roll. Let go down
   there: nothing kept.
3. Each lane's mode (Drag / Road / Seq) and ORDER under its tools; the POS knob on its row in the list.
4. Slots: TIMBRE INHARMONIC FADE, REVOICE KEY / SCALE, VOWEL STRENGTH (-200 .. 200 %), FM STRENGTH (0 .. 200 %).
5. Sound column: every knob drags, double-click resets, right-click Show Automation; NOTE opens its menu; the meter moves.
6. FILTER and AMP: as before, now the panel's full width. RANDOM: Rolls in the tool column, switches by each lane.

## 2026-12-15b: what to check
FM replaces SIEVE (SHAPE page; the redesign comes later, this is FM on today's wheels).
1. SHAPE wheel, FM arc: press, aim at part of the spectrum, pull. Along picks the modulator (h1 near the bottom end ..
   h32), the pull sets depth and how many harmonics (1 .. 8). Listen: buzzy at h1 / h2, bright and glassy higher up.
2. Pull again with the same modulator: deeper. With another one: both act (at most 2 on a harmonic).
3. TAKE AWAY, LESS: few .. all of the FM'd harmonics in the aim lose depth; a full pull takes FM off.
4. FM points glide on the FM lane (Drag / Road / Seq) like the other lanes; Undo removes the last one.
5. Prune TIMBRE after an FM commit: the FM keeps going on the nearest harmonics left.
6. An older set: its SIEVE points come back as empty FM points (SIEVE is gone).

## 2026-12-15a: what to check
1. TONE: each slider shows its number; click it, type a value, Enter. Right-click > Show Automation works.
2. CPU: a heavy chord peaks lower than in 13c (control block now 64 samples). Sound unchanged otherwise.
3. Reset: RANDOM's six lane switches come back on.
4. VOWEL: a strong vowel no longer drops the note's loudness (make-up gain).
Then 13c's list.

## 2026-12-13c: what to check
1. SHAPE, REVOICE open: the KEY and SCALE boxes show under POS (POS only on a Drag lane) and open on a click.
2. POS / FADE still drag like knobs and double-click resets.
Then 13b's list.

## 2026-12-13b: what to check
1. RANDOM ACTION's Roll with lanes in Drag: each lit lane gets a road and a Seq step; switch a lane to Road or Seq to
   hear them.
2. RANDOM: Road / Seq under ACTION's Roll switch all six lanes to Road / Seq in one click.
3. POS and FADE: drag them like any Live knob; double-click resets; nothing of Live's dial shows. On SHAPE, the KEY box
   opens on a click right under POS (POS no longer takes it).
4. The folded lanes' buttons are dimmed; the open lane's buttons sit on its dark well.
Then 13a's list.

## 2026-12-13a: what to check
Use a fresh copy of `Sshaper.amxd`. It should look like `one_build_12h_real.png`.
1. Tabs: BODY / SHAPE / FILTER / AMP, a gap, RANDOM, all as wide as Undo / Reset. BODY is the old LANES page; its
   lanes now run on to POS / FADE.
2. SHAPE: the left wheel reads SHAPE (REVOICE, VOWEL, SIEVE), the right TAKE AWAY (RETURN, FLATTEN, FILL); the lanes
   read REVOICE, VOWEL, SIEVE. Hold a note, sweep REVOICE: some tones move by semitones; let go: a point on REVOICE.
   VOWEL adds peaks, SIEVE thins the harmonics; RETURN / FLATTEN / FILL take some of it back. Hover shows "N st",
   "N peaks", sparse .. dense, few .. many.
3. On REVOICE (in focus): two menu boxes under POS, KEY (C) and SCALE (off). Pick a key and "maj": REVOICE's moved
   tones land in that scale. Check the boxes look right in Live (Live draws them; the names should fit).
4. Switch BODY <-> SHAPE: each keeps its own lane in focus; FADE only on TIMBRE.
5. PITCH (TONE's last row, left of GAIN): -48 .. +48 st, the whole sound moves smoothly; automate it over a curve: no
   steps.
6. RANDOM: COMMIT's Roll gives each lit lane a random commit (new points appear); ACTION's Roll adds one random road
   (Road lanes) or dot / short road (Seq lanes), nothing on Drag lanes. Toggle a lane off: Roll skips it.
7. A set saved with SHAPE points reopens with them; an older set opens as before.
Then the undo and SHIMMER lists below.

## Undo (ships with SHIMMER / DRIFT): what to check
1. Work for a minute (gestures, strip drags, page tabs), then open Live's Edit menu: Undo names your last own action,
   not "Change in Sshaper". Dragging a lane strip adds nothing; clicking the page tabs adds nothing.
2. The POS knob no longer follows the cursor; turning it (or automating it) moves the cursor as before.
3. Reset, then Undo: the controls come back as before.
4. Save the set (wait 10 s after your last change first), close and reopen: the lines come back; the set opens on BODY.
   An older set still opens with its lines.

## 2026-12-12g: what to check
1. Hover over SOUND's BLEND arc: small ticks along it, a dashed tick under the mouse, and the header reads
   "→ blend simple", "medium" or "rich" as you move along it. Its ends read simple .. rich, placed like ADD's low .. high.
2. Press on BLEND: the sweep view shows the word under BLEND; a press near "rich" makes a busier new sound than one near
   "simple".
Then 12f's list.

## 2026-12-12f: what to check
Use a fresh copy of `Sshaper.amxd`. The TONE panel should look like `tone_tidy_v7` (right side):
1. FOLLOW and VOICE have the same space above and below them as TONE and MOVEMENT.
2. In each column the numbers end on one line, every one with one decimal (100.0 %, 1.0x), the units after it.
3. NOTE shows A2 like a number, its small arrow where the units are; a click still opens the menu.
4. GAIN at 0 dB sits at two thirds of its slider, like HARMONIC at 0 dB; dragging it still works.
Then 12e's list.

## 2026-12-12e: what to check
1. TONE's HARMONIC: hold a rich note and turn HARMONIC down to -24 dB: the overtones fade and the fundamental (the low
   pure tone) stays exactly as loud. Turn it up to +12: the overtones get louder, the fundamental does not move, and
   INHARM. and NOISE stay where they were.
2. At 0 dB it sounds exactly as 12d.
Then 12d's list.

## 2026-12-12d: what to check
Use a fresh copy of `Sshaper.amxd`.
1. The page looks like `lanes_page_v6`: tabs LANES / FILTER / AMP and Undo / Reset all one size, Undo / Reset at the
   lanes' right edge; TONE and MOVEMENT on one line with the wheels' titles; HARMONIC's top level with the lanes' black
   wells; GAIN its own row at the bottom, level with the AMP lane's bottom.
2. SHIMMER (VOICE, under WIDTH): turn it to 10-25 ct and hold a rich note: the upper tones drift against each other
   slowly (a chorus-like shimmer), the pitch stays clear; with WIDTH up it moves around the stereo field. Each new note
   wanders differently. At 0 it sounds exactly as before.
3. FOLLOW's NOTE row: click it, the anchor menu opens and picks as before.
4. POS and FADE: two knobs in one column. Drag each up / down from anywhere on it (no jump on a click); right-click
   either: "Show Automation". PITCH MOD / AMP lanes show only POS.
5. Undo, Reset (double-click) and the page tabs work as before; the FILTER page's readout sits at the header's right.
6. CPU: a still pad with SHIMMER up costs a bit more than without (here 9 % -> 13.5 % of each buffer).
Then 12c's list.

## 2026-12-12c: what to check
1. With AMP or PITCH MOD movement on and SYNC at 0: play the same note twice, or a chord: each note now moves on its
   own (before, every note dipped and swelled together with the song's beat).
2. SYNC now goes to 100 %. Up to 70 % it works as before inside each note; from 70 to 100 % the notes come together,
   and at 100 % they all move in step again.
(Since 2026-12-25a the cuts stay at the Hz they read; what follows was so until then.)
3. AMP page: set a layer's LO or HI cut, then play high and low notes: the cut moves with the note (fully at EQ FOLLOW
   100 %, not at 0 %). The Hz you set is where it sits for the anchor note.
Then 12b's list.

## 2026-12-12b: what to check
Use a fresh copy of `Sshaper.amxd`.
1. The open lane (in Drag) has POS by FADE, its word and value above a knob, as in the picture. Folded lanes show none.
   No grey Live knob shows anywhere.
2. Drag the POS knob up and down, starting on any part of it (its edges too): it turns and the cursor moves; a single
   click does not make it jump. Right-click it: "Show Automation". Open PITCH MOD or AMP: its own POS comes by FADE's place.
3. FADE works as before (a click sets it) and now has "Show Automation" on right-click too.
4. The left column's Drag / Road / Seq and ORDER are wider; the folded lanes' arrows (right end) open them.
Then 12a's list.

## 2026-12-12a: what to check
CPU only; nothing looks different. Your Mac needs to be from 2011 or later (the Intel version now uses AVX).
1. Play the heavy chords that peaked at 70 % in Live's CPU meter, with movement on: the peaks should be clearly lower
   (here about a quarter less on average, and the worst buffers 48 % -> 30 % of their time).
2. Listen to a moving sound on a TIMBRE road and a filter envelope sweep: it should sound the same as 11c.
Then 11c's list (released, not yet checked).

## 2026-12-11c: what to check
1. DRIFT at 10 ct now detunes the whole note by one random amount (up to 10 cents up or down), new every note. Play
   the same note several times, or a chord against another track: the notes sit slightly apart in pitch. (11b gave
   each tone inside the note its own detune, which barely moved the note's pitch.)
Then 11b's list (11b was released but not yet checked).

## 2026-12-11b: what to check
The device is 50 px wider (870). Use a fresh copy of `Sshaper.amxd`.
1. TONE (mockup sequence_page_11b_v2): two columns, one slider a row with its name inside: TONE (HARMONIC, INHARM.,
   NOISE), FOLLOW (INHARM., NOISE; the anchor note at the end of FOLLOW's line opens its menu), MOVEMENT (DEPTH, SPEED,
   SYNC), VOICE (DRIFT, WIDTH), GAIN across the bottom. Click each slider, the right column first: the slider you
   click moves, never its neighbour. The EQ's FOLLOW is still on the FILTER page.
2. The lanes' left column: Drag / Road / Seq and ORDER work as before and are now Live controls (automatable). Each
   lane in Drag has its POS dial right of its Drag button, the same place on every lane; Road / Seq lanes have none.
   Right-click a POS dial: "Show Automation"; click it: its curve shows in the arrangement. Click a strip (its button
   or its line): it comes into focus and the column follows.
3. Switch pages and back, and hold a sweep (the show-case covers the middle): the column's controls hide and come
   back with the SEQUENCE page.
4. Seq / Road: a new road sits low, one row over the line; you can click and drag steps under and over it; only its
   bar, tag and two ends take it out.
5. The wheels have no round arrow. Press, drag out, then come back into the middle ring while still holding: the
   middle flashes and new candidates are dealt; drag out again to hear them. Letting go in the middle keeps nothing.
6. BLEND (sound wheel): press near the arc's left end: the new sound is simple (about 12 rolls); near its right end:
   rich (about 320); the middle about 60.
7. FILTER and AMP pages: the EQ and the four envelopes are wider; nothing overlaps or is cut off.

## 2026-12-11a: what to check
It also carries 10b (never released on its own): check 10b's list below too.
1. The TONE panel (mockup v3): HARM., INHARM. and NOISE rows with LEVEL (and FOLLOW for the last two), the anchor note
   in FOLLOW's caption (click it: the menu opens under it); DEPTH, SPEED, SYNC; DRIFT and WIDTH; GAIN at the side.
   Every slider clicks into automation. No TILT anywhere.
2. HARM. -12 dB: the whole harmonic layer, the fundamental too, goes 12 dB down; INHARM. and NOISE stay.
3. SYNC is live and global: with PITCH MOD and AMP points on the lines, move SYNC while a note holds: the tones move
   more together at once, on every point (no pull needed).
4. DRIFT at 10: each new note sounds slightly differently tuned inside (a few cents per tone); a held note stays put.
5. WIDTH at 100 %: the high tones spread left and right; one plain sine stays in the middle; at 0 % it is mono.
6. FILTER page: the HP dot at the EQ's left end; drag it right: the low end goes; double-click: off. SLOPE has an LP
   and an HP row (12 / 24 each).
7. Each lane in focus has a POS knob left of FADE (TIMBRE) / at the same place (PITCH MOD, AMP): drag it, the Drag
   cursor moves; drag on the strip, the knob follows; automate it (Timbre / Pitch Mod / Amp Position).
8. SOUND has no WHEEL | SWEEP switch any more: every press is a sweep.

## 2026-12-10b: what to check
1. MOVE now scales AMP like PITCH MOD: at 200 % the AMP pulses go twice as deep, at 50 % half, at 0 % none.
2. SPEED now scales AMP's rate too: at 2x a 1/8 pulse runs twice as fast (off the tempo grid unless SPEED is 1x).
3. SYNC on AMP: pull AMP at 1/8 on the highs and 1/2 on the lows, then raise SYNC and make a PITCH MOD or CALM pull
   (that is when SYNC is taken). The highs should pulse together at 1/8 and the lows together at 1/2; nothing slows
   to 1 bar.

## 2026-12-10a: what to check
1. Your case: build a sound, sweep AMP (or PITCH MOD) on a place, then BLEND or PRUNE that same place so its tones
   change. On the new TIMBRE point the tones now in that place should pulse (or wobble) the same, with as many tones as
   the pull moved (fewer only if the place has fewer). Go back to the earlier TIMBRE point: exactly as before.
2. Play the TIMBRE line through both points (Road or Seq): the movement should hand over smoothly, no jump.
3. CALM a place, then play an earlier TIMBRE point: that place is calm there too; other places keep moving.
4. Names: the MOVEMENT wheel's first arc reads PITCH MOD, and so does the middle lane under SEQUENCE.
5. An older set: it should open sounding as it did where its tones are there (each tone's movement becomes its own
   small pull). Save it again and reopen.
6. Anything slow: a commit or a drag on a long history should not hitch.

## 2026-12-09e: what to check
1. A fresh device: the AMP attack reads 1 ms.
2. GAIN goes up to +18 dB (0 dB still the default). An older set's GAIN should keep its value.

## 2026-12-09d: what to check
1. AMP attack at 0 ms: the note starts instantly, like Operator at 0 (it may click: your choice). The default stays
   5 ms, so a fresh device starts without a click. The FILTER envelope's attack can be 0 too.

## 2026-12-09c: what to check
1. The show-case: hold any sweep: the whole middle section (lines, sliders and the tabs row) should give way to the
   spectrum while you hold, and come back as it was (the same page) when you let go.
2. Attack: with the AMP attack at 0 a note should hit at once (about 3 ms; it took ~10-15 ms). Longer attacks as before.
   Listen for any click at the start of low notes.

## 2026-12-09b: what to check
1. The show-case: hold any sweep (SOUND in SWEEP, or MOVEMENT): the whole middle section should now show the spectrum
   while you hold, and go when you let go (in 09a it never appeared). Then everything in 09a's list below.

## 2026-12-09a: what to check
1. MOVEMENT wheel: move the mouse over WOBBLE or AMP without pressing: the arc lights, its small ticks get names
   (AMP 1 bar, 1/4, 1/16; WOBBLE .4 / .1 / .05 s), a dotted tick follows the mouse, and the panel header says what a
   press there gives ("-> amp ~1/8").
2. Press on AMP somewhere along the arc and hold: the wheel turns into the sweep view, the dot starts in its middle.
   Move round the middle ring to aim (low at the lower left, high at the lower right), then out: further out = deeper.
   Swing round either way: the band grows equally on both sides of where you aimed. Let go out there to keep it; let
   go in the middle ring: nothing. The speed is where you pressed (not snapped to the ticks).
3. AMP again on the same tones at another speed: they should now pulse in two rhythms at once (the second rate stacks).
   The same speed again: deeper.
4. WOBBLE the same way (the speed: how fast the pitch and level wander); CALM (no speed): the band's moving tones go
   steady, further out = stiller; one Undo takes a CALM back on both lines.
5. While you hold any sweep (SOUND in SWEEP too), the whole middle section shows the spectrum: what the pull does to
   each tone, the band, the step to do next. It goes when you let go. Check the TONE sliders, ANCHOR and the tabs
   still take clicks afterwards.
6. SOUND SWEEP: the wheel itself turns into the sweep view now (no circle round the press), the dot starts in the
   middle, swinging either way widens both sides. PRUNE: the band's dots dim smoothly as you go out (nearly gone at
   99 %), and so does the sound.
7. In the sweep view: the tones are dots on the ring (fading with their level), noise a soft smear on an inner track,
   ADD's candidates empty rings that fill in.
8. SEQUENCE page: MOVE now sits under MOVEMENT (MOVE, SPEED, SYNC); its automation and saved value are the same.
9. An older set opens and sounds as before.

## 2026-12-08d: what to check
1. SOUND wheel: hold a pull and slide along ADD, BLEND or PRUNE: the sound should glide, no jumps between places.
2. BLEND now aims like ADD (left low, right high) and keeps to SPREAD: with SPREAD small, only that range changes.
3. MOVEMENT AMP: each pull makes the slow loudness dips deeper (up to near silence after a few); half a pull is half
   as deep.
4. A fresh device (and Reset) starts as a plain sine.
5. Everything from 08c below (SWEEP, cuts, Road ORDER, envelopes) should still be there.

## 2026-12-08c: what to check
1. SWEEP (switch SOUND to SWEEP): press on ADD, BLEND or PRUNE and hold. Inside the small lit ring the start dot follows
   the mouse round and you hear a quiet thin slice there. Move out past the ring: the start locks; further out is
   stronger; swing round to widen the slice. Go back inside the ring to aim again. Let go inside the ring: nothing is kept.
2. A / D / S / R boxes: they should look neat again (box, frame and letter as before, the number in the theme's mono
   font, times in whole ms, the FILTER sustain "0.85"). Click one and type: what you type should show.
3. Envelopes: drag a release longer or shorter: the other envelopes and the rest of the shape no longer rescale. Time
   drags are steeper (0 to 100 ms in about 70 px); an attack box reaches 100 ms about a quarter of the way up.
4. Roads: the ORDER buttons now work on a Road. Up = first marker to last; down = last marker to first; random = each
   note starts from a random marker and travels on to the last.
5. AMP page: under HARMONIC, INHARMONIC and NOISE a LO and a HI cut. Drag or type a box (plain Hz; 20 and 20000 are off,
   the box is framed blue while its cut is on); click 12 or 24 for its slope. E.g. NOISE LO at 300: the noise loses its
   lows. They are in Live's parameter list (Noise Low Cut etc.) for automation.
6. CPU: play the same moving sound as with 08b and compare Live's CPU meter (it should be clearly lower).
7. An older set opens (its cuts start off).

## 2026-12-08b: what to check
1. A / D / S / R boxes: click one and type a number. The box should show only what you type, in place of the old value,
   until Enter (and check what clicking away does: commit or cancel). The values now show in Live's own format
   (e.g. "5.00 ms", the FILTER sustain as "0.85"). If the boxes show no value at all, tell me (the strip leaves their
   insides open for Live to draw in).
2. Envelopes: drag a point; the shape should fill most of the box and not rescale while you drag; short times move
   finely, long ones faster; Shift-drag on a point is 10x finer. Also try Shift-drag on an A / D / S / R box (that one
   is Live's own).
3. SPEED: right is faster (1.00x in the middle).
4. FILTER page: with EQ FOLLOW at 0 the EQ dots stay still while you play different notes. The grey lines should move
   with what you hear (the newest note, after the envelopes and the filter).
5. SEQUENCE: click MOVEMENT or AMP: it opens in its own place (TIMBRE stays on top, AMP at the bottom). FADE is the
   slider at the TIMBRE box's right wall.
6. Roads and Seq short roads: click a time tag, a list opens (1/32 .. 4 bars); click one. Hover a leg: it lights up
   white with a red x; click its bracket (not the tag) to delete it. Overlapping legs share the height evenly.
7. ANCHOR: click it, pick an octave, then a note. The anchor is no longer selected for automation by a click (it is
   still in Live's parameter list as Anchor).
8. SOUND: the WHEEL | SWEEP switch next to its title. In SWEEP press ADD, BLEND or PRUNE and keep holding: move out
   toward where the band starts, swing round to widen it, let go to keep it (let go in the middle: nothing). You
   should hear it while you hold. No SPREAD knob in SWEEP.
9. Margins: 5 px from the walls on every page; GAIN's word level with TONE.
10. An older set opens (its envelopes keep their saved values; its road times keep their meaning).

## 2026-12-08a: what to check
1. Three pages: SEQUENCE, FILTER, AMP (tabs at the top left). Undo and Reset sit over the TONE column.
2. SEQUENCE: three lines, TIMBRE, MOVEMENT and AMP. The one in focus is tall; click a slim strip under it to bring it
   up. Each line has Drag / Road / Seq and its own ORDER (up, down, shuffle). The bar under a road shifts it; its two
   ends stretch it. While you hold a wheel, a dashed ring waits at the end of the line it will add to.
3. MOVEMENT wheel: WOBBLE (as + before), AMP (tones' loudness slowly rises and falls: a point on the AMP line), CALM
   (steadies both, one Undo takes it back). The AMP DRIFT knob is gone.
4. TONE column: SPEED (how fast the movement turns) and SYNC are sliders now; GAIN is the tall slider at the right
   (bottom = off, up to +6 dB).
5. Automation: click any TONE slider, GAIN, ANCHOR, EQ FOLLOW or an A / D / S / R box: Live should select it (its
   name in the automation chooser), and dragging it should change it. Nothing of Live's own look should show.
6. FILTER page: the EQ draws the filter as a real low-pass (12 or 24 dB per octave, a bump with resonance), and it
   should sound like what is drawn. The FILTER envelope sits at the right with its A / D / S / R boxes under it.
7. AMP page: HARMONIC, INHARMONIC and NOISE each have a level envelope (flat at first), then the master AMP.
8. An older set opens (its two lines come back; the AMP line starts empty).

## 2026-12-07b: what to check
1. Play big chords (6-8 notes) of a rich sound and hold them: no crackle or pumping; levels are the same as 07a.
2. The device now reports 96 samples of latency (2 ms at 48 kHz): with Live's delay compensation on, Sshaper stays in
   time with other tracks.
3. Everything from 07a below.

## 2026-12-07a: what to check
1. MOVEMENT's new AMP DRIFT knob (bottom-left): with tones wobbling, turn it up and hold a note for a few bars: each
   moving tone gets quieter and louder again over 1/2 .. 4 bars, on its own timing (SYNC up: more together). 0 = 06b.
2. Everything from 06b below.

## 2026-12-06b: what to check
1. SPREAD (SOUND circle) and SYNC (MOVEMENT circle) are small knobs in each circle's bottom-right corner: drag them
   up / down. Their text no longer touches the arcs.
2. SOUND -: along the arc is where the removed tones sit (low, mids, high), like +.
3. MOVEMENT: + gives more tones a wobble (or a deeper one); the third arc (wavy icon) sets a speed, slow at the left,
   fast at the right, and the distance from the centre says how many moving tones take it; - calms tones. SYNC sets
   how much the tones move together; every movement pull moves toward it.
4. While you hold a circle, the slice you are in glows a little more the further you drag; the arcs' ends have small
   words (low / high, few / all, slow / fast).
5. SHAPE: the FILTER envelope starts as a rise and fall; its AMOUNT knob (top right of the FILTER well) sets how far it
   moves the filter (up = more, double-click = +3 oct). Envelope times go down to 0 ms.
6. LINES: the FOLLOW knobs show their % beside them; LINES / SHAPE sit centred in their tabs; dim lines between groups.
7. Everything from 06a below.

## 2026-12-06a: what to check
1. SOUND +: along the arc is where the new tones aim: left just above the note, middle the mids, right very high.
   There is no "anywhere" in the middle any more. The header reads "+ low", "+ mids" or "+ high".
2. SPREAD (the small dial in the SOUND circle's bottom-left corner): turn it down for tones close to the aim, up for
   tones spread wide around it. It starts at 1 octave. Turning it gives the next + pull fresh tones.
3. Everything from 05c below.

## 2026-12-05c: what to check
1. Keep pressing + on a held note: new tones keep sounding (the loudest 256 play), also after pruning.
2. Everything from 05b below.

## 2026-12-05b: what to check
1. SOUND +: along the arc is now where the new tones go: left low, middle anywhere (as before), right high. They
   still land at random around that place. The header reads "+ low", "+ wide" or "+ high". How much comes only from
   the distance from the centre. Moving back to a place while holding brings back the same tones.
2. Everything from 05a below.

## 2026-12-05a: what to check
1. Circles: along an arc now means how much you hear the sound change, not how many tones. The header's number is
   what the pull really takes. A full + should feel like a clear but not huge step.
2. The fundamental steps back on its own when harmonics 2..4 are strong (the missing fundamental).
3. Glue: MOVEMENT - up to half-way along its arc makes the tones move together (no tone stops yet); past half-way it
   calms tones as before. + and the wave loosen it a little.
4. Seq with Random: a chord's notes each get their own step.
5. Reset (was Reroll): one click shows "Again"; a second click within 0.4 s resets everything but the page (fresh
   lines, every parameter to its default, the lanes' roads and steps cleared). Undo right after brings it all back.
6. Double-click a lane to clear its road or steps, then Undo: they come back.
7. The re-deal arrow wraps almost all the way round and flashes when clicked.
8. LINES page: FOLLOW (Inh, Noise, anchor) now sits in the TONE column; the tabs are boxes.
9. SHAPE page (was EQ): EQ FOLLOW dial and SLOPE 12 / 24 on the left; a third bump; alt-drag a bump up / down for its
   width (Q); the filter starts at 15 kHz at A2 (double-click F: back there).
10. An old set opens with its lines; its movement points start at 0 together.

## 2026-12-04f: what to check
1. CPU: play 4, then 8 notes of a rich, wobbling sound and watch Live's CPU meter (it was 70 % for 4 notes).
2. Lines (mockup v09): the line sits at the bottom of each lane, the time tags in 3 rows above it. Stretch now
   goes as far as the line's history allows (until the rightmost mark or step reaches the last commit).
3. TONE: the fourth dial is MOVE (0 .. 200 %): 0 = no wobble at all, 100 % = as before, 200 % = twice as deep.
4. Reroll and Undo sit right above the TONE column.
5. EQ page envelopes (FILTER and AMP, Operator-style): drag the squares (initial, peak, sustain, end) sideways for
   time and up / down for level; drag a diamond up / down to bend its segment; double-click a diamond = even.
   AMP initial can start above silence; an AMP end above silence fades out over 30 ms.
6. Everything from 04e below.

## 2026-12-04e: what to check
1. Seq: a press anywhere in a lane, top to bottom, picks up the drawing (the nearest commit). Double-click anywhere
   in the lane (not on a time tag) clears all its steps.
2. EQ page: the picture is pinned to the note. Play other notes: the curve, the handles and the dots stay put, the
   Hz labels underneath slide. Every handle is on screen (an open filter sits at the right edge).
3. Everything from 04d below.

## 2026-12-04d (mockup v08): what to check
1. Pages: LINES and EQ in the header switch the middle section; the circles stay on both sides.
2. Two lines: the sound circle adds points to TIMBRE, the movement circle to MOVEMENT. Each line has its own
   Drag / Road / Seq; in Seq a new note steps both lines. Shift (one commit a click) and stretch (1/2 .. 2x).
3. Movement: + starts tones wobbling (each tone its own wobble), the wave gives picked tones a new wobble, - calms
   them. Swells are slow (1/2 .. 4 bars). Header right of the movement circle: how many tones wobble.
4. TONE (LINES page): Inh, Noise, Tilt, Stretch. The new tilt takes the high end first: at -3 dB/oct only above
   about the 38th harmonic, at -6 above the 11th, at -12 from the fundamental (numbers picked to try: say if it
   should bite sooner or later).
5. EQ page: drag L, 1, 2, H (position and gain) and F (the filter; up / down = resonance); double-click resets.
   The curve slides with the note you play. FOLLOW: Inh and Noise 5 .. 100 %, the anchor box (drag up / down,
   double-click = A2). FILTER and AMP envelopes: drag the points.
6. Saving: build two lines, a road and some steps, save the set, close and reopen it: everything should be back
   (the Max window prints "the saved memory lines are back").

## Known gaps in this build
- Saving and page switching are new here: if either fails, the Max window text helps.
