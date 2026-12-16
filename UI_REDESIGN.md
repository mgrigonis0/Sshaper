# UI redesign workflow (from Wanderer's redesign v2)

How Wanderer's UI was redesigned, written so another device (Sshaper first) can follow the same way of working. The
rules drawn from it are in `RULEBOOK.md`, under "UI building" → "Shaping a device's UI (series uniformity)". This file is the
workflow and the reasoning behind them.

Source: `mgrigonis0/wanderer-synth`, `devices/wanderer/`. Builds 12-12a, 12-12b and 12-12c (redesign v2), refined in
13a (knobs) and 14j (one grid). Approved mockups are in `design/ui-redesign-v2.png`, `ui-redesign-v2-guides.png` and
`ui-redesign-v2-open.png`. The live layout is in `tools/build_device.py`, under "layout".

Scope: this is about the **layout**, which means where things sit, how they are grouped and how they are spaced. The
**look** (colours, type, knob drawing) is the shared Carbon v2 theme (`mgrigonis0/Rshaper` `THEME.md`). The
redesign didn't change the look.

## 1. What it aimed for
- **Uniformity first.** The user reads the whole device at a glance and notices any unevenness at once. Examples:
  - one Random button longer than another;
  - knobs further apart in one section than in the next;
  - a pair squeezed together because a divider line sits between them;
  - a bar that doesn't end under the buttons above it.

  The target is that every repeated thing is the same size, sits on the same grid and has the same gaps.
- **Sections the user thinks in.** The global controls became three sections:
  - TIME, later renamed RHYTHM because the user found that more intuitive;
  - SOUND;
  - VARIATION.

  Each section has its own Random and depth, and VARIATION's Random all is the master Random. Per-file detail lives
  on a page that is folded away by default.
- **The main control first.** Each section leads with one big knob (Density, Pitch, Macro). Fine-tuning sits in an
  even row below, under a thin divider.
- **No empty pockets and no squashing.** Every block fills the area it owns, centred, with equal gaps on both sides.
  A new control only takes space that is really free. Existing controls are never shrunk to fit it.
- **Everything the user touches is a real Live control.** That way automation, right-click, double-click reset and
  keyboard input all work. The drawing sits under a see-through Live control (see the RULEBOOK knob standard).
- **Keep what works.** Working behaviour (slice glows, meters and so on) is not touched during a layout pass.

## 2. The process, step by step
1. **List every control and group it.** Write down what is there and what the user reaches for most. Group the
   controls by what they mean to the user, not by how the engine is built. Decide which control leads each group.
2. **Pick the grid before drawing anything.** Choose a few constants and derive every width from them in the
   generator. Never hand-place a number. Wanderer's constants:
   - a big column of 41.5 px, small columns of 30 px, and a 7 px gap;
   - one strip cell `U = 38.25`, which is half of the Free | Lock pair. Every Random, depth bar, Allow button, Undo
     and Hold is one cell wide. Random all, the master Random, is two cells;
   - SOUND and VARIATION are three cells each (118.75 px), with each knob centred over its cell;
   - 2 px between sibling boxes in every block;
   - a divider between two small columns gets a full gap on each side (`G_LINE`), so the pair beside it isn't
     squeezed.
3. **Make the mockup from the real generator.** Generate the patch and draw it with `tools/preview/render.mjs`. That
   script runs every real jsui through an mgraphics shim and places each `live.dial` at its measured geometry. So the
   mockup is the device, not a separate drawing that can drift away from it.
4. **Draw guide lines and measure.** Render a copy with horizontal guides on the shared baselines and vertical guides
   on every column edge (`ui-redesign-v2-guides.png`). Check, in device pixels:
   - the gaps to the left and right of each block are equal (±1 px);
   - title baselines are shared across panels;
   - top and bottom edges line up with the neighbouring panels;
   - boxes in different rows start and end on the same column edges;
   - sibling buttons have the same width and height.
5. **Look at the fresh picture before sending it.** Check that the render really ran and that the file is new: a
   failed render once sent a stale picture. Viewport widths must be whole pixels, which is why `render.mjs` uses
   `Math.ceil`.
6. **Show the user and iterate.** Send the whole device and a zoomed crop, with one recommendation. If the user says
   "not uniform", fix the grid, not the single box. Try a restructure of the section rather than nudging pixels; see
   the SOUND story in section 4.
7. **Write down every rejected layout and why.** Put it in the device's HANDOFF under "Rejected approaches", so it is
   not offered again.
8. **Build only when the user writes "build".** Then:
   - regenerate;
   - let the generator's checks pass. They cover knob and dial pairs on one rectangle, no load bang into a control,
     slider spacing, every box inside the device, and so on;
   - run the tests, push, and test in Live.
9. **After the Live test, update the HANDOFF** with the layout (left to right) and the "One grid" decision, with its
   numbers.

## 3. What went wrong along the way (so it isn't repeated)
- **Lines from Max `panel` objects came out about 4 px thick in Live.** Draw every separator, title bar and thin strip
  inside a view (0.8 px dividers, a 2 × 10 title bar). Keep every jsui at least 8 px each way.
- **Knobs:** see-through sliders and numboxes, and Live-drawn dials, all failed in different ways (RULEBOOK
  "Knobs"). The fix was a Carbon jsui drawing under a fully transparent `live.dial`, sized to Live's own ring:
  - Vertical: r 12.2, box 30 × 36;
  - Large: r 17.25, box 50 × 48, drawn 7 px in from the left.
- **Alignment slipped between panels** until it was measured with guide lines, not judged by eye. These user quotes
  became rulebook rules:
  - "look how unaligned you keep making the changes";
  - "you dont practice vertical alignment".
- **SOUND took several tries (14j).** Rejected:
  - SOUND on TIME's columns;
  - a mirror of TIME;
  - a fourth column with a hole;
  - P.Env in the top row, which made Key and Scale too long.

  What was approved was **three equal cells, each one a column**: Attack over Pitch; Release, Hold, P.Env and
  Random; Filter, Key, Scale and depth. The user's verdict: "There we goooo."
- **Small differences add up.** Random bars of different lengths, a Random button longer in SOUND than in TIME, and
  knobs crowded on either side of a divider each looked minor. Together they "ruin the uniformity".
- **Code changed while the user was still deciding.** Ask, wait for the answer, and then change.

## 4. Theme: leave it alone
Carbon v2 stays. On 2026-12-14 and 12-15 the user looked at rendered alternatives and dropped them all:
- machined grooves and lit edges (too harsh, uneven across knob sizes);
- glow halos (clipped by the knob boxes until those got 5 px of room; dropped anyway);
- hairline tracks;
- feathered and rounded strokes;
- softened mixes, which looked no different from v2.

Don't offer these again unless the user asks.

## 5. Checklist for the next device
- [ ] Controls listed, grouped by meaning, with a lead control per group.
- [ ] Grid constants chosen and every width derived from them in the generator.
- [ ] Every repeated element is the same size (Random buttons, depth bars, sibling buttons); only the master Random
      may be wider, and it spans whole cells.
- [ ] Equal gaps on both sides of every block, and a full gap on both sides of every divider.
- [ ] Rendered from the generated patch, guide lines drawn, measured, and the picture confirmed fresh.
- [ ] Whole device and zoom sent with one recommendation; rejected layouts recorded in the HANDOFF.
- [ ] Built only after "build"; the generator's checks and tests pass; tested in Live; HANDOFF updated.
