# Timbre building blocks: rules as of 2026-12-02 (test note now A2, 110 Hz)

Listening-test page: `index.html` here (artifact "Five random timbres"). **Agreed** = settled with Martynas.
**Placeholder** = picked by Claude to make the test run; undecided.

## Every block
- Agreed: every block has an amplitude; sounds are built sine by sine, not from a waveform.
- Agreed: roll order is random and interleaved across all layers; each roll sees the state left by earlier rolls.
- Agreed: per-layer tension. Each roll adds tension in proportion to the power it adds, and high tension makes big
  additions less likely but never impossible. Quiet rolls ease it, but only down to a floor that rises ever more
  slowly toward a ceiling it never reaches.
  - Placeholder numbers: +10 x added power (fundamental power = 1), -0.05 per roll, floor = 2 x (1 - e^(-S/0.3)),
    S = the layer's accumulated power.
- Placeholder: a level is rolled as a depth below its ceiling, with odds rising with depth as depth^(1+T).

## Harmonic layer
- Agreed: the fundamental is always present and dominates. Hard line: no other sine reaches its level. Dominance
  pushback is the same for every slot.
- Agreed: slots sit at integer ratios. A slot holds zero or more sines, never two on the same cent. Offset ±20 cents.
  Beat guard: sines in one slot are at most 6 Hz apart (max gap in cents ≈ 1731 x 6 / slot Hz, capped by the ±20 range).
- Test counts: 9-45 sines (tripled from 3-15). Placeholders: slots 2-16, whole-cent offsets, levels 0 to -60 dB.
- Test control: harmonic tilt, top-down. Strength t (0-100%) slides a pivot P = 16^(1-t) from the top slot down to
  the fundamental, and slots above P are cut by t x 12 dB per octave above it. At 25%: only slot 16 dips (-3 dB); 50%: slot
  8 -6, 16 -12; 100%: slot 2 -12 ... slot 16 -48. Rejected: a fixed dB/oct from slot 1 (too hard on every harmonic).

## Inharmonic layer
- Agreed: slots at n^s x the note (n = 2, 3, ...), with one s per sound for now (s will later evolve). Sines fill
  the slots with the same rules as harmonic sines (offset, same-cent, beat guard).
- Agreed: the ceiling follows the harmonic layer's current total level: a louder harmonic layer *allows* louder
  inharmonics but doesn't require them.
- Test counts: 30-90 sines. Placeholders: s uniform in 0.7-0.9 or 1.1-2.2; slots up to 20 kHz; slots within 40 cents
  of a whole-number ratio are skipped; the ceiling is 24 dB below the harmonic total, with a 48 dB span below it;
  rolls that find no room are dropped.

## Noise layer
- Agreed: noise bands are centred on harmonic slots only (1-16), ±20 cent offset. The width guard is
  max width ≈ 25 + 0.108 x centre Hz, capped at 1,000 Hz, with 24 dB/oct edges.
- Agreed: the noise layer was too loud ("chordy"). Placeholder: levels roll from -12 to -72 dB.
- Test counts: 9-30 bands.

## Groups (movement)
- Agreed: each sound has 1-7 groups. Any block, the fundamental included, may join a group, but none has to.
- Agreed: one job per group, either pitch movement or amplitude movement.
- **Agreed (settled 18:24): pitch groups move ±15 to 40 cents (rolled per group). The motion is a smooth random curve
  that changes direction every 0.05 to 0.4 s. All members get the same cents.** A depth slider goes up to 200%.
- **Agreed (12-03): amplitude groups swing ±3 to 12 dB (rolled per group), symmetric in dB.** Same smooth random
  curve and speeds as the pitch groups. A global amplitude-movement slider scales it, like the pitch depth slider.
- Placeholders: an ungrouped chance of 1/2; pitch vs amplitude job 50/50.
- Rejected: ±1-3 dB / ±2-5 cents / turns every 1-6 s (too conservative); ±3-9 dB level swings (too loud).

## Play modes
- **Agreed (12-03): three ways to play the map.**
  1. **Drag:** the user picks a point and drags it by hand, and the sound follows its position live.
  2. **Road:** drawn, connected points, along which a held note travels (see "Roads" below).
  3. **Sequence:** the user picks points and gives them an order. Each new note advances one step: the first note
     plays on step 1, the next on step 2, and so on through however many steps there are. A step is either a single
     point or a short road (one point to another, travelled during that note). The order menu offers up, down and
     random. This is sequence logic, not an arpeggiator.

## Roads (blending between spots)
- **Agreed (12-03): road layout.** The user places points on the map, and connections link them. A held (sustained)
  note travels along the connections, point to point. Each connection has its own selectable travel time, which is
  how long the sound takes to get from one point to the next. For now the times are tempo-synced only: 1/16, 1/8,
  1/4, 1/2, 1 bar, 2 bars. Free times in seconds are out of scope for now.
