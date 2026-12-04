# Sshaper — design (copied from the project's shaper/timbre-test/RULES.md on 2026-12-04, round 3; RULES.md stays the source)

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
complex the starting roll is; an EQ that follows pitch (user, 12-03).
Extra lines: a 2nd and maybe a 3rd memory line, each built separately, combined into a 2D or 3D map to play on.
