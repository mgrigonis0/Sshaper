# Sshaper: install and first test

## Install
1. Download `sshaper-mac.zip` from the "Sshaper — latest build" release and unzip it.
2. Move the `Sshaper` folder into `~/Documents/Max 8/Library/`.
3. Once per download, in Terminal: `xattr -dr com.apple.quarantine ~/Documents/Max\ 8/Library/Sshaper`
4. Quit Live completely if an older Sshaper was loaded (Live keeps loaded externals in memory), then drag
   `Sshaper.amxd` onto a MIDI track.

The Max window should print `sshaper~ 2026-12-03b`, `sshaper.circle: 2026-12-03b`, `sshaper.line: 2026-12-03b` and
`patch 2026-12-03b`.

## This build (2026-12-03b): what to check
1. Play a note and a chord: you hear a simple sound (a fundamental and a few blocks), no clicks on note on or off.
2. SOUND circle: press in the middle and drag toward + (top). Further from the centre = stronger; along the arc to
   the right = more elements. The header shows e.g. `+9 · 60 %`. Let go: a new point appears at the end of the
   memory line. Try the rings (blend) and − (prune) the same way.
3. MOVEMENT circle: the same with + (blocks join movement groups), the wave (groups get a new range and speed), −.
4. Undo removes the last point.
5. Drag tab: drag along the line while holding a chord: the sound follows.
6. Road tab: click 3 or 4 commits; click a tag to change its time; hold a chord: a playhead travels the road.
7. Seq tab: click a few commits and drag from one commit to another for a short road; each new note plays the next
   step; try Up / Down / Rnd.
8. Inharm Fade dial: how long each inharmonic sine takes to fade along a road (0 % = a switch).

## Known gaps in this build
- The memory line is not saved with the set yet: a reopened set starts with a new line.
- No ADSR, filter or levels yet (the "Later" list): a fixed 5 ms attack and 80 ms release.