- Agreed (2026-12-02 21:09): **inharmonic layer = fade.** Inharmonic sines are not paired across spots. Each spot's
  sines stay at their own frequencies (their own s), and along the road one spot's fade out while the next spot's
  fade in.
  Agreed (21:12, approved by ear 12-03): the fade is equal-power (cos/sin, no mid-road dip) and staggered, so each
  sine fades over its own part of the road. Agreed (12-03): the fade length is a user parameter, "Inharmonic fade length": each sine's fade
  takes this share of the road segment (0-100%, default 40%; 0% is allowed on purpose, for creative use: no minimum), starting at a random point within the segment.
  Rejected: a plain linear crossfade (about 3 dB dip mid-road). Rejected: glide (pairing slot n across spots and gliding s, which made high inharmonics swoop across kHz).
- **Agreed (12-03): global movement groups, two kinds.** Pitch groups move their members' pitch only and amplitude
  groups move their level only, one job per group. A group exists across the whole map and has one fixed random curve.
  Each spot sets, per group, which blocks follow it (strength 0-1 each), its range (cents for pitch, dB for
  amplitude) and its speed. Along a road, members' strengths, the range and the speed glide between spots. The curve
  advances at the blended speed, so speed changes glide instead of jumping. A block in the group at both spots keeps
  following; others ease in or out by their strength. Ranges and speeds as in "Groups (movement)" above.
- Placeholders (demo renderer `road-demo-src/`): 2 pitch + 2 amplitude groups; member strength 0.3-1; a block is
  ungrouped with chance 1/2; speed glides on a log scale. Harmonic and noise blocks are paired within a slot by their
  order in cents. Paired blocks glide their level (in dB), cents and noise width. A harmonic or noise block at only one
  spot fades, with amplitude linear in road position.

## Shaping circle and memory (from 2026-12-03, new design: not the old genome map)
- Agreed (Martynas, 12-03): start from a starting sound, then shape it on a circle. For the first prototype the
  starting sound is a simple rolled timbre with few elements (replaces "just the fundamental sine", same day).
- Agreed (12-03): there is no 2D map. Every commit (release) adds a point to a 1D line, the **memory line**, in
  commit order, and everything plays from that line. This replaces "the map" in Play modes and Roads above.
  - Agreed (12-03): drag scrubs along the line; a road travels between markers on the line (same travel times and
    blending rules); a sequence steps through chosen places or short stretches of the line. Martynas places the
    sequence steps and road markers on the line himself.
- Agreed (12-03, prototype answers): a commit made from an earlier place on the line goes at the end of the line;
  commits are evenly spaced on the line; undo removes the last point.
- Agreed (12-03): the device plays chords (polyphonic MIDI).
- Agreed (12-03): one add may add elements to any layers (harmonic, inharmonic, noise), not just one layer.
- Agreed (12-03): the first prototype is built straight as a Max for Live device.
- Agreed (12-03): after a commit, every arc's selection re-rolls (a fresh deal on both circles).
- Agreed (12-03): undo steps back through commits.
- Agreed (12-03): notes are played by MIDI input; the sound follows the played pitch (slots scale with the note).
- Agreed: the circle has three arcs (thirds): **prune**, **add** and **blend onto a newly rolled timbre**. All three
  work the same way: a random set of elements is picked, and along the arc, left to right, runs from a few elements
  to a lot of elements.
  - Agreed (12-03): the distance from the centre is the strength (how far the change is applied: pruned blocks
    fade down, added or blended blocks fade up). Placeholder: releasing keeps what is heard.
  - Blend: the "few" end is the rolled timbre's first few rolls, the "lot" end is all of it, blended by the road
    rules (harmonic and noise glide, inharmonic fade).
- Agreed (12-03): movement gets its own circle, with three arcs that work like the sound circle (left to right = a
  few to a lot, distance from the centre = strength):
  - **prune**: blocks leave movement groups;
  - **add**: blocks join groups, or a new group starts;
  - **change**: existing groups roll a new range and speed, and move toward them by the strength (e.g. a pitch group
    at +-15 cents turning every 0.4 s becomes +-35 cents turning every 0.1 s).
  Rejected: a blend arc on the movement circle (a blend on the sound circle already brings the rolled timbre's groups).
- Note: the block counts in the sections above (9-45 harmonic, 30-90 inharmonic, 9-30 noise) were hand-picked for
  testing, not real ranges.

### Round 2 (agreed 12-03, after the first Live test: "came out conservative")
- Sound add: the far end adds a lot more (15 to 60 new blocks a deal, about 35-40 on average). Loudness ranges stay
  as they are; the "each roll quieter than the last" (tension) step is removed for add: every added block's level is
  rolled fresh in its layer's range.
- Blend: the rolled timbre is much more complex at the far end (60 to 160 rolls, about 90 blocks once the slots fill;
  hand-picked).
- Movement add: every new group moves both pitch and amplitude; pitch movement is +-20 to 100 cents (was 15-40);
  about half the + items start new groups; a block picked into a group is taken out of its old group (not protected).
- Safe centre on both circles: a visible ring of 15 % of the radius; letting go inside it commits nothing. Strength
  counts from the ring's edge outward.
- Buttons: a re-deal on each circle (deals that circle again, no commit); Reroll = a new seed without a commit: the
  line starts over from the new seed (an Undo straight after brings the old line back).
- TONE knobs: harmonic layer volume, noise volume, harmonic tilt (the fundamental is never moved).
- Road: legs that go back over each other get their time tags stacked, never on top of each other.

### Round 3 (agreed 12-03, after the Live test of 03c)
- The first TONE dial is the inharmonic layer's level (not the harmonics'); Tilt stays on the harmonics.
- Strength is squared before it is applied (10 % of the way out -> -40 dB, 50 % -> -12 dB, full stays full), on
  every arc of both circles.
