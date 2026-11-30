# Max for Live Rulebook

Top-level rules for every new Max for Live device in any new repo. A device repo copies the sections it needs into
its own `CONVENTIONS.md` and keeps them in sync with this file. Sections are added as they are agreed.

## UI building

### Split the view: static vs moving
- **Static parts** (header, pills, labels, values around dials) are one ES5 `jsui` view in Max's background layer.
  It repaints **only when a value changes**, never on a timer.
- **Anything that moves** many times a second (meters, gain strips, spectra, waveforms that scroll) is its own
  **C++ UI object** (a jbox external drawn with jgraphics), never a jsui.
- Why (Tshaper 25a, Fshaper 24e-25c, proven in Live: a paint went from 20-30 ms to ~1 ms): stacked devices lagged
  the UI because a jsui redrew the whole panel (~15 texts) 33 times a second. C++ alone barely helps: Max's text and
  alpha fills are the cost. **Stored layers** are what fixes it.

### How a moving display is built
- **Plain C++ drawing code** (`source/<display>/<display>.h`, header-only, no Max dependencies) draws through a small
  `Painter` interface. In Max the Painter is jgraphics (`source/projects/<device>.<display>/<device>.<display>.cpp`);
  in offline tests it is a recorder. The display is therefore tested on Linux and in CI, like the engine.
- **Layers:**
  - back (background, panel, well, grid): drawn once and stored as a box layer; rebuilt only when it really changes;
  - picture (the live part): batched into a few shapes, **one fill or stroke per colour, not one per column**;
  - top (readout, menus): as little text as possible (one readout text).
- **Feeding it from the audio side:** the engine writes frames into a ring; a ~40 ms clock only **sets a qelem**,
  which drains the ring and sends the newest picture when the main thread is free. A busy thread skips pictures,
  never queues them (a queue makes the picture lag more and more).
- **Send only what is visible:** a frame gate sends nothing when the picture would not change (e.g. < 0.1 dB, peaks
  below -60 dBFS ignored), so a stopped track settles within one screen and then costs nothing.
- Measure the display's signal where the user hears it (the output), so the picture moves with the sound.
- At most ~25 pictures a second; at most ~24 frames per message.

### Layout of the boxes
- The jsui and the C++ box **never overlap**: each owns its own rectangle (e.g. panel 0..84, strip below), and
  `tools/build_device.py` checks it. The C++ object draws in the device's coordinates shifted by its box offset, so
  shared shapes (a rounded panel) continue exactly across the seam.
- Live controls (`live.dial`, `live.text`, `live.menu`) sit in front of the jsui; the jsui draws no knob under a dial,
  only labels, values and ticks around it. Dial boxes 24 x 24.
- A `umenu` over a jsui never gets clicks: draw the menu inside the view.
- A parameter's own value never comes back into it (no view writes back what automation sent).

### Look
- Every device uses the shared "Carbon" theme (`mgrigonis0/Rshaper` `THEME.md`), one accent colour per device.
  Copy the colour table and gradient code from an existing device rather than re-deriving it.

### Process
- The UI comes first: a mockup approved by the user before any final build.
- Every display and view is checked offline before a Live test: draw tests write their recorded ops and
  `tools/ui/render_view.py` renders them to a PNG for comparison with the mockup; `tools/ui/check_view.js` runs a
  jsui in a mock mgraphics (ES5 check, every state painted, clicks → messages).
- A new display that replaces an old one is checked pixel-identical (or deliberately different) against the old.
- The display external ships in the device folder next to the engine external; CI builds both, and both print their
  version string at load.

### Reference implementation
- `mgrigonis0/Tshaper`, `devices/tshaper/`: `source/strip/strip.h` (Strip, Painter, FrameGate),
  `source/projects/tshaper.strip/tshaper.strip.cpp` (the jbox object), `tshaper_tilde.cpp` (clock → qelem → frames),
  `Tshaper/tshaper.view.js` (the static panel), `tools/tests/strip_test.cpp`, `tools/ui/`, CI in
  `.github/workflows/tshaper.yml`.
- `mgrigonis0/Lifegiver-audio`, `devices/fshaper/`: `source/graph/graph.h` (a four-layer graph with its own menu and
  dragging).
