# Sshaper: install and first test

## Install
1. Download `sshaper-mac.zip` from the "Sshaper — latest build" release and unzip it.
2. Move the `Sshaper` folder into `~/Documents/Max 8/Library/`.
3. Once per download, in Terminal: `xattr -dr com.apple.quarantine ~/Documents/Max\ 8/Library/Sshaper`
4. Quit Live completely if an older Sshaper was loaded (Live keeps loaded externals in memory), then drag
   `Sshaper.amxd` onto a MIDI track.

The Max window should print `sshaper~ 2026-12-03d`, `sshaper.circle: 2026-12-03d`, `sshaper.line: 2026-12-03d` and
`patch 2026-12-03d`.

## This build (2026-12-03d): what to check
1. The faint high whine / glitching (tones at multiples of 1378 Hz): gone? The level keeper now glides per sample.
2. TONE: the first dial is now Inharmonic: it moves only the inharmonic layer. Tilt still slopes the harmonics.
3. Strength is squared: a short pull out of the safe ring should be near silent (10 % -> -40 dB, 50 % -> -12 dB).
4. Seq: click a short road's line to take it out.
5. Play C1: harmonics and noise bands now reach slot 128 (about 4.2 kHz on C1), evenly per octave. Is there real
   content above 1 kHz now?
6. Road and Seq times: press and hold a time tag, a list opens; let go on the time you want (outside the list:
   no change).
7. CPU: the offline worst case is now ~52 % of one core (8 voices, a very big sound). Tell me what Live shows.
Not in this build: the movement crowding (waits for your OK on how it works).

## Known gaps in this build
- The memory line is not saved with the set yet: a reopened set starts with a new line.
- No ADSR or filter yet (the "Later" list): a fixed 5 ms attack and 80 ms release.