- Seq: clicking a short road's line takes it out.
- Harmonic and noise slots go up to 128 (was 16), picked evenly per octave; slots above hearing are skipped when
  played.
- Road and short-road times: press and hold a tag, a list of times opens, let go on the one you want.
- Agreed (12-04): movement keeps growing with use. Room for 48 groups (was 12). Crowding = groups / 48. A movement
  + item starts a new group with chance 50 % x (1 - crowding); a block it pulls into an existing group widens that
  group: pitch and level ranges x (1 + 0.3 x crowding), turns x (1 - 0.2 x crowding). Ceilings: +-600 cents, +-24 dB,
  fastest turn 0.02 s. Prune frees room (empty groups go); the change arc rolls normal ranges again.

- Agreed (12-04): the fundamental ducks under a rich sound. Each voice measures the rest (every block but the
  fundamental, after the knobs and movement) against the fundamental; from -20 dB up the fundamental goes down 1 dB
  per 2 dB, at most 12 dB, gliding over ~50 ms. The dominance hard line changes: other sines are capped 1 dB under the
  fundamental's undimmed level, so a strong partial may pass a ducked fundamental. (Numbers proposed by Claude,
  "let's test it".)

### Later (not in the first prototype)
ADSR envelope; simple filter and filter envelope; movement depth; amplitude movement depth; a user control for how
complex the starting roll is; an EQ that follows pitch (user, 12-03); controls for how much the noise layer and the
inharmonic layer follow the played note (user, 12-04); stretching or compressing the harmonic series selectively
(changing the ratios as a whole, or a curve for how they are placed; not settled yet; user, 12-04); controls to shift
the placed sequence and road (markers, steps) left or right along the line, and maybe to stretch or compress them
(user, 12-04).

### Agreed for the next (bigger) build, not built yet (12-04)
- Movement without groups: every sine and noise band has its own wobble (pitch, level, its own speed), starting
  still. Along an arc = how many of the deal's picks (one .. all); strength (squared) = how much: + adds a rolled
  wobble (pitch +-20..100 cents, level +-3..12 dB) x strength, on top of any wobble already there, up to +-600 cents
  and +-24 dB; the wave gives picks a new speed; - calms picks (full strength = still). Replaces groups and crowding.
  The user will ask for a mockup and add controls bit by bit before this build.
- Scope picked by the user (12-04): the movement line (movement on its own memory line), the line shift and
  stretch controls for placed Seq and Road, how strongly the inharmonic layer follows the note, how strongly the
  noise layer follows the note; more may be added from the Later list. No mockup or build until the user asks.
- Added to the scope (12-04): stretching or compressing the harmonic series as a whole (to test how it feels); the
  EQ that follows pitch, with the filter and its envelope worked into it.
- Agreed (12-04): the EQ is a curve that sets each sine's and noise band's volume by its pitch, measured from the
  played note (follows the note fully for now): low shelf, two bumps, high shelf, plus the filter as one more handle
  (cutoff + optional resonance bump). The filter envelope moves only the cutoff, per note (start point, attack,
  decay to a held point, release).
- Answers (12-04): saving everything in the Live set, yes. Each line (timbre and movement) has its own
  Drag/Road/Seq mode, and Seq steps both lines. Wobbles get slow swells (1/2 to 4 bars), to try. Shift moves the
  placed marks by one commit per click; stretch scales around the leftmost mark (1/2 to 2x, snapping). Device width
  and a volume ADSR: the user will judge them in the mockup. Follow strength for the inharmonic and noise layers runs
  5 % .. 100 % (never 0); at less than full follow the layer leans toward an anchor note picked with a selector
  (default A2, 110 Hz). Harmonic stretch: one dial, about +-2 semitones at the 8th harmonic, noise follows (agreed).
