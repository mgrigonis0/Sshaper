# Shaper: concept note (draft, 2026-12-01)

Status: **concept only, nothing built.** Waiting for the user's answers to the open questions below and a "go"
before any mockup or code (RULEBOOK: discuss and propose first).

## The idea, in the user's words

> There's an XY map. The map contains growth and it can grow over time, or by selecting how many steps to grow
> (compute / simulate to the future). Points on the map play that point's timbre. You can draw a road, and when you
> play, it follows the road and plays the sound along that road by reading the timbre along that road.

## The four parts

| Part | What it is | Recommendation (one line why) |
|---|---|---|
| 1. Map | A square grid of cells (start at 128 x 128) shown as a picture. | 128 x 128 = 16 384 values: fine detail, fast to simulate, fits in one saved pattr (< 30 000). |
| 2. Growth | A simulation that changes the map step by step: live (while it plays) or "grow N steps" at once. | **Reaction-diffusion** (Gray-Scott): organic spots, stripes, coral; smooth fields so the sound changes smoothly; deterministic, so "grow 500 steps" always gives the same result from the same seed. |
| 3. Timbre per point | What the growth under a point sounds like. | **The picture is the spectrum:** a short line of cells across the road at the playhead is read as the loudness of 32-64 harmonics. Dense growth = bright, rich; empty ground = thin, pure. MIDI notes set the pitch. |
| 4. Road and playback | A line the user draws on the map; a playhead travels along it and the voice reads the timbre there. | Freehand drawing, smoothed to a curve; playhead tied to Live's transport ("road = N bars"), looping. |

### Growth: options looked at

- **Reaction-diffusion (recommended).** Two "chemicals" spread and react; a feed / kill pair picks the pattern family
  (spots, worms, mazes, coral). Continuous values 0..1, so no jumps in the sound. Well documented (Gray-Scott,
  Pearson 1993; Karl Sims' tutorial).
- **Cellular automaton** (Game of Life family, like Lifegiver). Crisp, alive-looking, but cells are on/off, so the
  sound would click and jump unless smoothed heavily; patterns often die out or freeze.
- **Branching / aggregation growth** (DLA, lichen, roots). Beautiful trees and roads of its own, but mostly empty
  map, so most of a road would read silence.

### Timbre: options looked at

- **Spectrum read from the map (recommended).** Most direct link between what you see and what you hear; one additive
  voice per note, cheap in C++.
- **Wavetable scanned from the map.** The cells across the road become one cycle of a waveform. Very gritty and
  digital; small map changes give big, harsh changes.
- **Map drives synth knobs** (density -> filter, texture -> noise ...). Easy, but the map becomes a modulation source
  and the "you hear the picture" idea gets lost.

### Road and playback

- Draw with the mouse on the map; the road is stored as up to ~256 points and resampled evenly along its length.
- Playhead speed: one trip = N bars of Live's transport (follows tempo, stays in sync when you jump in the song);
  a free-rate mode for drones. Loop, ping-pong or one-shot.
- Between cells the values are blended (bilinear) and glided, so a road never steps audibly.
- Optional later: each MIDI note restarts the road (like an envelope you draw).

## How it maps to Max for Live (per RULEBOOK)

- **Engine (C++17, header-only, tested on Linux):** simulation + road reader + additive voices. Simulation runs on
  the engine's worker thread with a stop flag ("grow N steps" never freezes Live); the finished map is handed to the
  audio thread by pointer. Live growth runs a few simulation steps per block on the worker, never on the audio thread.
- **Map display:** a C++ jbox UI object (it moves), with layers: map picture, road on top, playhead dot. Mouse
  drawing of the road lives in this object. Static panel (knobs, labels) is one ES5 jsui. Carbon theme.
- **Transport sync:** `plugsync~` (beat position, tempo, play state) feeds the engine; the playhead position is
  computed from the beat position, so it stays locked to the song.
- **Saving in the set:** map (16 384 numbers), road points and seed in hidden pattr blobs, following the
  Lifegiver 15e recipe. Because growth is deterministic, we could save only seed + settings + step count and
  recompute, but saving the map itself is safer and instant.
- **Offline first:** a small Linux tool grows a map, draws a test road and renders a WAV + PNG, so the user can hear
  the idea before anything goes into Max.

## Proposed stages (each agreed once, then run)

1. **Sound sketch (offline):** grow 3-4 maps, play 2 roads over each, render short WAVs and pictures. Pass: the user
   hears that "the road sounds like the picture".
2. **UI mockup:** map, road drawing, grow controls, playback controls. Pass: user approves the mockup.
3. **Engine + tests**, then **device build** and a first Live test.

## Open questions (only the user can answer)

1. **Feel of the growth:** organic spots / coral (reaction-diffusion), crisp living cells (Life-like), or branching
   roots / lightning?
2. **What kind of instrument:** a MIDI synth (notes set pitch, the map sets tone), or a self-playing drone / texture
   with no notes?
3. **Growth while playing:** should the map keep growing while the road plays (the sound slowly evolves), or grow,
   freeze, then play?
4. **Road timing:** road length in bars synced to the song, restarted by every note, or both?
5. **Sound world:** tonal pads and keys, or noisy, glitchy textures? Any reference sounds or devices you love?
6. **What made earlier attempts stall?** Knowing that tells us what to protect against in this plan.
