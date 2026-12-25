# Sshaper — conventions

This device's own working rules, on top of the repo's `RULEBOOK.md` (where they disagree, say so to the user; don't
pick one silently). `HANDOFF.md` holds the state; this file holds how to work.

## Working with the user
- **Build only on the user's literal "build"** (user 2026-12-12, later the same day: "why the hell did you build? I didnt
  say go"; RULEBOOK "Working with the user"). After "build", push and release without asking once every local check
  passes (user 2026-12-12: "push without asking please"); watch the CI run to the end, then say it is released and what
  to test (`INSTALL.md`'s list for the build).
- Every mockup passes RULEBOOK's "Alignment across panels" check before it is sent: the TONE column's first row at the
  lanes' wells (y 27) and its last at their bottom (y 160), section titles on the wheels' title baseline (y 19, the
  `draw.h title` style), sibling buttons one size, nothing squashed to make room.
- A change to the look: a mockup first (rendered, the whole box used, edges lined up), then build on the user's "build".
  Show the page as Live will show it, with every control in its place.
- When the user names two things that clash (a mockup vs an earlier rule of theirs), follow the explicit rule and say so.
- Builds are small and named `YYYY-MM-DD` + letter; never re-release a version number.

## Every build
1. Bump `source/engine/version.h`; add the build to `HANDOFF.md` (Current state, Agreed, Next step) and its check
   list to the top of `INSTALL.md` (version lines too).
2. Local checks, from `devices/sshaper`, all must pass:
   - `g++ -std=c++17 -O2 -Wall -Wextra -o et tools/tests/engine_test.cpp && ./et`
   - `g++ -std=c++17 -O2 -o dt tools/tests/display_test.cpp && ./dt /tmp`
   - `python3 tools/build_device.py` (writes the `.amxd` / `.maxpat`; never hand-edit them; its asserts check layout)
   - `node tools/ui/check_view.js Sshaper/sshaper.<v>.js` for header, sound, list, edit, follow, adsr, anchor, pad, keymenu
   - `g++ -std=c++17 -O2 -w -Itools/tests/fakemax -o wt tools/tests/wrapper_test.cpp && ./wt`
   - the Max wrappers: a syntax check against the Max SDK headers (`-fsyntax-only -DMAC_VERSION -DC74_X64`); CI builds them
   - an engine change that should not change the sound: `tools/tests/null_test.cpp` `write` with the old engine,
     `compare` with the new one
3. Commit `Sshaper <version>: <what changed>` on `claude/amp-rhythms`, push it, push the same commit to `main`.

## After every addition, and again before every build
(user 2026-12-25: "you probably forget to include undos for some actions. please make it a rule to check it for every
build, or at least after every addition"; "other mistakes we've encountered more than once now, keep those in check".)
Go through this list for each new or changed control, and say in the report which points were checked and which only Live can show:
1. **Undo:** can the action be taken back, in one step (also when it changes several parameters)?
2. **Reachable:** the control answers a click, a drag and a double-click on its own page, not only looks right: its
   Live object is shown by the page's script (names with spaces quoted), nothing lies over it.
3. **Max's own words:** no message or function name that Max uses itself (open, read, compile, bang, loadbang ...),
   and no function named like an incoming message.
4. **Live's own drawing:** nothing of a see-through Live control shows, and nothing it draws itself (an open menu's
   words) turns invisible.
5. **At load:** every value starts as intended (no switch flips), old sets sound as before.
6. **Same look as its siblings:** the blue fill, the mark, centred text, equal edges, separators, nothing overlapping.
7. **The sound does what the control says** with every lane on (FM, REVOICE, SHIMMER, high and low notes), not only on a plain sound.
8. **Only what was asked:** nothing built, rendered or changed that the user did not ask for.

## Code
- Engine: header-only C++17 (`source/engine/`); the audio thread never allocates; plans are built on the main thread
  and handed over by pointer. Hand-picked numbers are marked HAND-PICKED. New Live parameters only at the end of
  `PARAMS` (old sets keep their meaning); a parameter's varname never changes.
- Views: ES5 jsui (`Sshaper/*.js`, Max 8: no let / const / arrows / template strings; plain ASCII; no function named
  like an incoming message). C++ jbox displays in `source/display/` (logic) with thin Max wrappers in
  `source/projects/`.
- Visible Live controls are see-through `live.*` objects over the jsui that draws them; never over a C++ display.
  Anything the user will automate is a real Live control. Controls that move with a layout are placed by their jsui
  through [thispatcher] ("script sendbox <name> presentation_rect", "script show / hide"), as `sshaper.lanes.js` does.
- Sliders sharing a row at least 9 px apart (11a's 3 px gap let one column steal the other's clicks).
- Old code paths kept but switched off by a `constexpr bool` (SOUND_WHEEL, REDEAL_ARROW, POS_KNOB), still tested.

## Sshaper-specific: lanes that act on tones follow the TIMBRE stand-in rule
This rule is Sshaper's own (not a RULEBOOK rule). Check every change to a lane against it.
- **Every commit that acts on particular tones must keep working when TIMBRE changes under it** (user 2026-12-09 for
  PITCH MOD / AMP, build 10a, `source/engine/pulls.h`: "keep their count of tones, and if the information is missing,
  apply its strength to the closest contender"; user 2026-12-15 04:57: REVOICE too, "If timbre got pruned along the
  commits, revoice would cease to do anything").
- So a commit is saved as a pull: its place (the band), what it does, and the tones it picked. On every TIMBRE point
  it moves **the same number of tones in its place**: its own tones where they are there, otherwise the nearest ones
  (in pitch and level) inside its place, one to one (two missing tones never share a stand-in; a tone the pull already
  moves is not a stand-in); sines for sines, noise for noise; the fundamental only where the place covers it and the
  lane allows it. Between two TIMBRE points the result glides.
- Lanes this covers: PITCH MOD and AMP (done, 10a); REVOICE (done, 25b, at play time: shape.h `standIns`; pitch only,
  within an octave, one to one; user 12-25: "this logic is very necessary all throughout"); RE-BLEND on every lane (25b). VOWEL is exempt (fixed Hz over whatever tones are
  there). SIEVE is by harmonic number by design; whether it should follow this rule is to be decided with the user. Any
  new tone-picking lane (e.g. a selective FM) follows this rule from its first build.
- FM (15b) follows it at play time (synth.h fmResolve): a carrier missing on this TIMBRE point is played by the
  nearest harmonic there within an octave (one to one; never a harmonic that is a carrier itself), a missing modulator
  by the nearest harmonic there. Simpler than PITCH MOD / AMP's (pitch only, no level; the place is the octave around).

## Gotchas met here
- A see-through `live.dial` still draws its knob in Live (12b): use a see-through `live.slider` (relative for a knob).
- To look at the SEQUENCE page before a push: `tools/ui/render_view.js <view.js> out.svg "focus 0" ...` renders a jsui;
  `display_test` writes the C++ views' SVGs (`display_line0.svg`); put them side by side at their device places.
- `NSIG` is a macOS signal.h macro: never use it as a name.
- Float results can differ by ~1e-8 between compilers: tests compare with a tolerance.
- In mgraphics (and Cairo), `arc` joins the current point: start a new path first.
- The release is replaced by any push to `main` that touches `devices/sshaper/**`.