- Layout feedback on mockup v06 (12-04): two pages in one middle section, the circles stay on both sides. Page LINES:
  the two lines get the full height, TONE sits on the right inside it, Order/Reroll/Undo move to the header, inharm
  fade sits under the timbre line's controls. Page EQ: the curve, FOLLOW and the envelopes (FILTER, AMP; not
  "volume") together. Mockup v07 shows this.
- Tilt (user, 12-04): still too conservative and touches the low end too early; it should take away the high end
  first and only reach lower partials when turned further. Numbers to be proposed before the build.
- Mockup v07 change (user, 12-04): ORDER and the status text ("held note ...") swap places in the LINES header.
Extra lines: a 2nd and maybe a 3rd memory line, each built separately, combined into a 2D or 3D map to play on.
- Mockup v08 approved and built as 2026-12-04d (user, 12-04: "Ok, build it"). Tilt numbers picked for this build
  (HAND-PICKED, to try by ear): the dial runs -12 .. +6 dB/oct; the slope starts at a corner that comes down from
  the 128th harmonic (7 octaves up) toward the fundamental as the dial is turned: at -3 dB/oct only above about the
  38th harmonic, at -6 above about the 11th, at -12 from the fundamental. Boost the same way up to +6.
- Next build (user, 12-04, after 04e; not built yet): no stretch for now; a global movement amount instead (one
  dial scaling every tone's wobble). Read as: the TONE column's STRETCH dial becomes MOVE AMOUNT and harmonic
  stretch goes back to the Later list (asked the user whether he meant the lines' stretch boxes instead).
- Mockup v09 (lines only, 12-04): the line sits at the bottom of each lane, 3 tag rows above; waiting for the user.
- Confirmed (user, 12-04): "stretch" meant the harmonic STRETCH dial; the lines' stretch boxes stay. Mockup v09
  (line at the bottom of each lane, 3 tag rows) approved; next build, not built yet.
- Next build (user, 12-04): the lines' stretch maximum follows the line's length, not a fixed 2x: the most a road or
  sequence can stretch is until its rightmost mark or step reaches the last commit (stretching around the leftmost,
  as now). The minimum stays 1/2x.
- Notes (user, 12-04, not built): Reroll and Undo should line up with the TONE column below them (now lopsided).
  The user likes Ableton Operator's envelope design (every node sets a time and a level: initial, peak, sustain,
  end; diamonds between nodes bend each segment); to be discussed before any mockup.
- Note (user, 12-04): the AMP envelope gets the same Operator-style design as the filter envelope.
- Built as 2026-12-04f (user, 12-04: "I want them in this one"): mockup v09 lines; the lines' stretch maximum from
  the line's length (quarters to 2x, halves to 4x, then whole steps); MOVE AMOUNT (0 .. 200 %, default 100 %,
  HAND-PICKED range) replaces the harmonic STRETCH dial; harmonic stretch is on the Later list; Reroll and Undo
  under the TONE column; Operator-style FILTER and AMP envelopes (nodes initial, peak, sustain, end, each a time and
  a level; a diamond in each segment bends it, -1 .. 1, 0 = the even S shape; an AMP end above silence fades out
  over 30 ms, HAND-PICKED). No envelope mockup (user's call).
- CPU work in 04f (user, 12-04: ideas 1, 2, 4, 5): wobble numbers stored per tone; nothing recomputed while a note
  and its settings stand still; tones more than 100 dB under the voice's loudest are skipped (measured: the whole
  render differs from the unskipped one by -91 dB rms, -87 dB peak; inaudible); several tones computed per step.
  Bench (heaviest sound, 256 sines + 48 noise bands a note, same machine): 4 notes wobbling 19.4 -> 14.6 %, 8 notes
  wobbling 42 -> 30 %, 4 notes still 12.2 -> 3.9 %, 8 notes still 23.7 -> 7.3 % of one core.
- Feedback on 04f (user, 12-04; proposals sent, nothing agreed or built yet): the re-deal arrow should show a press
  and wrap almost fully round; a 24 / 48 dB filter slope switch (it is 12 dB/oct now); the fundamental dominates too
  much before the sound gets busy (proposed: per-commit fundamental level 0 .. -9 dB, ducking from -30 dB); the
  Inh / Noise follow belong on the LINES page, and the EQ page gets an EQ follow strength; alt-drag a bump for its Q,
  3 bumps (double-click to add a dot: maybe later); Undo should bring back a lane cleared by double-click (bug).
- Agreed for the next build (user, 12-05: "ok, add this to the next build"; not built): glue inside the movement
  layer, no new knob. Every movement point stores a "together" amount (0 .. ~70 %, HAND-PICKED cap): that share of
  each tone's motion comes from one motion all tones share (the same small pitch drift and the same swell); each tone
  keeps its own wobble on top. "+" and the wave lower it a little; "-" first raises it, then calms as now. MOVE scales
  both. A new line starts at 0 together (sounds as now). Saturation: not here (a separate patch, user).
