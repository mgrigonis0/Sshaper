# Sshaper: install and first test

## Install
1. Download `sshaper-mac.zip` from the "Sshaper — latest build" release and unzip it.
2. Move the `Sshaper` folder into `~/Documents/Max 8/Library/`.
3. Once per download, in Terminal: `xattr -dr com.apple.quarantine ~/Documents/Max\ 8/Library/Sshaper`
4. Quit Live completely if an older Sshaper was loaded (Live keeps loaded externals in memory), then drag
   `Sshaper.amxd` onto a MIDI track.

The Max window should print `sshaper~ 2026-12-04b`, `sshaper.circle: 2026-12-04b`, `sshaper.line: 2026-12-04b` and
`patch 2026-12-04b`.

## This build (2026-12-04b): what to check
1. The fundamental ducks under a rich sound: from the rest at -20 dB under it, it goes down 1 dB per 2 dB, at most
   12 dB, gliding over ~50 ms. A simple start sounds as before; after big adds and blends the fundamental should sit
   further back. Is it enough, too much, does it pump?
2. Everything from 04a (movement crowding) and 03d (whine fix, Inharmonic dial, squared strength, Seq line removal,
   slots up to 128, the time list) is still in.

## Known gaps in this build
- The memory line is not saved with the set yet: a reopened set starts with a new line.
- No ADSR or filter yet (the "Later" list): a fixed 5 ms attack and 80 ms release.
