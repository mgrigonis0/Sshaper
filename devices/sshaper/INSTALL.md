# Sshaper: install and first test

## Install
1. Download `sshaper-mac.zip` from the "Sshaper — latest build" release and unzip it.
2. Move the `Sshaper` folder into `~/Documents/Max 8/Library/`.
3. Once per download, in Terminal: `xattr -dr com.apple.quarantine ~/Documents/Max\ 8/Library/Sshaper`
4. Quit Live completely if an older Sshaper was loaded (Live keeps loaded externals in memory), then drag
   `Sshaper.amxd` onto a MIDI track.

The Max window should print `sshaper~ 2026-12-03c`, `sshaper.circle: 2026-12-03c`, `sshaper.line: 2026-12-03c` and
`patch 2026-12-03c`.

## This build (2026-12-03c): what to check
1. SOUND +: at the far end of the arc a deal now adds 15 to 60 blocks (about 38 on average), each rolled at its own
   loudness (no roll is pushed quieter by the ones before it). Does a strong + now add clearly audible detail?
2. SOUND blend (the rings): the rolled sound now has about 90 blocks. At the far end at full strength, is it as
   complex as you expected?
3. MOVEMENT +: new groups move pitch (±20 to 100 cents) and level (±3 to 12 dB) at once; half the items start new
   groups; a block picked into a group leaves its old one. Do strong + commits now move audibly, in pitch and level?
4. Safe centre: let go inside the small ring in the middle of a circle: the header says "safe" and nothing commits.
5. Re-deal: the round arrow in each circle's top-right corner deals that circle again (the header counts change).
6. Reroll: a new seed, and the line starts over from it. Undo straight after brings the old line back.
7. Road tab: make a road that goes back over itself (e.g. 2, 9, 5): the time tags no longer sit on top of each other.
8. TONE: Harmonics and Noise move those layers' levels (−24 to +12 dB), Tilt slopes the harmonics (−6 to +6 dB per
   octave). The fundamental never moves. Note: the voice's level keeper turns everything down together when the
   sound gets loud, so turning Harmonics up mostly makes the fundamental quieter against them.
9. CPU: hold a full 8-note chord on a big sound (several strong adds): the offline worst case was ~43 % of one core
   on the build machine. Tell me if Live's CPU meter climbs high.

## Known gaps in this build
- The memory line is not saved with the set yet: a reopened set starts with a new line.
- No ADSR or filter yet (the "Later" list): a fixed 5 ms attack and 80 ms release.