- Next build list (user, 12-05; not built): in Seq with Random order every note of a chord rolls its own step (Up /
  Down: a chord stays one step); the LINES / EQ tabs get an outline like the Order buttons (the open one filled).
  Not now: velocity to brightness (user: leave it); high tones fading sooner (user: the filter envelope does it).
- Next build list approved (user, 12-05: "yes to all"; not built): re-deal arrow press flash and ~330 deg wrap; filter
  slope switch (48 in question: proposed 12 / 24 only); fundamental level per commit 0 .. -9 dB and ducking from
  -30 dB; Inh / Noise follow and the anchor to the LINES page plus an EQ FOLLOW dial on the EQ page (mockup first:
  the user worries the LINES page gets crowded); alt-drag a bump for its Q and a third bump; Undo restores a lane
  cleared by double-click.
- Next build list (user, 12-05; not built): Reroll also resets the EQ (proposed: L / 1 / 2 / 3 / H flat at their
  default places and Q, the filter back to its default and resonance 0; envelopes, TONE, FOLLOW and MOVE kept; Undo
  right after brings them back with the old lines; waiting for the user's yes on that scope); the filter's default
  about 15 kHz instead of open (proposed: 7.1 octaves over the note = 15 kHz at A2).
- Agreed (user, 12-05; not built): the filter's default is 15 kHz at A2 and follows the note. Reroll becomes RESET and
  resets everything: fresh memory lines plus every parameter back to its default (EQ, filter, slope, envelopes, TONE,
  FOLLOW, MOVE, line modes, Order; only the open page stays). It needs a double-click within ~400 ms (HAND-PICKED);
  a single click only shows "click again". Undo right after brings everything back.
- Agreed for the next build (user, 12-05, after the hearing demos): the missing fundamental: the fundamental steps
  back by what harmonics 2..4 already imply (demo: up to 12 dB, 0.9 dB per dB above -16 dB; HAND-PICKED there).
  Proposed (waiting for the user): it replaces the earlier fundamental tweaks (per-commit level, ducking from -30).
  The other hearing ideas (roughness, masking, equal loudness, onset phase) are not taken now.
- Agreed (user, 12-05): the missing fundamental replaces the two earlier fundamental tweaks (per-commit level 0..-9 dB,
  ducking from -30 dB): both dropped. The user is rethinking how a sound is built (the circle: maybe the arc's
  left-right should be where on the spectrum, maybe it is not a wheel at all); proposals sent, nothing agreed.
- Agreed for the next build (user, 12-05, on the "how the ear hears a spectrum" doc): an arc's strength sets how much
  audible change a commit makes, not how many elements it rolls; the roll keeps adding until it reaches that amount,
  weighted the way the ear hears (resolved low harmonics count far more than high ones; band-level change per ERB).
  Not taken: arcs placed on the ear's band scale ("too precise"; the aim is fun, functional, creative).
- Built as 2026-12-05a (user, 12-05: "okay" to the list): strength as audible change (an arc's along is how much the
  ear hears change, measured on 42 ERB bands with Zwicker's 0.23 exponent; the add deal rolls until EAR_TOP = 1.7,
  measured as the median change of an old add deal; at most 400 rolls, HAND-PICKED; the header's K is the brain's own,
  read in 1 % steps, HAND-PICKED); the missing fundamental (harmonics 2..4 at r dB against the fundamental step it back
  (r + 16) * 0.9 dB, at most 12, gliding 50 ms; replaces 04b's ducking); glue (together 0 .. 0.7 per movement point;
  + and the wave lower it by up to 0.15, HAND-PICKED; - raises it to 0.7 over the first half of its arc and calms
  tones only over the second half; the shared motion turns once per 0.14 s with a 1-bar swell, both HAND-PICKED);
  Random order: every chord note its own step; filter slope 12 / 24 dB; filter default 15 kHz at A2; EQ: a third bump
  (flat at 5 octaves, HAND-PICKED), alt-drag a bump up / down for its Q (0.3 .. 6, HAND-PICKED; 30 px doubles it),
  EQ FOLLOW 0 .. 100 % (default 100); the second page is SHAPE (EQ FOLLOW and SLOPE in its left column); FOLLOW
  (Inh, Noise, anchor) in the TONE column (110 wide, the lines 400); outlined LINES / SHAPE tabs; the re-deal arrow
  wraps -52 .. 262 deg and flashes 150 ms; Reroll is Reset (double-click inside 400 ms, HAND-PICKED; a first click
  shows "Again"; every parameter but the page to its default, both lanes' roads and steps cleared; Undo right after
  brings it all back); Undo brings back a lane cleared by a double-click.
- Built as 2026-12-05b (user, 12-05: "just build it for me to try"): along the sound circle's + arc is where in the
  spectrum the new tones lean, not how many: left low (aiming 0.5 octaves over the note), the middle anywhere (as
  before), right high (6 octaves); loose, a Gaussian 1.5 octaves wide, the tones still land at random around it; the
  lean is read in 5 % steps, each place its own deal (all four numbers HAND-PICKED). A + pull takes its whole deal
  (EAR_TOP of audible change); the distance from the centre alone says how much. The header reads "+ low / wide /
  high". Blend, prune and the movement arcs are unchanged. Demos for design changes are skipped (user: build it).
- Fixed in 2026-12-05c (user, 12-06: "at some point it stopped adding", pruning did not help): a voice plays at most
  256 sines and 48 noise bands; it now plays the loudest ones (by their own level), and a tone that finds no free
  oscillator is tried again every block. Until 05c it gave oscillators first come, first served in id order (new tones
  last), and a held note stopped looking once nothing else moved, so on a big sound new tones never sounded. 05b made
  it show quickly (each + takes its whole deal: up to ~100-280 tones on a busy sound).
- Built as 2026-12-06a (user, 12-06: "aiming for low really aims for lower, mid for mids, highs for highs ... a
  little knob that governs how spread the selection is"; chose "SPREAD in SOUND corner"): the sound + arc is a sliding
  aim, 0.5 octaves over the note at the left end, the mids in the middle (3.5 octaves, about the 11th harmonic), 6.5
  octaves at the right end; no share lands anywhere. A roll is kept with a Gaussian chance around the aim, as wide as
  the SPREAD dial (0.3 .. 4 octaves, starts at 1; all HAND-PICKED), which sits in the bottom-left corner of the SOUND
  circle's well. The header reads "+ low / mids / high".
- Next build fix (user, 12-06, screenshot): the SPREAD dial is hidden behind the SOUND circle (a Live dial over a C++
  display) and its label runs over the circle's arc. Fix: the circle draws the SPREAD knob itself (dragged like the
  EQ's handles, a hidden Live parameter), and the knob and label move clear of the arcs, checked by the draw test.
- Next build note (user, 12-06: "the prune, can we make it work the same way as the add?"; not built): the sound -
  arc works like the + arc: along it is where in the spectrum the tones taken away sit (left low, middle the mids,
  right high), SPREAD sets how far around that place, and the distance from the centre alone says how much.
- Next build note (user, 12-06; not built): the FILTER envelope like Operator's: by default it is not a flat line, and
  it gets an amount knob (how far the envelope moves the cutoff).
- Next build (user, 12-06: "Sync is good, needs added"; not built): a SYNC dial in the MOVEMENT circle's corner
  (drawn by the circle itself, like SPREAD) replaces glue on the - arc: scattered (0) .. in step (TOGETHER_MAX); each
  movement pull moves the new point's glue toward it, the reach saying how far. - then only calms tones, and + and the
  wave no longer lower glue. Low / mid / high aiming on the MOVEMENT circle is dropped (user: "it'd make a mess").
- Kept (user, 12-06: "thats good about the groups. keep it that way"): one wobble per tone, no groups; + on a tone that
  already wobbles deepens it.
- Next build (user, 12-06: "yes, fast is right, slow is left"; not built): the MOVEMENT circle's third arc (the wavy
  icon, bottom right) picks a speed along it, slow at the left end, fast at the right; the drag distance from the
  centre says how many of the moving tones take it. (Say "the speed arc" or "the third arc" to the user, not "wave".)
- Deferred (user, 12-06: "only keep the ones I can hear ... but if you say youd leave it for now, leave it for now"):
  trimming saved tones. If it is ever built: keep only the tones that can be heard, plus any that add to a heard
  beating against a tone in the same pocket.
- The MOVEMENT circle in the next build, as told to the user (12-06): + along = how many tones (by loudness) get a
  wobble (a still tone starts moving, a moving one moves deeper), drag = how deep; third arc along = speed, slow ..
  fast, drag = how many moving tones take it; - along = how many moving tones calm, drag = how far toward still (no
  glue half any more); SYNC is its own dial.
- Next build fix (user, 12-06, screenshot): in the TONE column's FOLLOW part, the Inh / Noise follow percentages sit
  under the two dials and are hidden. Fix: values clear of the dials (checked against the dial boxes in the draw test),
  labelled like the TONE rows (name and value beside each dial). Shown in the next mockup first.
- For the next mockup (user, 12-06: "think of control relatability, how to semi-detach them from other groups (nothing
  extreme, maybe a dim line or something, for readability)"): related controls grouped, groups lightly set apart by
  dim divider lines or spacing.
- Next build fix (user, 12-06, screenshot): the LINES / SHAPE tab labels sit low and right of centre in their buttons
  (checked in sshaper.header.js: the boxes line up with ORDER / Reset / Undo at y 9..21; the tab text's baseline is
  1 px lower than every other button's, 18.6 vs 17.6, and nudged 0.6 px right; the title's accent bar, 11..21, sits
  1 px under the buttons' centre). Fix: baseline 17.6 like the other buttons, no nudge, the bar at 10..20.
- Next build (user, 12-06: "why does the attack on the ADSR doesnt let me start at 0ms? change that"; not built): the
  envelope time dials go down to 0 ms. Until now they started at 3 ms because RULEBOOK asks every fade to last at
  least 3 ms (no clicks). At 0 the dial reads 0 ms and the engine keeps that 3 ms floor inside (ENV_MIN_S), so it
  still does not click; to the ear 3 ms is an instant start.
- Next build (user, 12-06; mockup v11): while a circle is held, the held arc's slice (between its two divider lines,
  from the safe ring to the arc) lights up softly in the accent colour, more the further the drag (opacity 4 % .. 18 %,
  HAND-PICKED). Mockup v11 also moves SPREAD to the SOUND circle's bottom-right, placed exactly like SYNC (user).
- Built as 2026-12-06b (user, 12-06: "ok, good, go build", mockup v11): every 06a/06b next-build item above. SPREAD and
  SYNC are drawn by the circles (bottom-right of each well; drag up / down); the sound - arc aims like + (whole deal,
  SPREAD wide); the movement third arc picks the speed (left TURN_HI 0.4 s .. right TURN_LO 0.05 s a turn, the reach
  says how many moving tones take it); - only calms (along: how many, reach: how far); SYNC (0 .. 70 %, starts 0) is
  where every movement pull moves the glue, by its strength. The FILTER envelope's levels are 0 .. 1 of its AMOUNT
  (-6 .. +6 oct, starts +3; starts as 0, peak 1, sustain 0.4, end 0); envelope times from 0 ms (the engine still fades
  over 3 ms). FOLLOW knobs drawn by the TONE view, values beside them; LINES / SHAPE centred; dim group lines; the held
  slice glows 4 .. 18 %. HAND-PICKED: the AMOUNT range and start, the envelope's start shape, the glow, the knobs' drag
  rates (SPREAD doubles per 40 px, SYNC 0.5 % a px, AMOUNT 0.1 oct a px, FOLLOW 1 % a px).
- Built as 2026-12-07a (user, 12-07: "there isnt enough over time tone amplitude movement"; chose a knob over a fourth
  slice, named "amp drift"; mockup v12): AMP DRIFT, the MOVEMENT circle's second knob (bottom-left): each moving
  tone's loudness dips by up to that much while its slow swell is low (1/2 .. 4 bars), so tones bloom and fade over
  bars, each on its own timing; SYNC shares the note's swell like it shares the motion. 0 .. 24 dB, starts 12
  (HAND-PICKED). The slowest cycle a tone has: its swell, 4 bars; the wobble itself turns every 0.05 .. 0.4 s.
- Dropped (user, 12-07): a speed spread on the third arc (SYNC covers it).
- UI choices for the next mockup (user, 12-07, from the UI-only explore page `mockup/explore/ui5.html`): (1) words on
  every arc (ADD, BLEND, PRUNE / WOBBLE, AMP, CALM), a read-out tag by the puck while pulling, and a dashed ghost point
  where the pull lands; (4) shift and stretch as handles on the line itself (drag the bar under the marks to shift,
  its end to stretch), but the point numbers under the lines go, to save height; (4) TONE and FOLLOW knobs become
  value sliders with full words on them, and Undo / Reset get small icons (↶ / ⟲). Open: the wheel icons (options
  in `mockup/explore/wheel_icons.html`; the + on MOVEMENT does not read as movement).
- Wheel icons (user, 12-07): theme B, "a picture of the result" (`mockup/explore/wheel_themes.html`, row B):
  ADD = more bars, PRUNE = fewer bars, BLEND = bars each with a dot where it was (each tone moves to a new height,
  option 2 in `mockup/explore/wheel_blend.html`); WOBBLE = a wave, CALM = a still line, AMP = rising and falling bars.
  Each with its word under it. Rejected: + / − / ∞ signs, scissors, a mixed set ("scattered, not one theme").
- Next build, as mockup v14 (user, 12-07: "show me the mockup for a decided new build"): the v13 AMP arc and AMP line
  (SPEED on a knob), the theme-B wheel icons with words, the read-out tag by the puck, the ghost point, shift / stretch
  as the bar and end handle under each line (no point numbers), Drag / Road / Seq stacked at each line's left edge,
  TONE / FOLLOW as value sliders with full words, Undo / Reset with icons. Open: whether CALM also calms amp movement.
- Changes to v14 (user, 12-07; mockup v15; not built):
  - Automation: the last control the user touches must show in clip / arrangement automation (now e.g. the release
    can't be reached that way). Live only does that for its own controls, and Song.View.selected_parameter is
    read-only (LOM docs), so every value gets a real Live control the user can click: the TONE column sliders, and the
    envelope times and levels as Live number boxes under each envelope (A / D / S / R). Values only the views draw
    (SPREAD, EQ handles) stay reachable from the clip's parameter chooser.
  - SPEED and SYNC leave the MOVEMENT wheel ("semi-global parameters") for the TONE column under a MOVEMENT heading;
    the wheel keeps no knobs; SPREAD stays on the SOUND wheel.
  - The TONE column narrower (110 -> 92 px); ANCHOR on the TONE title row; FOLLOW sliders full width.
  - Wheel words and end words 0.8x; end words moved in from the arcs (R-9 -> R-12) so "high" no longer nearly
    touches its arc.
  - No "let go to keep · centre = cancel" header hint and no "let go" word at the ghost point ("over the top").
- Next build (user, 12-07: "ok, make calm also calm amp"): CALM calms everything on the tones it picks, all by the
  same amount: the pitch wobble, its fast loudness part, and the AMP arc's slow drift (full drag = still and steady).
- Changes to v15 (user, 12-07; mockup v16; not built): ANCHOR a small box the height of a slider, clear of the
  sliders. A third page, LAYERS: a level envelope for each layer (HARMONIC, INHARMONIC, NOISE), on top of the AMP
  envelope; times and levels as Live number boxes (automatable). Proposed: each starts flat (no change) until shaped.
- Changes to v16 (user, 12-07; mockup v17; not built): a dimmer tint (5 %, HAND-PICKED) under every envelope curve and
  the same under the EQ curve; envelope points as hollow squares; the A / D / S / R values as Live number boxes
  (click-drag up / down, double-click to type; automatable) spread across the whole width of every envelope, on SHAPE
  and LAYERS. LINES (user worried it gets crowded): proposed one line in focus, tall (85 px) with interval tags on up
  to three rows, the other two as slim strips (points, marks, playhead); click a strip to focus it.
- Changes to v17 (user, 12-07; mockup v18; not built): LINES focus layout approved. Up / Dn / Rnd per line (was
  global), under that line's Drag / Road / Seq. A stretch handle at both ends of the bar under a line. Thinner wheel
  icons (strokes 1.5 -> 1 px, same size). Page tabs renamed to say what is under them (proposed: SEQUENCE / FILTER /
  AMP). FOLLOW sliders with full words; ANCHOR moved to the FOLLOW row. FILTER page: the left column narrower (58 px,
  hints dropped); the cutoff drawn as a real low-pass curve sloping at the chosen 12 / 24 dB per octave, with its
  resonance bump; the FILTER envelope full height beside the EQ. AMP page: HARMONIC / INHARMONIC / NOISE envelopes,
  then the master AMP envelope set a little apart. Layers are summed; each layer envelope multiplies its own layer and
  AMP shapes the sum, so "on top of" was dropped from the header. A / D / S / R boxes in two rows where an envelope is
  narrow.
- v18 approved (user, 12-07: "mockup looks good"); one change, mockup v19 (not built): each line's order shown apart
  from its Drag / Road / Seq: a small ORDER label and one square-cornered three-part control (user 12-07: "we dont really use rounded in this theme") with icons (up, down, shuffle), the
  chosen part tinted in the accent, its word (up / down / random) under it.
- Next build (user, 12-08: "what im missing is a master gain knob"; mockup v20, not built): a master GAIN in the
  header row on every page, left of Undo / Reset, as a value slider like the TONE ones (a Live control, so
  automatable), placed before the output limiter so turning it up can't clip; range -inf .. +6 dB, starts 0 dB (HAND-PICKED).
- Change to v20 (user, 12-08; mockup v21, not built): master GAIN as a vertical slider at the right of the TONE column
  (it was in the header), a little apart behind a dim line, marked in the accent (outlined track, brighter fill,
  accent label); the column moves 22 px left. Readability ideas for the column, same placement / order / controls:
  A group headers with an accent tick and a dim rule (recommended), B quiet fills (grey names, bold white values, the
  amount as a thin bar), C each group on a faint raised panel.
- Picked (user, 12-08: "A is best"): column option A (accent tick + dim rule on the group headers). The words in the
  value sliders in a thinner weight (400, was 600), same size.
- Approved (user, 12-08), with Undo / Reset as two equal halves spanning the whole column, from the sliders' left
  edge to GAIN's right edge.
- ANCHOR box (user, 12-08): the same height as the sliders (10 px) and its right edge on the sliders' right edge.
- Column spacing (user, 12-08): spread evenly from the TONE label to the bottom (y 160, level with the lines): sliders
  10 px tall, 12.5 px apart, the same gap above every heading; the GAIN track runs 38 .. 160 with its value under the
  GAIN label.
