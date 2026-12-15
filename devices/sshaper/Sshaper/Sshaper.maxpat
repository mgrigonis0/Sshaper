{
	"patcher": {
		"fileversion": 1,
		"appversion": {
			"major": 8,
			"minor": 6,
			"revision": 4,
			"architecture": "x64",
			"modernui": 1
		},
		"classnamespace": "box",
		"rect": [
			60.0,
			60.0,
			1300.0,
			950.0
		],
		"openrect": [
			0.0,
			0.0,
			870.0,
			169.0
		],
		"bglocked": 0,
		"openinpresentation": 1,
		"default_fontsize": 10.0,
		"default_fontface": 0,
		"default_fontname": "Arial Bold",
		"gridonopen": 1,
		"gridsize": [
			8.0,
			8.0
		],
		"gridsnaponopen": 1,
		"objectsnaponopen": 1,
		"statusbarvisible": 2,
		"toolbarvisible": 1,
		"boxanimatetime": 200,
		"enablehscroll": 1,
		"enablevscroll": 1,
		"devicewidth": 870.0,
		"description": "Sshaper",
		"digest": "",
		"tags": "",
		"style": "",
		"subpatcher_template": "",
		"boxes": [
			{
				"box": {
					"id": "obj-19",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						500.0,
						230.0,
						560.0,
						27.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						0.0,
						560.0,
						27.0
					],
					"filename": "sshaper.header.js",
					"parameter_enable": 0,
					"varname": "sh_hdr",
					"border": 0,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-21",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						380.0,
						520.0,
						62.0,
						142.0
					],
					"outlettype": [
						"",
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						27.0,
						62.0,
						142.0
					],
					"varname": "sh_lanes",
					"filename": "sshaper.lanes.js",
					"parameter_enable": 0,
					"border": 0,
					"background": 1,
					"ignoreclick": 1,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-22",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						860.0,
						520.0,
						41.0,
						142.0
					],
					"outlettype": [
						"",
						""
					],
					"presentation": 1,
					"presentation_rect": [
						526.0,
						27.0,
						41.0,
						142.0
					],
					"varname": "sh_rcol",
					"filename": "sshaper.rcol.js",
					"parameter_enable": 0,
					"border": 0,
					"background": 1,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-23",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						960.0,
						520.0,
						148.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						567.0,
						27.0,
						148.0,
						142.0
					],
					"varname": "sh_tone",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"filename": "sshaper.tone.js",
					"parameter_enable": 0,
					"border": 0,
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-24",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						380.0,
						900.0,
						412.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						27.0,
						412.0,
						142.0
					],
					"varname": "sh_random",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"filename": "sshaper.random.js",
					"parameter_enable": 0,
					"border": 0,
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-25",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						500.0,
						700.0,
						67.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						27.0,
						67.0,
						142.0
					],
					"varname": "sh_follow",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"filename": "sshaper.follow.js",
					"parameter_enable": 0,
					"border": 0,
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-28",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						920.0,
						820.0,
						138.0,
						34.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						577.0,
						135.0,
						138.0,
						34.0
					],
					"varname": "sh_fstrip",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"filename": "sshaper.adsr.js",
					"parameter_enable": 0,
					"border": 0,
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-30",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1100.0,
						820.0,
						560.0,
						46.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						123.0,
						560.0,
						46.0
					],
					"varname": "sh_astrip",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"filename": "sshaper.adsr.js",
					"parameter_enable": 0,
					"border": 0,
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-1",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 9,
					"patching_rect": [
						40.0,
						400.0,
						160.0,
						22.0
					],
					"outlettype": [
						"signal",
						"signal",
						"",
						"",
						"",
						"",
						"",
						"",
						""
					],
					"text": "sshaper~ ---shp"
				}
			},
			{
				"box": {
					"id": "obj-2",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 0,
					"patching_rect": [
						40.0,
						460.0,
						60.0,
						22.0
					],
					"text": "plugout~"
				}
			},
			{
				"box": {
					"id": "obj-3",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						200.0,
						50.0,
						22.0
					],
					"outlettype": [
						"int"
					],
					"text": "midiin"
				}
			},
			{
				"box": {
					"id": "obj-4",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 8,
					"patching_rect": [
						40.0,
						230.0,
						100.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"int"
					],
					"text": "midiparse"
				}
			},
			{
				"box": {
					"id": "obj-5",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						260.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend note"
				}
			},
			{
				"box": {
					"id": "obj-6",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"patching_rect": [
						40.0,
						20.0,
						90.0,
						22.0
					],
					"outlettype": [
						"bang",
						"int",
						"int"
					],
					"text": "live.thisdevice"
				}
			},
			{
				"box": {
					"id": "obj-7",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 4,
					"patching_rect": [
						40.0,
						50.0,
						80.0,
						22.0
					],
					"outlettype": [
						"bang",
						"bang",
						"bang",
						"bang"
					],
					"text": "t b b b b"
				}
			},
			{
				"box": {
					"id": "obj-8",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						240.0,
						80.0,
						120.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "patch 2026-12-15b"
				}
			},
			{
				"box": {
					"id": "obj-9",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [
						240.0,
						110.0,
						90.0,
						22.0
					],
					"text": "print sshaper"
				}
			},
			{
				"box": {
					"id": "obj-10",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						200.0,
						80.0,
						35.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "init"
				}
			},
			{
				"box": {
					"id": "obj-11",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						160.0,
						80.0,
						35.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "hello"
				}
			},
			{
				"box": {
					"id": "obj-12",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						380.0,
						80.0,
						100.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "path live_set"
				}
			},
			{
				"box": {
					"id": "obj-13",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"patching_rect": [
						380.0,
						110.0,
						70.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "live.path"
				}
			},
			{
				"box": {
					"id": "obj-14",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						500.0,
						110.0,
						100.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "property tempo"
				}
			},
			{
				"box": {
					"id": "obj-15",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						380.0,
						140.0,
						90.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "live.observer"
				}
			},
			{
				"box": {
					"id": "obj-16",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						380.0,
						170.0,
						90.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend tempo"
				}
			},
			{
				"box": {
					"id": "obj-17",
					"maxclass": "sshaper.circle",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						500.0,
						300.0,
						155.0,
						169.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						0.0,
						0.0,
						155.0,
						169.0
					],
					"kind": 0,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-18",
					"maxclass": "sshaper.circle",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						900.0,
						300.0,
						155.0,
						169.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						715.0,
						0.0,
						155.0,
						169.0
					],
					"kind": 1,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-20",
					"maxclass": "sshaper.line",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						500.0,
						520.0,
						350.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						217.0,
						27.0,
						309.0,
						142.0
					],
					"varname": "sh_line",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-26",
					"maxclass": "sshaper.eq",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						600.0,
						700.0,
						355.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						222.0,
						27.0,
						355.0,
						142.0
					],
					"varname": "sh_eq",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"kind": 0
				}
			},
			{
				"box": {
					"id": "obj-27",
					"maxclass": "sshaper.eq",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						920.0,
						700.0,
						138.0,
						108.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						577.0,
						27.0,
						138.0,
						108.0
					],
					"varname": "sh_fenv",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"kind": 1
				}
			},
			{
				"box": {
					"id": "obj-29",
					"maxclass": "sshaper.eq",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1100.0,
						700.0,
						560.0,
						96.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						27.0,
						560.0,
						96.0
					],
					"varname": "sh_amp",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"kind": 2
				}
			},
			{
				"box": {
					"id": "obj-31",
					"maxclass": "live.text",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						960.0,
						680.0,
						40.0,
						15.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "",
					"presentation": 1,
					"presentation_rect": [
						572.0,
						126.0,
						64.5,
						14.0
					],
					"varname": "sh_anchorbtn",
					"parameter_enable": 0,
					"mode": 0,
					"texton": "",
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-33",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						1010.0,
						760.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "route p"
				}
			},
			{
				"box": {
					"id": "obj-34",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 3,
					"patching_rect": [
						500.0,
						480.0,
						100.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "route p gesture"
				}
			},
			{
				"box": {
					"id": "obj-35",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 3,
					"patching_rect": [
						900.0,
						480.0,
						100.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "route p gesture"
				}
			},
			{
				"box": {
					"id": "obj-36",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 4,
					"patching_rect": [
						500.0,
						680.0,
						100.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						"",
						""
					],
					"text": "route p hdr focus"
				}
			},
			{
				"box": {
					"id": "obj-37",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						620.0,
						680.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend focus"
				}
			},
			{
				"box": {
					"id": "obj-38",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						380.0,
						1060.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "route p"
				}
			},
			{
				"box": {
					"id": "obj-39",
					"maxclass": "live.text",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						380.0,
						680.0,
						40.0,
						15.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "",
					"presentation": 1,
					"presentation_rect": [
						160.0,
						27.0,
						52.0,
						21.0
					],
					"varname": "sh_lpick0",
					"parameter_enable": 0,
					"hidden": 1,
					"mode": 0,
					"texton": "",
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-40",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						380.0,
						710.0,
						45.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "pick 0"
				}
			},
			{
				"box": {
					"id": "obj-41",
					"maxclass": "live.text",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						430.0,
						680.0,
						40.0,
						15.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "",
					"presentation": 1,
					"presentation_rect": [
						160.0,
						27.0,
						52.0,
						21.0
					],
					"varname": "sh_lpick1",
					"parameter_enable": 0,
					"hidden": 1,
					"mode": 0,
					"texton": "",
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-42",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						430.0,
						710.0,
						45.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "pick 1"
				}
			},
			{
				"box": {
					"id": "obj-43",
					"maxclass": "live.text",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						480.0,
						680.0,
						40.0,
						15.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "",
					"presentation": 1,
					"presentation_rect": [
						160.0,
						27.0,
						52.0,
						21.0
					],
					"varname": "sh_lpick2",
					"parameter_enable": 0,
					"hidden": 1,
					"mode": 0,
					"texton": "",
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-44",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						480.0,
						710.0,
						45.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "pick 2"
				}
			},
			{
				"box": {
					"id": "obj-45",
					"maxclass": "live.text",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						530.0,
						740.0,
						40.0,
						15.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "",
					"presentation": 1,
					"presentation_rect": [
						160.0,
						27.0,
						52.0,
						21.0
					],
					"varname": "sh_lpick3",
					"parameter_enable": 0,
					"hidden": 1,
					"mode": 0,
					"texton": "",
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-46",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						530.0,
						770.0,
						45.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "pick 3"
				}
			},
			{
				"box": {
					"id": "obj-47",
					"maxclass": "live.text",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						740.0,
						40.0,
						15.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "",
					"presentation": 1,
					"presentation_rect": [
						160.0,
						27.0,
						52.0,
						21.0
					],
					"varname": "sh_lpick4",
					"parameter_enable": 0,
					"hidden": 1,
					"mode": 0,
					"texton": "",
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-48",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						770.0,
						45.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "pick 4"
				}
			},
			{
				"box": {
					"id": "obj-49",
					"maxclass": "live.text",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						630.0,
						740.0,
						40.0,
						15.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "",
					"presentation": 1,
					"presentation_rect": [
						160.0,
						27.0,
						52.0,
						21.0
					],
					"varname": "sh_lpick5",
					"parameter_enable": 0,
					"hidden": 1,
					"mode": 0,
					"texton": "",
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-50",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						630.0,
						770.0,
						45.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "pick 5"
				}
			},
			{
				"box": {
					"id": "obj-51",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						1050.0,
						260.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "route p"
				}
			},
			{
				"box": {
					"id": "obj-52",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						500.0,
						860.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "route p"
				}
			},
			{
				"box": {
					"id": "obj-53",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						1100.0,
						880.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "route p"
				}
			},
			{
				"box": {
					"id": "obj-54",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						600.0,
						860.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "route p"
				}
			},
			{
				"box": {
					"id": "obj-55",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						900.0,
						860.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "route p"
				}
			},
			{
				"box": {
					"id": "obj-56",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						1200.0,
						860.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "route p"
				}
			},
			{
				"box": {
					"id": "obj-57",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 3,
					"patching_rect": [
						40.0,
						1000.0,
						150.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "route getstate statelist"
				}
			},
			{
				"box": {
					"id": "obj-58",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 9,
					"patching_rect": [
						40.0,
						1030.0,
						200.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						""
					],
					"text": "route 0 1 2 3 4 5 6 7"
				}
			},
			{
				"box": {
					"id": "obj-59",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 9,
					"patching_rect": [
						260.0,
						1030.0,
						200.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						""
					],
					"text": "route 0 1 2 3 4 5 6 7"
				}
			},
			{
				"box": {
					"id": "obj-60",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1060.0,
						30.0,
						22.0
					],
					"outlettype": [
						"bang"
					],
					"text": "t b"
				}
			},
			{
				"box": {
					"id": "obj-61",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"patching_rect": [
						40.0,
						1090.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "pattr st0",
					"parameter_enable": 1,
					"varname": "st0",
					"saved_object_attributes": {
						"parameter_enable": 1,
						"parameter_mappable": 0
					},
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "State 0",
							"parameter_shortname": "State 0",
							"parameter_type": 3,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 0,
							"parameter_unitstyle": 1,
							"parameter_invisible": 1
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-62",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1120.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend load 0"
				}
			},
			{
				"box": {
					"id": "obj-63",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						150.0,
						1060.0,
						30.0,
						22.0
					],
					"outlettype": [
						"bang"
					],
					"text": "t b"
				}
			},
			{
				"box": {
					"id": "obj-64",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"patching_rect": [
						150.0,
						1090.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "pattr st1",
					"parameter_enable": 1,
					"varname": "st1",
					"saved_object_attributes": {
						"parameter_enable": 1,
						"parameter_mappable": 0
					},
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "State 1",
							"parameter_shortname": "State 1",
							"parameter_type": 3,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 0,
							"parameter_unitstyle": 1,
							"parameter_invisible": 1
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-65",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						150.0,
						1120.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend load 1"
				}
			},
			{
				"box": {
					"id": "obj-66",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						260.0,
						1060.0,
						30.0,
						22.0
					],
					"outlettype": [
						"bang"
					],
					"text": "t b"
				}
			},
			{
				"box": {
					"id": "obj-67",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"patching_rect": [
						260.0,
						1090.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "pattr st2",
					"parameter_enable": 1,
					"varname": "st2",
					"saved_object_attributes": {
						"parameter_enable": 1,
						"parameter_mappable": 0
					},
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "State 2",
							"parameter_shortname": "State 2",
							"parameter_type": 3,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 0,
							"parameter_unitstyle": 1,
							"parameter_invisible": 1
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-68",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						260.0,
						1120.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend load 2"
				}
			},
			{
				"box": {
					"id": "obj-69",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						370.0,
						1060.0,
						30.0,
						22.0
					],
					"outlettype": [
						"bang"
					],
					"text": "t b"
				}
			},
			{
				"box": {
					"id": "obj-70",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"patching_rect": [
						370.0,
						1090.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "pattr st3",
					"parameter_enable": 1,
					"varname": "st3",
					"saved_object_attributes": {
						"parameter_enable": 1,
						"parameter_mappable": 0
					},
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "State 3",
							"parameter_shortname": "State 3",
							"parameter_type": 3,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 0,
							"parameter_unitstyle": 1,
							"parameter_invisible": 1
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-71",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						370.0,
						1120.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend load 3"
				}
			},
			{
				"box": {
					"id": "obj-72",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						480.0,
						1060.0,
						30.0,
						22.0
					],
					"outlettype": [
						"bang"
					],
					"text": "t b"
				}
			},
			{
				"box": {
					"id": "obj-73",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"patching_rect": [
						480.0,
						1090.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "pattr st4",
					"parameter_enable": 1,
					"varname": "st4",
					"saved_object_attributes": {
						"parameter_enable": 1,
						"parameter_mappable": 0
					},
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "State 4",
							"parameter_shortname": "State 4",
							"parameter_type": 3,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 0,
							"parameter_unitstyle": 1,
							"parameter_invisible": 1
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-74",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						480.0,
						1120.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend load 4"
				}
			},
			{
				"box": {
					"id": "obj-75",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						590.0,
						1060.0,
						30.0,
						22.0
					],
					"outlettype": [
						"bang"
					],
					"text": "t b"
				}
			},
			{
				"box": {
					"id": "obj-76",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"patching_rect": [
						590.0,
						1090.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "pattr st5",
					"parameter_enable": 1,
					"varname": "st5",
					"saved_object_attributes": {
						"parameter_enable": 1,
						"parameter_mappable": 0
					},
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "State 5",
							"parameter_shortname": "State 5",
							"parameter_type": 3,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 0,
							"parameter_unitstyle": 1,
							"parameter_invisible": 1
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-77",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						590.0,
						1120.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend load 5"
				}
			},
			{
				"box": {
					"id": "obj-78",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						700.0,
						1060.0,
						30.0,
						22.0
					],
					"outlettype": [
						"bang"
					],
					"text": "t b"
				}
			},
			{
				"box": {
					"id": "obj-79",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"patching_rect": [
						700.0,
						1090.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "pattr st6",
					"parameter_enable": 1,
					"varname": "st6",
					"saved_object_attributes": {
						"parameter_enable": 1,
						"parameter_mappable": 0
					},
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "State 6",
							"parameter_shortname": "State 6",
							"parameter_type": 3,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 0,
							"parameter_unitstyle": 1,
							"parameter_invisible": 1
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-80",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						700.0,
						1120.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend load 6"
				}
			},
			{
				"box": {
					"id": "obj-81",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						810.0,
						1060.0,
						30.0,
						22.0
					],
					"outlettype": [
						"bang"
					],
					"text": "t b"
				}
			},
			{
				"box": {
					"id": "obj-82",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 3,
					"patching_rect": [
						810.0,
						1090.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "pattr st7",
					"parameter_enable": 1,
					"varname": "st7",
					"saved_object_attributes": {
						"parameter_enable": 1,
						"parameter_mappable": 0
					},
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "State 7",
							"parameter_shortname": "State 7",
							"parameter_type": 3,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 0,
							"parameter_unitstyle": 1,
							"parameter_invisible": 1
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-83",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						810.0,
						1120.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend load 7"
				}
			},
			{
				"box": {
					"id": "obj-84",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 123,
					"patching_rect": [
						40.0,
						760.0,
						1400.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						""
					],
					"text": "route mode order fade inh noise mmode page finh fnoise anchor eqlo eqlg eq1o eq1g eq2o eq2g eqho eqhg eqfo eqfr fes fea fed feh fer aa ad as ar mamt fep fee fca fcd fcr ai ap ae aca acd acr eq3o eq3g eq1q eq2q eq3q eqfol fslope spread sync feamt adrift gain speed amode morder aorder hi ha hp hd hs hr he hca hcd hcr ji ja jp jd js jr je jca jcd jcr ni na np nd ns nr ne nca ncd ncr rate smode hlc hhc hlcs hhcs jlc jhc jlcs jhcs nlc nhc nlcs nhcs harm drift width hpo hps tpos mpos apos shim rvmode rvorder rvpos vwmode vworder vwpos svmode svorder svpos skey sscale pitch"
				}
			},
			{
				"box": {
					"id": "obj-85",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						200.0,
						50.0,
						300.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "defaults mode 0 order 0 fade 40 inh 0 noise 0 mmode 0 finh 100 fnoise 100 anchor 45 eqlo 0 eqlg 0 eq1o 2 eq1g 0 eq2o 4 eq2g 0 eqho 6 eqhg 0 eqfo 7.09 eqfr 0 fes 0 fea 5 fed 600 feh 0.85 fer 200 aa 1 ad 300 as 0 ar 80 mamt 100 fep 1 fee 0 fca 0 fcd 0 fcr 0 ai -60 ap 0 ae -60 aca 0 acd 0 acr 0 eq3o 5 eq3g 0 eq1q 0.83 eq2q 0.83 eq3q 0.83 eqfol 100 fslope 0 spread 1 sync 0 feamt 0 adrift 12 gain 0 speed 0.14 amode 0 morder 0 aorder 0 hi -60 ha 0 hp 0 hd 300 hs 0 hr 2000 he -60 hca 0 hcd 0 hcr 0 ji -60 ja 0 jp 0 jd 300 js 0 jr 2000 je -60 jca 0 jcd 0 jcr 0 ni -60 na 0 np 0 nd 300 ns 0 nr 2000 ne -60 nca 0 ncd 0 ncr 0 rate 1 hlc 20 hhc 20000 hlcs 0 hhcs 0 jlc 20 jhc 20000 jlcs 0 jhcs 0 nlc 20 nhc 20000 nlcs 0 nhcs 0 harm 0 drift 0 width 0 hpo -2 hps 0 tpos 0 mpos 0 apos 0 shim 0 rvmode 0 rvorder 0 rvpos 0 vwmode 0 vworder 0 vwpos 0 svmode 0 svorder 0 svpos 0 skey 0 sscale 0 pitch 0"
				}
			},
			{
				"box": {
					"id": "obj-86",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "Mode",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Mode",
							"parameter_shortname": "Mode",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Drag",
								"Road",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						27.0,
						52.0,
						41.6
					],
					"multiline": 1,
					"num_lines_patching": 3,
					"num_lines_presentation": 3,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-87",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mode"
				}
			},
			{
				"box": {
					"id": "obj-88",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "Order",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Order",
							"parameter_shortname": "Order",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Up",
								"Down",
								"Random"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						84.0,
						52.0,
						13.0
					],
					"multiline": 0,
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-89",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend order"
				}
			},
			{
				"box": {
					"id": "obj-90",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "Inharm Fade",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inharm Fade",
							"parameter_shortname": "Inh Fade",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								40
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						529.5,
						68.95,
						30.0,
						36.0
					],
					"appearance": 0,
					"activedialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"dialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activefgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeneedlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"needlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"panelcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"color": [
						0.0,
						0.0,
						0.0,
						0
					],
					"triangle": 0,
					"showname": 0,
					"shownumber": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-91",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fade"
				}
			},
			{
				"box": {
					"id": "obj-92",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "Inharmonic",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inharmonic",
							"parameter_shortname": "Inharmonic",
							"parameter_type": 0,
							"parameter_mmin": -24,
							"parameter_mmax": 12,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						572.0,
						42.5,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-93",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend inh"
				}
			},
			{
				"box": {
					"id": "obj-94",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "Noise",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise",
							"parameter_shortname": "Noise",
							"parameter_type": 0,
							"parameter_mmin": -24,
							"parameter_mmax": 12,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						572.0,
						58.0,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-95",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend noise"
				}
			},
			{
				"box": {
					"id": "obj-96",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_mmode",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Move Mode",
							"parameter_shortname": "Move Mode",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Drag",
								"Road",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						51.0,
						52.0,
						41.6
					],
					"multiline": 1,
					"num_lines_patching": 3,
					"num_lines_presentation": 3,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-97",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mmode"
				}
			},
			{
				"box": {
					"id": "obj-98",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_page",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Page",
							"parameter_shortname": "Page",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 4,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Body",
								"Shape",
								"Filter",
								"Amp",
								"Random"
							],
							"parameter_invisible": 2
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-99",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend page"
				}
			},
			{
				"box": {
					"id": "obj-100",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_finh",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Follow",
							"parameter_shortname": "Inh Follow",
							"parameter_type": 0,
							"parameter_mmin": 5,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								100
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						572.0,
						95.0,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-101",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend finh"
				}
			},
			{
				"box": {
					"id": "obj-102",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fnoise",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Follow",
							"parameter_shortname": "Nse Follow",
							"parameter_type": 0,
							"parameter_mmin": 5,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								100
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						572.0,
						110.5,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-103",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fnoise"
				}
			},
			{
				"box": {
					"id": "obj-104",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_anchor",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Anchor",
							"parameter_shortname": "Anchor",
							"parameter_type": 1,
							"parameter_mmin": 0,
							"parameter_mmax": 127,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 8,
							"parameter_initial": [
								45
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-105",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend anchor"
				}
			},
			{
				"box": {
					"id": "obj-106",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eqlo",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Low Shelf",
							"parameter_shortname": "Lo Shelf",
							"parameter_type": 0,
							"parameter_mmin": -2,
							"parameter_mmax": 9,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-107",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eqlo"
				}
			},
			{
				"box": {
					"id": "obj-108",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eqlg",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Low Gain",
							"parameter_shortname": "Lo Gain",
							"parameter_type": 0,
							"parameter_mmin": -18,
							"parameter_mmax": 18,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-109",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eqlg"
				}
			},
			{
				"box": {
					"id": "obj-110",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eq1o",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Bump 1",
							"parameter_shortname": "Bump 1",
							"parameter_type": 0,
							"parameter_mmin": -2,
							"parameter_mmax": 9,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								2
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-111",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eq1o"
				}
			},
			{
				"box": {
					"id": "obj-112",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eq1g",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Bump 1 Gain",
							"parameter_shortname": "B1 Gain",
							"parameter_type": 0,
							"parameter_mmin": -18,
							"parameter_mmax": 18,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-113",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eq1g"
				}
			},
			{
				"box": {
					"id": "obj-114",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eq2o",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Bump 2",
							"parameter_shortname": "Bump 2",
							"parameter_type": 0,
							"parameter_mmin": -2,
							"parameter_mmax": 9,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								4
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-115",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eq2o"
				}
			},
			{
				"box": {
					"id": "obj-116",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eq2g",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Bump 2 Gain",
							"parameter_shortname": "B2 Gain",
							"parameter_type": 0,
							"parameter_mmin": -18,
							"parameter_mmax": 18,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-117",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eq2g"
				}
			},
			{
				"box": {
					"id": "obj-118",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eqho",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "High Shelf",
							"parameter_shortname": "Hi Shelf",
							"parameter_type": 0,
							"parameter_mmin": -2,
							"parameter_mmax": 9,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								6
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-119",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eqho"
				}
			},
			{
				"box": {
					"id": "obj-120",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eqhg",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "High Gain",
							"parameter_shortname": "Hi Gain",
							"parameter_type": 0,
							"parameter_mmin": -18,
							"parameter_mmax": 18,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-121",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eqhg"
				}
			},
			{
				"box": {
					"id": "obj-122",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eqfo",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Filter",
							"parameter_shortname": "Filter",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 10,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								7.09
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-123",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eqfo"
				}
			},
			{
				"box": {
					"id": "obj-124",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eqfr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Resonance",
							"parameter_shortname": "Res",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-125",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eqfr"
				}
			},
			{
				"box": {
					"id": "obj-126",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fes",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv Initial",
							"parameter_shortname": "FE Init",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-127",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fes"
				}
			},
			{
				"box": {
					"id": "obj-128",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fea",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv Attack",
							"parameter_shortname": "FE Att",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								5
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						586.0,
						136.0,
						58.5,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-129",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fea"
				}
			},
			{
				"box": {
					"id": "obj-130",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fed",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv Decay",
							"parameter_shortname": "FE Dec",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								600
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						647.5,
						136.0,
						58.5,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-131",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fed"
				}
			},
			{
				"box": {
					"id": "obj-132",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_feh",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv Sustain",
							"parameter_shortname": "FE Sus",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0.85
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						586.0,
						148.0,
						58.5,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-133",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend feh"
				}
			},
			{
				"box": {
					"id": "obj-134",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fer",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv Release",
							"parameter_shortname": "FE Rel",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								200
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						647.5,
						148.0,
						58.5,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-135",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fer"
				}
			},
			{
				"box": {
					"id": "obj-136",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_aa",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Attack",
							"parameter_shortname": "Amp Att",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								1
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						584.5,
						136.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-137",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend aa"
				}
			},
			{
				"box": {
					"id": "obj-138",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ad",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Decay",
							"parameter_shortname": "Amp Dec",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								300
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						646.75,
						136.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-139",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ad"
				}
			},
			{
				"box": {
					"id": "obj-140",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_as",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Sustain",
							"parameter_shortname": "Amp Sus",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						584.5,
						148.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-141",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend as"
				}
			},
			{
				"box": {
					"id": "obj-142",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ar",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Release",
							"parameter_shortname": "Amp Rel",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								80
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						646.75,
						148.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-143",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ar"
				}
			},
			{
				"box": {
					"id": "obj-144",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_mamt",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Move Amount",
							"parameter_shortname": "Move Amt",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 200,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								100
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						645.5,
						27.0,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-145",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mamt"
				}
			},
			{
				"box": {
					"id": "obj-146",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fep",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv Peak",
							"parameter_shortname": "FE Peak",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								1
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-147",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fep"
				}
			},
			{
				"box": {
					"id": "obj-148",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						910.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fee",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv End",
							"parameter_shortname": "FE End",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-149",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						965.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fee"
				}
			},
			{
				"box": {
					"id": "obj-150",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fca",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv Att Bend",
							"parameter_shortname": "FE A Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-151",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fca"
				}
			},
			{
				"box": {
					"id": "obj-152",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fcd",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv Dec Bend",
							"parameter_shortname": "FE D Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-153",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fcd"
				}
			},
			{
				"box": {
					"id": "obj-154",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fcr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv Rel Bend",
							"parameter_shortname": "FE R Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-155",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fcr"
				}
			},
			{
				"box": {
					"id": "obj-156",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ai",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Initial",
							"parameter_shortname": "Amp Init",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								-60
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-157",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ai"
				}
			},
			{
				"box": {
					"id": "obj-158",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ap",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Peak",
							"parameter_shortname": "Amp Peak",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-159",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ap"
				}
			},
			{
				"box": {
					"id": "obj-160",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ae",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp End",
							"parameter_shortname": "Amp End",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								-60
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-161",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ae"
				}
			},
			{
				"box": {
					"id": "obj-162",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_aca",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Att Bend",
							"parameter_shortname": "Amp A Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-163",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend aca"
				}
			},
			{
				"box": {
					"id": "obj-164",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_acd",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Dec Bend",
							"parameter_shortname": "Amp D Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-165",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend acd"
				}
			},
			{
				"box": {
					"id": "obj-166",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_acr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Rel Bend",
							"parameter_shortname": "Amp R Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-167",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend acr"
				}
			},
			{
				"box": {
					"id": "obj-168",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eq3o",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Bump 3",
							"parameter_shortname": "Bump 3",
							"parameter_type": 0,
							"parameter_mmin": -2,
							"parameter_mmax": 9,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								5
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-169",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eq3o"
				}
			},
			{
				"box": {
					"id": "obj-170",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eq3g",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Bump 3 Gain",
							"parameter_shortname": "B3 Gain",
							"parameter_type": 0,
							"parameter_mmin": -18,
							"parameter_mmax": 18,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-171",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eq3g"
				}
			},
			{
				"box": {
					"id": "obj-172",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eq1q",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Bump 1 Q",
							"parameter_shortname": "B1 Q",
							"parameter_type": 0,
							"parameter_mmin": 0.3,
							"parameter_mmax": 6,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0.83
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-173",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eq1q"
				}
			},
			{
				"box": {
					"id": "obj-174",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eq2q",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Bump 2 Q",
							"parameter_shortname": "B2 Q",
							"parameter_type": 0,
							"parameter_mmin": 0.3,
							"parameter_mmax": 6,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0.83
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-175",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eq2q"
				}
			},
			{
				"box": {
					"id": "obj-176",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eq3q",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Bump 3 Q",
							"parameter_shortname": "B3 Q",
							"parameter_type": 0,
							"parameter_mmin": 0.3,
							"parameter_mmax": 6,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0.83
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-177",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eq3q"
				}
			},
			{
				"box": {
					"id": "obj-178",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_eqfol",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "EQ Follow",
							"parameter_shortname": "EQ Follow",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								100
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						40.0,
						58.0,
						11.0
					],
					"orientation": 1,
					"showname": 0,
					"shownumber": 0,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-179",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend eqfol"
				}
			},
			{
				"box": {
					"id": "obj-180",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fslope",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Filter Slope",
							"parameter_shortname": "Slope",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-181",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						1075.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fslope"
				}
			},
			{
				"box": {
					"id": "obj-182",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_spread",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Spread",
							"parameter_shortname": "Spread",
							"parameter_type": 0,
							"parameter_mmin": 0.3,
							"parameter_mmax": 4,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								1
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-183",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend spread"
				}
			},
			{
				"box": {
					"id": "obj-184",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_sync",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Sync",
							"parameter_shortname": "Sync",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						645.5,
						58.0,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-185",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend sync"
				}
			},
			{
				"box": {
					"id": "obj-186",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_feamt",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Fenv Amount",
							"parameter_shortname": "FE Amount",
							"parameter_type": 0,
							"parameter_mmin": -6,
							"parameter_mmax": 6,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-187",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend feamt"
				}
			},
			{
				"box": {
					"id": "obj-188",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_adrift",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Drift",
							"parameter_shortname": "Amp Drift",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 24,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								12
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-189",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend adrift"
				}
			},
			{
				"box": {
					"id": "obj-190",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_gain",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Gain",
							"parameter_shortname": "Gain",
							"parameter_type": 0,
							"parameter_mmin": -70,
							"parameter_mmax": 18,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							],
							"parameter_exponent": 0.5656
						}
					},
					"presentation": 1,
					"presentation_rect": [
						645.5,
						146.0,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-191",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend gain"
				}
			},
			{
				"box": {
					"id": "obj-192",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_speed",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Speed",
							"parameter_shortname": "Speed",
							"parameter_type": 0,
							"parameter_mmin": 0.05,
							"parameter_mmax": 0.4,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0.14
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-193",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend speed"
				}
			},
			{
				"box": {
					"id": "obj-194",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_amode",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Mode",
							"parameter_shortname": "Amp Mode",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Drag",
								"Road",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						75.0,
						52.0,
						41.6
					],
					"multiline": 1,
					"num_lines_patching": 3,
					"num_lines_presentation": 3,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-195",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend amode"
				}
			},
			{
				"box": {
					"id": "obj-196",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_morder",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Move Order",
							"parameter_shortname": "Mv Order",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Up",
								"Down",
								"Random"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						108.0,
						52.0,
						13.0
					],
					"multiline": 0,
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-197",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend morder"
				}
			},
			{
				"box": {
					"id": "obj-198",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_aorder",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Order",
							"parameter_shortname": "Amp Order",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Up",
								"Down",
								"Random"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						132.0,
						52.0,
						13.0
					],
					"multiline": 0,
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-199",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend aorder"
				}
			},
			{
				"box": {
					"id": "obj-200",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hi",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Initial",
							"parameter_shortname": "H Init",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								-60
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-201",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hi"
				}
			},
			{
				"box": {
					"id": "obj-202",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ha",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Attack",
							"parameter_shortname": "H Att",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								0
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						164.0,
						124.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-203",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ha"
				}
			},
			{
				"box": {
					"id": "obj-204",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hp",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Peak",
							"parameter_shortname": "H Peak",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-205",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hp"
				}
			},
			{
				"box": {
					"id": "obj-206",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hd",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Decay",
							"parameter_shortname": "H Dec",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								300
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						226.25,
						124.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-207",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hd"
				}
			},
			{
				"box": {
					"id": "obj-208",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hs",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Sustain",
							"parameter_shortname": "H Sus",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						164.0,
						136.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-209",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hs"
				}
			},
			{
				"box": {
					"id": "obj-210",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Release",
							"parameter_shortname": "H Rel",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								2000
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						226.25,
						136.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-211",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hr"
				}
			},
			{
				"box": {
					"id": "obj-212",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_he",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm End",
							"parameter_shortname": "H End",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								-60
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-213",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						1185.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend he"
				}
			},
			{
				"box": {
					"id": "obj-214",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hca",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Att Bend",
							"parameter_shortname": "H A Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-215",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hca"
				}
			},
			{
				"box": {
					"id": "obj-216",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hcd",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Dec Bend",
							"parameter_shortname": "H D Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-217",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hcd"
				}
			},
			{
				"box": {
					"id": "obj-218",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hcr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Rel Bend",
							"parameter_shortname": "H R Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-219",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hcr"
				}
			},
			{
				"box": {
					"id": "obj-220",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ji",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Initial",
							"parameter_shortname": "I Init",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								-60
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-221",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ji"
				}
			},
			{
				"box": {
					"id": "obj-222",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ja",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Attack",
							"parameter_shortname": "I Att",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								0
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						299.5,
						124.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-223",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ja"
				}
			},
			{
				"box": {
					"id": "obj-224",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_jp",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Peak",
							"parameter_shortname": "I Peak",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-225",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend jp"
				}
			},
			{
				"box": {
					"id": "obj-226",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_jd",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Decay",
							"parameter_shortname": "I Dec",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								300
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						361.75,
						124.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-227",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend jd"
				}
			},
			{
				"box": {
					"id": "obj-228",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_js",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Sustain",
							"parameter_shortname": "I Sus",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						299.5,
						136.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-229",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend js"
				}
			},
			{
				"box": {
					"id": "obj-230",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_jr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Release",
							"parameter_shortname": "I Rel",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								2000
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						361.75,
						136.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-231",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend jr"
				}
			},
			{
				"box": {
					"id": "obj-232",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_je",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh End",
							"parameter_shortname": "I End",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								-60
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-233",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend je"
				}
			},
			{
				"box": {
					"id": "obj-234",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_jca",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Att Bend",
							"parameter_shortname": "I A Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-235",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend jca"
				}
			},
			{
				"box": {
					"id": "obj-236",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_jcd",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Dec Bend",
							"parameter_shortname": "I D Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-237",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend jcd"
				}
			},
			{
				"box": {
					"id": "obj-238",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_jcr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Rel Bend",
							"parameter_shortname": "I R Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-239",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend jcr"
				}
			},
			{
				"box": {
					"id": "obj-240",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ni",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Initial",
							"parameter_shortname": "N Init",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								-60
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-241",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ni"
				}
			},
			{
				"box": {
					"id": "obj-242",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_na",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Attack",
							"parameter_shortname": "N Att",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								0
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						435.0,
						124.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-243",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend na"
				}
			},
			{
				"box": {
					"id": "obj-244",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1240.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_np",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Peak",
							"parameter_shortname": "N Peak",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-245",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						1295.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend np"
				}
			},
			{
				"box": {
					"id": "obj-246",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_nd",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Decay",
							"parameter_shortname": "N Dec",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								300
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						497.25,
						124.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-247",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend nd"
				}
			},
			{
				"box": {
					"id": "obj-248",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ns",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Sustain",
							"parameter_shortname": "N Sus",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						435.0,
						136.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-249",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ns"
				}
			},
			{
				"box": {
					"id": "obj-250",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_nr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Release",
							"parameter_shortname": "N Rel",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 10000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								2000
							],
							"parameter_exponent": 3.5,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						497.25,
						136.0,
						59.25,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-251",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend nr"
				}
			},
			{
				"box": {
					"id": "obj-252",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ne",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise End",
							"parameter_shortname": "N End",
							"parameter_type": 0,
							"parameter_mmin": -60,
							"parameter_mmax": 0,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								-60
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-253",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ne"
				}
			},
			{
				"box": {
					"id": "obj-254",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_nca",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Att Bend",
							"parameter_shortname": "N A Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-255",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend nca"
				}
			},
			{
				"box": {
					"id": "obj-256",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ncd",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Dec Bend",
							"parameter_shortname": "N D Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-257",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ncd"
				}
			},
			{
				"box": {
					"id": "obj-258",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_ncr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Rel Bend",
							"parameter_shortname": "N R Bend",
							"parameter_type": 0,
							"parameter_mmin": -1,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-259",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend ncr"
				}
			},
			{
				"box": {
					"id": "obj-260",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rate",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Move Speed",
							"parameter_shortname": "Rate",
							"parameter_type": 0,
							"parameter_mmin": 0.35,
							"parameter_mmax": 2.8,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								1.0
							],
							"parameter_exponent": 1.914
						}
					},
					"presentation": 1,
					"presentation_rect": [
						645.5,
						42.5,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-261",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rate"
				}
			},
			{
				"box": {
					"id": "obj-262",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_smode",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Sound Gesture",
							"parameter_shortname": "Gesture",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Wheel",
								"Sweep"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-263",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend smode"
				}
			},
			{
				"box": {
					"id": "obj-264",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hlc",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Low Cut",
							"parameter_shortname": "H Lo Cut",
							"parameter_type": 0,
							"parameter_mmin": 20,
							"parameter_mmax": 20000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								20
							],
							"parameter_exponent": 3.0,
							"parameter_units": "%.0f"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						164.0,
						148.0,
						34.2,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-265",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hlc"
				}
			},
			{
				"box": {
					"id": "obj-266",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hhc",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm High Cut",
							"parameter_shortname": "H Hi Cut",
							"parameter_type": 0,
							"parameter_mmin": 20,
							"parameter_mmax": 20000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								20000
							],
							"parameter_exponent": 3.0,
							"parameter_units": "%.0f"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						226.25,
						148.0,
						34.2,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-267",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hhc"
				}
			},
			{
				"box": {
					"id": "obj-268",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hlcs",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm Low Cut Slope",
							"parameter_shortname": "H Lo Slope",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-269",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hlcs"
				}
			},
			{
				"box": {
					"id": "obj-270",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hhcs",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harm High Cut Slope",
							"parameter_shortname": "H Hi Slope",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-271",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hhcs"
				}
			},
			{
				"box": {
					"id": "obj-272",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_jlc",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Low Cut",
							"parameter_shortname": "I Lo Cut",
							"parameter_type": 0,
							"parameter_mmin": 20,
							"parameter_mmax": 20000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								20
							],
							"parameter_exponent": 3.0,
							"parameter_units": "%.0f"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						299.5,
						148.0,
						34.2,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-273",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend jlc"
				}
			},
			{
				"box": {
					"id": "obj-274",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_jhc",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh High Cut",
							"parameter_shortname": "I Hi Cut",
							"parameter_type": 0,
							"parameter_mmin": 20,
							"parameter_mmax": 20000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								20000
							],
							"parameter_exponent": 3.0,
							"parameter_units": "%.0f"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						361.75,
						148.0,
						34.2,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-275",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend jhc"
				}
			},
			{
				"box": {
					"id": "obj-276",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1350.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_jlcs",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh Low Cut Slope",
							"parameter_shortname": "I Lo Slope",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-277",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						1405.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend jlcs"
				}
			},
			{
				"box": {
					"id": "obj-278",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_jhcs",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Inh High Cut Slope",
							"parameter_shortname": "I Hi Slope",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-279",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend jhcs"
				}
			},
			{
				"box": {
					"id": "obj-280",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_nlc",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Low Cut",
							"parameter_shortname": "N Lo Cut",
							"parameter_type": 0,
							"parameter_mmin": 20,
							"parameter_mmax": 20000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								20
							],
							"parameter_exponent": 3.0,
							"parameter_units": "%.0f"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						435.0,
						148.0,
						34.2,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-281",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend nlc"
				}
			},
			{
				"box": {
					"id": "obj-282",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_nhc",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise High Cut",
							"parameter_shortname": "N Hi Cut",
							"parameter_type": 0,
							"parameter_mmin": 20,
							"parameter_mmax": 20000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								20000
							],
							"parameter_exponent": 3.0,
							"parameter_units": "%.0f"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						497.25,
						148.0,
						34.2,
						9.5
					],
					"appearance": 0,
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeslidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetricolor2": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"lcdbgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"inactivelcdcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-283",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend nhc"
				}
			},
			{
				"box": {
					"id": "obj-284",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_nlcs",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise Low Cut Slope",
							"parameter_shortname": "N Lo Slope",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-285",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend nlcs"
				}
			},
			{
				"box": {
					"id": "obj-286",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_nhcs",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Noise High Cut Slope",
							"parameter_shortname": "N Hi Slope",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-287",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend nhcs"
				}
			},
			{
				"box": {
					"id": "obj-288",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_harm",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harmonic",
							"parameter_shortname": "Harmonic",
							"parameter_type": 0,
							"parameter_mmin": -24,
							"parameter_mmax": 12,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 4,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						572.0,
						27.0,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-289",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend harm"
				}
			},
			{
				"box": {
					"id": "obj-290",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_drift",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Drift",
							"parameter_shortname": "Drift",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 50,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								0
							],
							"parameter_exponent": 1.7565,
							"parameter_units": "%.1f ct"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						645.5,
						95.0,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-291",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend drift"
				}
			},
			{
				"box": {
					"id": "obj-292",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_width",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Width",
							"parameter_shortname": "Width",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						645.5,
						110.5,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-293",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend width"
				}
			},
			{
				"box": {
					"id": "obj-294",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hpo",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "High-pass",
							"parameter_shortname": "High-pass",
							"parameter_type": 0,
							"parameter_mmin": -2,
							"parameter_mmax": 10,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								-2
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-295",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hpo"
				}
			},
			{
				"box": {
					"id": "obj-296",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_hps",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "High-pass Slope",
							"parameter_shortname": "HP Slope",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-297",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend hps"
				}
			},
			{
				"box": {
					"id": "obj-298",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_tpos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Timbre Position",
							"parameter_shortname": "T Pos",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						529.5,
						28.95,
						30.0,
						36.0
					],
					"appearance": 0,
					"activedialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"dialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activefgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeneedlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"needlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"panelcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"color": [
						0.0,
						0.0,
						0.0,
						0
					],
					"triangle": 0,
					"showname": 0,
					"shownumber": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-299",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend tpos"
				}
			},
			{
				"box": {
					"id": "obj-300",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_mpos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Pitch Mod Position",
							"parameter_shortname": "PM Pos",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						529.5,
						52.95,
						30.0,
						36.0
					],
					"appearance": 0,
					"activedialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"dialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activefgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeneedlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"needlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"panelcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"color": [
						0.0,
						0.0,
						0.0,
						0
					],
					"triangle": 0,
					"showname": 0,
					"shownumber": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-301",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mpos"
				}
			},
			{
				"box": {
					"id": "obj-302",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_apos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Position",
							"parameter_shortname": "Amp Pos",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						529.5,
						76.95,
						30.0,
						36.0
					],
					"appearance": 0,
					"activedialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"dialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activefgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeneedlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"needlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"panelcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"color": [
						0.0,
						0.0,
						0.0,
						0
					],
					"triangle": 0,
					"showname": 0,
					"shownumber": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-303",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend apos"
				}
			},
			{
				"box": {
					"id": "obj-304",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_shim",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Shimmer",
							"parameter_shortname": "Shimmer",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 50,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								0
							],
							"parameter_exponent": 2.3219,
							"parameter_units": "%.1f ct"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						645.5,
						126.0,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-305",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend shim"
				}
			},
			{
				"box": {
					"id": "obj-306",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvmode",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Mode",
							"parameter_shortname": "Rv Mode",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Drag",
								"Road",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						27.0,
						52.0,
						41.6
					],
					"multiline": 1,
					"num_lines_patching": 3,
					"num_lines_presentation": 3,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-307",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvmode"
				}
			},
			{
				"box": {
					"id": "obj-308",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1460.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvorder",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Order",
							"parameter_shortname": "Rv Order",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Up",
								"Down",
								"Random"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						84.0,
						52.0,
						13.0
					],
					"multiline": 0,
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-309",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						1515.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvorder"
				}
			},
			{
				"box": {
					"id": "obj-310",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1570.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvpos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Position",
							"parameter_shortname": "Rv Pos",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						529.5,
						28.95,
						30.0,
						36.0
					],
					"appearance": 0,
					"activedialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"dialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activefgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeneedlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"needlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"panelcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"color": [
						0.0,
						0.0,
						0.0,
						0
					],
					"triangle": 0,
					"showname": 0,
					"shownumber": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-311",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1625.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvpos"
				}
			},
			{
				"box": {
					"id": "obj-312",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1570.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vwmode",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Mode",
							"parameter_shortname": "Vw Mode",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Drag",
								"Road",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						51.0,
						52.0,
						41.6
					],
					"multiline": 1,
					"num_lines_patching": 3,
					"num_lines_presentation": 3,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-313",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1625.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vwmode"
				}
			},
			{
				"box": {
					"id": "obj-314",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1570.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vworder",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Order",
							"parameter_shortname": "Vw Order",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Up",
								"Down",
								"Random"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						108.0,
						52.0,
						13.0
					],
					"multiline": 0,
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-315",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1625.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vworder"
				}
			},
			{
				"box": {
					"id": "obj-316",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1570.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vwpos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Position",
							"parameter_shortname": "Vw Pos",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						529.5,
						52.95,
						30.0,
						36.0
					],
					"appearance": 0,
					"activedialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"dialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activefgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeneedlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"needlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"panelcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"color": [
						0.0,
						0.0,
						0.0,
						0
					],
					"triangle": 0,
					"showname": 0,
					"shownumber": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-317",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1625.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vwpos"
				}
			},
			{
				"box": {
					"id": "obj-318",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1570.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svmode",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Mode",
							"parameter_shortname": "FM Mode",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Drag",
								"Road",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						75.0,
						52.0,
						41.6
					],
					"multiline": 1,
					"num_lines_patching": 3,
					"num_lines_presentation": 3,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-319",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1625.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svmode"
				}
			},
			{
				"box": {
					"id": "obj-320",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1570.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svorder",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Order",
							"parameter_shortname": "FM Order",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Up",
								"Down",
								"Random"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						160.0,
						132.0,
						52.0,
						13.0
					],
					"multiline": 0,
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"bgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activebgoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activetextoncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"spacing_x": 0.0,
					"spacing_y": 0.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-321",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1625.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svorder"
				}
			},
			{
				"box": {
					"id": "obj-322",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1570.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svpos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Position",
							"parameter_shortname": "FM Pos",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								0
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						529.5,
						76.95,
						30.0,
						36.0
					],
					"appearance": 0,
					"activedialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"dialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activefgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fgdialcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"activeneedlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"needlecolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"bordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"panelcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"color": [
						0.0,
						0.0,
						0.0,
						0
					],
					"triangle": 0,
					"showname": 0,
					"shownumber": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-323",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1625.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svpos"
				}
			},
			{
				"box": {
					"id": "obj-324",
					"maxclass": "live.menu",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1570.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_skey",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Key",
							"parameter_shortname": "Key",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 11,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"C",
								"C#",
								"D",
								"D#",
								"E",
								"F",
								"F#",
								"G",
								"G#",
								"A",
								"A#",
								"B"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						529.0,
						71.0,
						31.0,
						12.0
					],
					"bgcolor": [
						0.06274509803921569,
						0.058823529411764705,
						0.06666666666666667,
						1.0
					],
					"activebgcolor": [
						0.06274509803921569,
						0.058823529411764705,
						0.06666666666666667,
						1.0
					],
					"bordercolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.5411764705882353,
						0.5450980392156862,
						0.5490196078431373,
						1.0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-325",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1625.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend skey"
				}
			},
			{
				"box": {
					"id": "obj-326",
					"maxclass": "live.menu",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1570.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_sscale",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Scale",
							"parameter_shortname": "Scale",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 7,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"off",
								"maj",
								"min",
								"dor",
								"mixo",
								"pent+",
								"pent-",
								"chrom"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						529.0,
						87.0,
						31.0,
						12.0
					],
					"bgcolor": [
						0.06274509803921569,
						0.058823529411764705,
						0.06666666666666667,
						1.0
					],
					"activebgcolor": [
						0.06274509803921569,
						0.058823529411764705,
						0.06666666666666667,
						1.0
					],
					"bordercolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"tricolor": [
						0.5411764705882353,
						0.5450980392156862,
						0.5490196078431373,
						1.0
					],
					"fontname": "Menlo",
					"fontsize": 6.0,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-327",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1625.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend sscale"
				}
			},
			{
				"box": {
					"id": "obj-328",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1570.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_pitch",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Pitch",
							"parameter_shortname": "Pitch",
							"parameter_type": 0,
							"parameter_mmin": -48,
							"parameter_mmax": 48,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								0
							],
							"parameter_units": "%.1f st"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						572.0,
						146.0,
						64.5,
						14.0
					],
					"showname": 0,
					"shownumber": 1,
					"relative": 0,
					"slidercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"textcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"trioncolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"tribordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"modulationcolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"orientation": 1
				}
			},
			{
				"box": {
					"id": "obj-329",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1625.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend pitch"
				}
			},
			{
				"box": {
					"id": "obj-32",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1010.0,
						680.0,
						94.0,
						55.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						567.0,
						69.0,
						94.0,
						55.0
					],
					"varname": "sh_amenu",
					"filename": "sshaper.anchor.js",
					"parameter_enable": 0,
					"border": 0,
					"background": 0,
					"hidden": 1,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-330",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 6,
					"patching_rect": [
						1050.0,
						1200.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						"",
						"",
						"",
						""
					],
					"text": "sel 0 1 2 3 4"
				}
			},
			{
				"box": {
					"id": "obj-331",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1050.0,
						1290.0,
						80.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "thispatcher"
				}
			},
			{
				"box": {
					"id": "obj-332",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						1050.0,
						1230.0,
						300.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "script show sh_line, script show sh_lanes, script show sh_rcol, script show sh_tone, script show sh_anchorbtn, script show sh_harm, script show Inharmonic, script show Noise, script show sh_finh, script show sh_fnoise, script show sh_mamt, script show sh_rate, script show sh_sync, script show sh_drift, script show sh_width, script show sh_shim, script show sh_gain, script show sh_pitch, script hide sh_aa, script hide sh_ad, script hide sh_amp, script hide sh_ar, script hide sh_as, script hide sh_astrip, script hide sh_eq, script hide sh_eqfol, script hide sh_fea, script hide sh_fed, script hide sh_feh, script hide sh_fenv, script hide sh_fer, script hide sh_follow, script hide sh_fstrip, script hide sh_ha, script hide sh_hd, script hide sh_hhc, script hide sh_hlc, script hide sh_hr, script hide sh_hs, script hide sh_ja, script hide sh_jd, script hide sh_jhc, script hide sh_jlc, script hide sh_jr, script hide sh_js, script hide sh_na, script hide sh_nd, script hide sh_nhc, script hide sh_nlc, script hide sh_nr, script hide sh_ns, script hide sh_random"
				}
			},
			{
				"box": {
					"id": "obj-333",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						1370.0,
						1230.0,
						300.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "script show sh_line, script show sh_lanes, script show sh_rcol, script show sh_tone, script show sh_anchorbtn, script show sh_harm, script show Inharmonic, script show Noise, script show sh_finh, script show sh_fnoise, script show sh_mamt, script show sh_rate, script show sh_sync, script show sh_drift, script show sh_width, script show sh_shim, script show sh_gain, script show sh_pitch, script hide sh_aa, script hide sh_ad, script hide sh_amp, script hide sh_ar, script hide sh_as, script hide sh_astrip, script hide sh_eq, script hide sh_eqfol, script hide sh_fea, script hide sh_fed, script hide sh_feh, script hide sh_fenv, script hide sh_fer, script hide sh_follow, script hide sh_fstrip, script hide sh_ha, script hide sh_hd, script hide sh_hhc, script hide sh_hlc, script hide sh_hr, script hide sh_hs, script hide sh_ja, script hide sh_jd, script hide sh_jhc, script hide sh_jlc, script hide sh_jr, script hide sh_js, script hide sh_na, script hide sh_nd, script hide sh_nhc, script hide sh_nlc, script hide sh_nr, script hide sh_ns, script hide sh_random"
				}
			},
			{
				"box": {
					"id": "obj-334",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						1690.0,
						1230.0,
						300.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "script show sh_follow, script show sh_eq, script show sh_fenv, script show sh_fstrip, script show sh_eqfol, script show sh_fea, script show sh_fed, script show sh_feh, script show sh_fer, script hide Inharmonic, script hide Noise, script hide sh_aa, script hide sh_ad, script hide sh_amp, script hide sh_anchorbtn, script hide sh_ar, script hide sh_as, script hide sh_astrip, script hide sh_drift, script hide sh_finh, script hide sh_fnoise, script hide sh_gain, script hide sh_ha, script hide sh_harm, script hide sh_hd, script hide sh_hhc, script hide sh_hlc, script hide sh_hr, script hide sh_hs, script hide sh_ja, script hide sh_jd, script hide sh_jhc, script hide sh_jlc, script hide sh_jr, script hide sh_js, script hide sh_lanes, script hide sh_line, script hide sh_mamt, script hide sh_na, script hide sh_nd, script hide sh_nhc, script hide sh_nlc, script hide sh_nr, script hide sh_ns, script hide sh_pitch, script hide sh_random, script hide sh_rate, script hide sh_rcol, script hide sh_shim, script hide sh_sync, script hide sh_tone, script hide sh_width"
				}
			},
			{
				"box": {
					"id": "obj-335",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						2010.0,
						1230.0,
						300.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "script show sh_amp, script show sh_astrip, script show sh_ha, script show sh_hd, script show sh_hs, script show sh_hr, script show sh_ja, script show sh_jd, script show sh_js, script show sh_jr, script show sh_na, script show sh_nd, script show sh_ns, script show sh_nr, script show sh_aa, script show sh_ad, script show sh_as, script show sh_ar, script show sh_hlc, script show sh_hhc, script show sh_jlc, script show sh_jhc, script show sh_nlc, script show sh_nhc, script hide Inharmonic, script hide Noise, script hide sh_anchorbtn, script hide sh_drift, script hide sh_eq, script hide sh_eqfol, script hide sh_fea, script hide sh_fed, script hide sh_feh, script hide sh_fenv, script hide sh_fer, script hide sh_finh, script hide sh_fnoise, script hide sh_follow, script hide sh_fstrip, script hide sh_gain, script hide sh_harm, script hide sh_lanes, script hide sh_line, script hide sh_mamt, script hide sh_pitch, script hide sh_random, script hide sh_rate, script hide sh_rcol, script hide sh_shim, script hide sh_sync, script hide sh_tone, script hide sh_width"
				}
			},
			{
				"box": {
					"id": "obj-336",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						2330.0,
						1230.0,
						300.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "script show sh_tone, script show sh_random, script show sh_anchorbtn, script show sh_harm, script show Inharmonic, script show Noise, script show sh_finh, script show sh_fnoise, script show sh_mamt, script show sh_rate, script show sh_sync, script show sh_drift, script show sh_width, script show sh_shim, script show sh_gain, script show sh_pitch, script hide sh_aa, script hide sh_ad, script hide sh_amp, script hide sh_ar, script hide sh_as, script hide sh_astrip, script hide sh_eq, script hide sh_eqfol, script hide sh_fea, script hide sh_fed, script hide sh_feh, script hide sh_fenv, script hide sh_fer, script hide sh_follow, script hide sh_fstrip, script hide sh_ha, script hide sh_hd, script hide sh_hhc, script hide sh_hlc, script hide sh_hr, script hide sh_hs, script hide sh_ja, script hide sh_jd, script hide sh_jhc, script hide sh_jlc, script hide sh_jr, script hide sh_js, script hide sh_lanes, script hide sh_line, script hide sh_na, script hide sh_nd, script hide sh_nhc, script hide sh_nlc, script hide sh_nr, script hide sh_ns, script hide sh_rcol"
				}
			},
			{
				"box": {
					"id": "obj-338",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 3,
					"patching_rect": [
						1300.0,
						480.0,
						80.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "route on off"
				}
			},
			{
				"box": {
					"id": "obj-339",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						520.0,
						300.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "script hide sh_line, script hide sh_lanes, script hide sh_rcol, script hide sh_tone, script hide sh_anchorbtn, script hide sh_harm, script hide Inharmonic, script hide Noise, script hide sh_finh, script hide sh_fnoise, script hide sh_mamt, script hide sh_rate, script hide sh_sync, script hide sh_drift, script hide sh_width, script hide sh_shim, script hide sh_gain, script hide sh_pitch, script hide sh_follow, script hide sh_eq, script hide sh_fenv, script hide sh_fstrip, script hide sh_eqfol, script hide sh_fea, script hide sh_fed, script hide sh_feh, script hide sh_fer, script hide sh_amp, script hide sh_astrip, script hide sh_ha, script hide sh_hd, script hide sh_hs, script hide sh_hr, script hide sh_ja, script hide sh_jd, script hide sh_js, script hide sh_jr, script hide sh_na, script hide sh_nd, script hide sh_ns, script hide sh_nr, script hide sh_aa, script hide sh_ad, script hide sh_as, script hide sh_ar, script hide sh_hlc, script hide sh_hhc, script hide sh_jlc, script hide sh_jhc, script hide sh_nlc, script hide sh_nhc, script hide sh_random, script hide sh_hdr, script hide sh_amode, script hide sh_aorder, script hide sh_apos, script hide Inharm Fade, script hide sh_mmode, script hide Mode, script hide sh_morder, script hide sh_mpos, script hide Order, script hide sh_rvmode, script hide sh_rvorder, script hide sh_rvpos, script hide sh_skey, script hide sh_sscale, script hide sh_svmode, script hide sh_svorder, script hide sh_svpos, script hide sh_tpos, script hide sh_vwmode, script hide sh_vworder, script hide sh_vwpos, script hide sh_lpick0, script hide sh_lpick1, script hide sh_lpick2, script hide sh_lpick3, script hide sh_lpick4, script hide sh_lpick5, script show sh_show"
				}
			},
			{
				"box": {
					"id": "obj-340",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						560.0,
						200.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "script hide sh_show, script show sh_hdr"
				}
			},
			{
				"box": {
					"id": "obj-341",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						600.0,
						40.0,
						22.0
					],
					"outlettype": [
						"bang",
						"bang"
					],
					"text": "t b b"
				}
			},
			{
				"box": {
					"id": "obj-337",
					"maxclass": "sshaper.show",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						300.0,
						560.0,
						161.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						4.0,
						560.0,
						161.0
					],
					"varname": "sh_show",
					"hidden": 1,
					"ignoreclick": 1,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep it (a new point on its line), let go in the middle to keep nothing. On PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit (COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			}
		],
		"lines": [
			{
				"patchline": {
					"source": [
						"obj-1",
						0
					],
					"destination": [
						"obj-2",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						1
					],
					"destination": [
						"obj-2",
						1
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-3",
						0
					],
					"destination": [
						"obj-4",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-4",
						0
					],
					"destination": [
						"obj-5",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-5",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-6",
						0
					],
					"destination": [
						"obj-7",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						0
					],
					"destination": [
						"obj-8",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-8",
						0
					],
					"destination": [
						"obj-9",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						0
					],
					"destination": [
						"obj-10",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-10",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						2
					],
					"destination": [
						"obj-11",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-11",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						3
					],
					"destination": [
						"obj-12",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-12",
						0
					],
					"destination": [
						"obj-13",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-13",
						0
					],
					"destination": [
						"obj-15",
						1
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						2
					],
					"destination": [
						"obj-14",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-14",
						0
					],
					"destination": [
						"obj-15",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-15",
						0
					],
					"destination": [
						"obj-16",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-16",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-31",
						0
					],
					"destination": [
						"obj-32",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-32",
						0
					],
					"destination": [
						"obj-33",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						2
					],
					"destination": [
						"obj-17",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						3
					],
					"destination": [
						"obj-18",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						4
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						5
					],
					"destination": [
						"obj-19",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						6
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						6
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						6
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-17",
						0
					],
					"destination": [
						"obj-34",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-34",
						2
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-18",
						0
					],
					"destination": [
						"obj-35",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-35",
						2
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-20",
						0
					],
					"destination": [
						"obj-36",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-36",
						3
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-36",
						2
					],
					"destination": [
						"obj-37",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-37",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-37",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-21",
						1
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-21",
						1
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-22",
						1
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-22",
						1
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-24",
						0
					],
					"destination": [
						"obj-38",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-38",
						1
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-39",
						0
					],
					"destination": [
						"obj-40",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-40",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-41",
						0
					],
					"destination": [
						"obj-42",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-42",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-43",
						0
					],
					"destination": [
						"obj-44",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-44",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-45",
						0
					],
					"destination": [
						"obj-46",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-46",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-47",
						0
					],
					"destination": [
						"obj-48",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-48",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-49",
						0
					],
					"destination": [
						"obj-50",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-50",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-19",
						0
					],
					"destination": [
						"obj-51",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-51",
						1
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-51",
						1
					],
					"destination": [
						"obj-24",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-25",
						0
					],
					"destination": [
						"obj-52",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-30",
						0
					],
					"destination": [
						"obj-53",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-26",
						0
					],
					"destination": [
						"obj-54",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-27",
						0
					],
					"destination": [
						"obj-55",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-29",
						0
					],
					"destination": [
						"obj-56",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						7
					],
					"destination": [
						"obj-57",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-57",
						0
					],
					"destination": [
						"obj-58",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-57",
						1
					],
					"destination": [
						"obj-59",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						0
					],
					"destination": [
						"obj-60",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-60",
						0
					],
					"destination": [
						"obj-61",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-59",
						0
					],
					"destination": [
						"obj-61",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-61",
						0
					],
					"destination": [
						"obj-62",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-62",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						1
					],
					"destination": [
						"obj-63",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-63",
						0
					],
					"destination": [
						"obj-64",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-59",
						1
					],
					"destination": [
						"obj-64",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-64",
						0
					],
					"destination": [
						"obj-65",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-65",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						2
					],
					"destination": [
						"obj-66",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-66",
						0
					],
					"destination": [
						"obj-67",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-59",
						2
					],
					"destination": [
						"obj-67",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-67",
						0
					],
					"destination": [
						"obj-68",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-68",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						3
					],
					"destination": [
						"obj-69",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-69",
						0
					],
					"destination": [
						"obj-70",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-59",
						3
					],
					"destination": [
						"obj-70",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-70",
						0
					],
					"destination": [
						"obj-71",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-71",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						4
					],
					"destination": [
						"obj-72",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-72",
						0
					],
					"destination": [
						"obj-73",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-59",
						4
					],
					"destination": [
						"obj-73",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-73",
						0
					],
					"destination": [
						"obj-74",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						5
					],
					"destination": [
						"obj-75",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-75",
						0
					],
					"destination": [
						"obj-76",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-59",
						5
					],
					"destination": [
						"obj-76",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-76",
						0
					],
					"destination": [
						"obj-77",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-77",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						6
					],
					"destination": [
						"obj-78",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-78",
						0
					],
					"destination": [
						"obj-79",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-59",
						6
					],
					"destination": [
						"obj-79",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-79",
						0
					],
					"destination": [
						"obj-80",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-80",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						7
					],
					"destination": [
						"obj-81",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-81",
						0
					],
					"destination": [
						"obj-82",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-59",
						7
					],
					"destination": [
						"obj-82",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-82",
						0
					],
					"destination": [
						"obj-83",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-83",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-36",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-51",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-52",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-34",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-35",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-38",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-53",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-54",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-55",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-56",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						8
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						2
					],
					"destination": [
						"obj-85",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-85",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						0
					],
					"destination": [
						"obj-86",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-86",
						0
					],
					"destination": [
						"obj-87",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-87",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-87",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-87",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-87",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						1
					],
					"destination": [
						"obj-88",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-88",
						0
					],
					"destination": [
						"obj-89",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-89",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-89",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-89",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						2
					],
					"destination": [
						"obj-90",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-90",
						0
					],
					"destination": [
						"obj-91",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-91",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-91",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-91",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						3
					],
					"destination": [
						"obj-92",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-92",
						0
					],
					"destination": [
						"obj-93",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-93",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-93",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						4
					],
					"destination": [
						"obj-94",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-94",
						0
					],
					"destination": [
						"obj-95",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-95",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-95",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						5
					],
					"destination": [
						"obj-96",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-96",
						0
					],
					"destination": [
						"obj-97",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-97",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-97",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-97",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-97",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						6
					],
					"destination": [
						"obj-98",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-98",
						0
					],
					"destination": [
						"obj-99",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-99",
						0
					],
					"destination": [
						"obj-19",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-99",
						0
					],
					"destination": [
						"obj-32",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-99",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-99",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-99",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-99",
						0
					],
					"destination": [
						"obj-17",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-99",
						0
					],
					"destination": [
						"obj-18",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						7
					],
					"destination": [
						"obj-100",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-100",
						0
					],
					"destination": [
						"obj-101",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-101",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-101",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						8
					],
					"destination": [
						"obj-102",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-102",
						0
					],
					"destination": [
						"obj-103",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-103",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-103",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						9
					],
					"destination": [
						"obj-104",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-104",
						0
					],
					"destination": [
						"obj-105",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-105",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-105",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-105",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-105",
						0
					],
					"destination": [
						"obj-32",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						10
					],
					"destination": [
						"obj-106",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-106",
						0
					],
					"destination": [
						"obj-107",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-107",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-107",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						11
					],
					"destination": [
						"obj-108",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-108",
						0
					],
					"destination": [
						"obj-109",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-109",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-109",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						12
					],
					"destination": [
						"obj-110",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-110",
						0
					],
					"destination": [
						"obj-111",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-111",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-111",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						13
					],
					"destination": [
						"obj-112",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-112",
						0
					],
					"destination": [
						"obj-113",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-113",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-113",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						14
					],
					"destination": [
						"obj-114",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-114",
						0
					],
					"destination": [
						"obj-115",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-115",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-115",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						15
					],
					"destination": [
						"obj-116",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-116",
						0
					],
					"destination": [
						"obj-117",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-117",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-117",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						16
					],
					"destination": [
						"obj-118",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-118",
						0
					],
					"destination": [
						"obj-119",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-119",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-119",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						17
					],
					"destination": [
						"obj-120",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-120",
						0
					],
					"destination": [
						"obj-121",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-121",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-121",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						18
					],
					"destination": [
						"obj-122",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-122",
						0
					],
					"destination": [
						"obj-123",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-123",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-123",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-123",
						0
					],
					"destination": [
						"obj-19",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						19
					],
					"destination": [
						"obj-124",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-124",
						0
					],
					"destination": [
						"obj-125",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-125",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-125",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-125",
						0
					],
					"destination": [
						"obj-19",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						20
					],
					"destination": [
						"obj-126",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-126",
						0
					],
					"destination": [
						"obj-127",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-127",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-127",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						21
					],
					"destination": [
						"obj-128",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-128",
						0
					],
					"destination": [
						"obj-129",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-129",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-129",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						22
					],
					"destination": [
						"obj-130",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-130",
						0
					],
					"destination": [
						"obj-131",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-131",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-131",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						23
					],
					"destination": [
						"obj-132",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-132",
						0
					],
					"destination": [
						"obj-133",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-133",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-133",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						24
					],
					"destination": [
						"obj-134",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-134",
						0
					],
					"destination": [
						"obj-135",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-135",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-135",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						25
					],
					"destination": [
						"obj-136",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-136",
						0
					],
					"destination": [
						"obj-137",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-137",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-137",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						26
					],
					"destination": [
						"obj-138",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-138",
						0
					],
					"destination": [
						"obj-139",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-139",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-139",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						27
					],
					"destination": [
						"obj-140",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-140",
						0
					],
					"destination": [
						"obj-141",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-141",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-141",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						28
					],
					"destination": [
						"obj-142",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-142",
						0
					],
					"destination": [
						"obj-143",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-143",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-143",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						29
					],
					"destination": [
						"obj-144",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-144",
						0
					],
					"destination": [
						"obj-145",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-145",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-145",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						30
					],
					"destination": [
						"obj-146",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-146",
						0
					],
					"destination": [
						"obj-147",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-147",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-147",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						31
					],
					"destination": [
						"obj-148",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-148",
						0
					],
					"destination": [
						"obj-149",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-149",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-149",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						32
					],
					"destination": [
						"obj-150",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-150",
						0
					],
					"destination": [
						"obj-151",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-151",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-151",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						33
					],
					"destination": [
						"obj-152",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-152",
						0
					],
					"destination": [
						"obj-153",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-153",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-153",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						34
					],
					"destination": [
						"obj-154",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-154",
						0
					],
					"destination": [
						"obj-155",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-155",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-155",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						35
					],
					"destination": [
						"obj-156",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-156",
						0
					],
					"destination": [
						"obj-157",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-157",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-157",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						36
					],
					"destination": [
						"obj-158",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-158",
						0
					],
					"destination": [
						"obj-159",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-159",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-159",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						37
					],
					"destination": [
						"obj-160",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-160",
						0
					],
					"destination": [
						"obj-161",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-161",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-161",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						38
					],
					"destination": [
						"obj-162",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-162",
						0
					],
					"destination": [
						"obj-163",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-163",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-163",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						39
					],
					"destination": [
						"obj-164",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-164",
						0
					],
					"destination": [
						"obj-165",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-165",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-165",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						40
					],
					"destination": [
						"obj-166",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-166",
						0
					],
					"destination": [
						"obj-167",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-167",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-167",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						41
					],
					"destination": [
						"obj-168",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-168",
						0
					],
					"destination": [
						"obj-169",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-169",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-169",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						42
					],
					"destination": [
						"obj-170",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-170",
						0
					],
					"destination": [
						"obj-171",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-171",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-171",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						43
					],
					"destination": [
						"obj-172",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-172",
						0
					],
					"destination": [
						"obj-173",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-173",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-173",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						44
					],
					"destination": [
						"obj-174",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-174",
						0
					],
					"destination": [
						"obj-175",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-175",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-175",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						45
					],
					"destination": [
						"obj-176",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-176",
						0
					],
					"destination": [
						"obj-177",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-177",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-177",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						46
					],
					"destination": [
						"obj-178",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-178",
						0
					],
					"destination": [
						"obj-179",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-179",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-179",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-179",
						0
					],
					"destination": [
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						47
					],
					"destination": [
						"obj-180",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-180",
						0
					],
					"destination": [
						"obj-181",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-181",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-181",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-181",
						0
					],
					"destination": [
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-181",
						0
					],
					"destination": [
						"obj-19",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						48
					],
					"destination": [
						"obj-182",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-182",
						0
					],
					"destination": [
						"obj-183",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-183",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-183",
						0
					],
					"destination": [
						"obj-17",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						49
					],
					"destination": [
						"obj-184",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-184",
						0
					],
					"destination": [
						"obj-185",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-185",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-185",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						50
					],
					"destination": [
						"obj-186",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-186",
						0
					],
					"destination": [
						"obj-187",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-187",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-187",
						0
					],
					"destination": [
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						51
					],
					"destination": [
						"obj-188",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-188",
						0
					],
					"destination": [
						"obj-189",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-189",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						52
					],
					"destination": [
						"obj-190",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-190",
						0
					],
					"destination": [
						"obj-191",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-191",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-191",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						53
					],
					"destination": [
						"obj-192",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-192",
						0
					],
					"destination": [
						"obj-193",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-193",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						54
					],
					"destination": [
						"obj-194",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-194",
						0
					],
					"destination": [
						"obj-195",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-195",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-195",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-195",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-195",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						55
					],
					"destination": [
						"obj-196",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-196",
						0
					],
					"destination": [
						"obj-197",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-197",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-197",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-197",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						56
					],
					"destination": [
						"obj-198",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-198",
						0
					],
					"destination": [
						"obj-199",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-199",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-199",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-199",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						57
					],
					"destination": [
						"obj-200",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-200",
						0
					],
					"destination": [
						"obj-201",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-201",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-201",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						58
					],
					"destination": [
						"obj-202",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-202",
						0
					],
					"destination": [
						"obj-203",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-203",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-203",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						59
					],
					"destination": [
						"obj-204",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-204",
						0
					],
					"destination": [
						"obj-205",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-205",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-205",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						60
					],
					"destination": [
						"obj-206",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-206",
						0
					],
					"destination": [
						"obj-207",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-207",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-207",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						61
					],
					"destination": [
						"obj-208",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-208",
						0
					],
					"destination": [
						"obj-209",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-209",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-209",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						62
					],
					"destination": [
						"obj-210",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-210",
						0
					],
					"destination": [
						"obj-211",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-211",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-211",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						63
					],
					"destination": [
						"obj-212",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-212",
						0
					],
					"destination": [
						"obj-213",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-213",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-213",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						64
					],
					"destination": [
						"obj-214",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-214",
						0
					],
					"destination": [
						"obj-215",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-215",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-215",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						65
					],
					"destination": [
						"obj-216",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-216",
						0
					],
					"destination": [
						"obj-217",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-217",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-217",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						66
					],
					"destination": [
						"obj-218",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-218",
						0
					],
					"destination": [
						"obj-219",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-219",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-219",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						67
					],
					"destination": [
						"obj-220",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-220",
						0
					],
					"destination": [
						"obj-221",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-221",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-221",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						68
					],
					"destination": [
						"obj-222",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-222",
						0
					],
					"destination": [
						"obj-223",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-223",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-223",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						69
					],
					"destination": [
						"obj-224",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-224",
						0
					],
					"destination": [
						"obj-225",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-225",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-225",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						70
					],
					"destination": [
						"obj-226",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-226",
						0
					],
					"destination": [
						"obj-227",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-227",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-227",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						71
					],
					"destination": [
						"obj-228",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-228",
						0
					],
					"destination": [
						"obj-229",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-229",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-229",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						72
					],
					"destination": [
						"obj-230",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-230",
						0
					],
					"destination": [
						"obj-231",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-231",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-231",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						73
					],
					"destination": [
						"obj-232",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-232",
						0
					],
					"destination": [
						"obj-233",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-233",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-233",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						74
					],
					"destination": [
						"obj-234",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-234",
						0
					],
					"destination": [
						"obj-235",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-235",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-235",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						75
					],
					"destination": [
						"obj-236",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-236",
						0
					],
					"destination": [
						"obj-237",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-237",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-237",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						76
					],
					"destination": [
						"obj-238",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-238",
						0
					],
					"destination": [
						"obj-239",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-239",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-239",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						77
					],
					"destination": [
						"obj-240",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-240",
						0
					],
					"destination": [
						"obj-241",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-241",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-241",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						78
					],
					"destination": [
						"obj-242",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-242",
						0
					],
					"destination": [
						"obj-243",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-243",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-243",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						79
					],
					"destination": [
						"obj-244",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-244",
						0
					],
					"destination": [
						"obj-245",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-245",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-245",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						80
					],
					"destination": [
						"obj-246",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-246",
						0
					],
					"destination": [
						"obj-247",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-247",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-247",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						81
					],
					"destination": [
						"obj-248",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-248",
						0
					],
					"destination": [
						"obj-249",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-249",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-249",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						82
					],
					"destination": [
						"obj-250",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-250",
						0
					],
					"destination": [
						"obj-251",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-251",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-251",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						83
					],
					"destination": [
						"obj-252",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-252",
						0
					],
					"destination": [
						"obj-253",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-253",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-253",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						84
					],
					"destination": [
						"obj-254",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-254",
						0
					],
					"destination": [
						"obj-255",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-255",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-255",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						85
					],
					"destination": [
						"obj-256",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-256",
						0
					],
					"destination": [
						"obj-257",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-257",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-257",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						86
					],
					"destination": [
						"obj-258",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-258",
						0
					],
					"destination": [
						"obj-259",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-259",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-259",
						0
					],
					"destination": [
						"obj-29",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						87
					],
					"destination": [
						"obj-260",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-260",
						0
					],
					"destination": [
						"obj-261",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-261",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-261",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						88
					],
					"destination": [
						"obj-262",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-262",
						0
					],
					"destination": [
						"obj-263",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-263",
						0
					],
					"destination": [
						"obj-17",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						89
					],
					"destination": [
						"obj-264",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-264",
						0
					],
					"destination": [
						"obj-265",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-265",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-265",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						90
					],
					"destination": [
						"obj-266",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-266",
						0
					],
					"destination": [
						"obj-267",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-267",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-267",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						91
					],
					"destination": [
						"obj-268",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-268",
						0
					],
					"destination": [
						"obj-269",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-269",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-269",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						92
					],
					"destination": [
						"obj-270",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-270",
						0
					],
					"destination": [
						"obj-271",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-271",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-271",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						93
					],
					"destination": [
						"obj-272",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-272",
						0
					],
					"destination": [
						"obj-273",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-273",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-273",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						94
					],
					"destination": [
						"obj-274",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-274",
						0
					],
					"destination": [
						"obj-275",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-275",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-275",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						95
					],
					"destination": [
						"obj-276",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-276",
						0
					],
					"destination": [
						"obj-277",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-277",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-277",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						96
					],
					"destination": [
						"obj-278",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-278",
						0
					],
					"destination": [
						"obj-279",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-279",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-279",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						97
					],
					"destination": [
						"obj-280",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-280",
						0
					],
					"destination": [
						"obj-281",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-281",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-281",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						98
					],
					"destination": [
						"obj-282",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-282",
						0
					],
					"destination": [
						"obj-283",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-283",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-283",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						99
					],
					"destination": [
						"obj-284",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-284",
						0
					],
					"destination": [
						"obj-285",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-285",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-285",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						100
					],
					"destination": [
						"obj-286",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-286",
						0
					],
					"destination": [
						"obj-287",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-287",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-287",
						0
					],
					"destination": [
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						101
					],
					"destination": [
						"obj-288",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-288",
						0
					],
					"destination": [
						"obj-289",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-289",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-289",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						102
					],
					"destination": [
						"obj-290",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-290",
						0
					],
					"destination": [
						"obj-291",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-291",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-291",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						103
					],
					"destination": [
						"obj-292",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-292",
						0
					],
					"destination": [
						"obj-293",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-293",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-293",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						104
					],
					"destination": [
						"obj-294",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-294",
						0
					],
					"destination": [
						"obj-295",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-295",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-295",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						105
					],
					"destination": [
						"obj-296",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-296",
						0
					],
					"destination": [
						"obj-297",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-297",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-297",
						0
					],
					"destination": [
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-297",
						0
					],
					"destination": [
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						106
					],
					"destination": [
						"obj-298",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-298",
						0
					],
					"destination": [
						"obj-299",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-299",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-299",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-299",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						107
					],
					"destination": [
						"obj-300",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-300",
						0
					],
					"destination": [
						"obj-301",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-301",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-301",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-301",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						108
					],
					"destination": [
						"obj-302",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-302",
						0
					],
					"destination": [
						"obj-303",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-303",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-303",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-303",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						109
					],
					"destination": [
						"obj-304",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-304",
						0
					],
					"destination": [
						"obj-305",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-305",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-305",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						110
					],
					"destination": [
						"obj-306",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-306",
						0
					],
					"destination": [
						"obj-307",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-307",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-307",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-307",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-307",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						111
					],
					"destination": [
						"obj-308",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-308",
						0
					],
					"destination": [
						"obj-309",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-309",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-309",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-309",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						112
					],
					"destination": [
						"obj-310",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-310",
						0
					],
					"destination": [
						"obj-311",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-311",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-311",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-311",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						113
					],
					"destination": [
						"obj-312",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-312",
						0
					],
					"destination": [
						"obj-313",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-313",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-313",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-313",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-313",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						114
					],
					"destination": [
						"obj-314",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-314",
						0
					],
					"destination": [
						"obj-315",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-315",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-315",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-315",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						115
					],
					"destination": [
						"obj-316",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-316",
						0
					],
					"destination": [
						"obj-317",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-317",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-317",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-317",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						116
					],
					"destination": [
						"obj-318",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-318",
						0
					],
					"destination": [
						"obj-319",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-319",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-319",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-319",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-319",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						117
					],
					"destination": [
						"obj-320",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-320",
						0
					],
					"destination": [
						"obj-321",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-321",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-321",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-321",
						0
					],
					"destination": [
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						118
					],
					"destination": [
						"obj-322",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-322",
						0
					],
					"destination": [
						"obj-323",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-323",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-323",
						0
					],
					"destination": [
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-323",
						0
					],
					"destination": [
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						119
					],
					"destination": [
						"obj-324",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-324",
						0
					],
					"destination": [
						"obj-325",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-325",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						120
					],
					"destination": [
						"obj-326",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-326",
						0
					],
					"destination": [
						"obj-327",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-327",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-84",
						121
					],
					"destination": [
						"obj-328",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-328",
						0
					],
					"destination": [
						"obj-329",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-329",
						0
					],
					"destination": [
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-329",
						0
					],
					"destination": [
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-86",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-88",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-90",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-92",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-94",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-96",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-98",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-100",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-102",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-104",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-106",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-108",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-110",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-112",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-114",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-116",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-118",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-120",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-122",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-124",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-126",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-128",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-130",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-132",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-134",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-136",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-138",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-140",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-142",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-144",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-146",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-148",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-150",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-152",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-154",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-156",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-158",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-160",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-162",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-164",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-166",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-168",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-170",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-172",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-174",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-176",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-178",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-180",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-182",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-184",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-186",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-188",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-190",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-192",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-194",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-196",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-198",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-200",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-202",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-204",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-206",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-208",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-210",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-212",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-214",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-216",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-218",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-220",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-222",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-224",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-226",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-228",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-230",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-232",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-234",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-236",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-238",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-240",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-242",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-244",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-246",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-248",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-250",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-252",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-254",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-256",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-258",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-260",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-262",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-264",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-266",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-268",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-270",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-272",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-274",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-276",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-278",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-280",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-282",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-284",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-286",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-288",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-290",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-292",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-294",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-296",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-298",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-300",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-302",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-304",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-306",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-308",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-310",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-312",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-314",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-316",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-318",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-320",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-322",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-324",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-326",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
					],
					"destination": [
						"obj-328",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-33",
						0
					],
					"destination": [
						"obj-84",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-98",
						0
					],
					"destination": [
						"obj-330",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-330",
						0
					],
					"destination": [
						"obj-332",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-332",
						0
					],
					"destination": [
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-330",
						1
					],
					"destination": [
						"obj-333",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-333",
						0
					],
					"destination": [
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-330",
						2
					],
					"destination": [
						"obj-334",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-334",
						0
					],
					"destination": [
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-330",
						3
					],
					"destination": [
						"obj-335",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-335",
						0
					],
					"destination": [
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-330",
						4
					],
					"destination": [
						"obj-336",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-336",
						0
					],
					"destination": [
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-33",
						1
					],
					"destination": [
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-21",
						0
					],
					"destination": [
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-22",
						0
					],
					"destination": [
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						2
					],
					"destination": [
						"obj-337",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-1",
						3
					],
					"destination": [
						"obj-337",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-34",
						1
					],
					"destination": [
						"obj-337",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-35",
						1
					],
					"destination": [
						"obj-337",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-337",
						0
					],
					"destination": [
						"obj-338",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-338",
						0
					],
					"destination": [
						"obj-339",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-339",
						0
					],
					"destination": [
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-338",
						1
					],
					"destination": [
						"obj-341",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-341",
						1
					],
					"destination": [
						"obj-340",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-340",
						0
					],
					"destination": [
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-341",
						0
					],
					"destination": [
						"obj-98",
						0
					]
				}
			}
		],
		"dependency_cache": [
			{
				"name": "sshaper.header.js",
				"bootpath": ".",
				"patcherrelativepath": ".",
				"type": "TEXT",
				"implicit": 1
			},
			{
				"name": "sshaper.tone.js",
				"bootpath": ".",
				"patcherrelativepath": ".",
				"type": "TEXT",
				"implicit": 1
			},
			{
				"name": "sshaper.follow.js",
				"bootpath": ".",
				"patcherrelativepath": ".",
				"type": "TEXT",
				"implicit": 1
			},
			{
				"name": "sshaper.adsr.js",
				"bootpath": ".",
				"patcherrelativepath": ".",
				"type": "TEXT",
				"implicit": 1
			},
			{
				"name": "sshaper.anchor.js",
				"bootpath": ".",
				"patcherrelativepath": ".",
				"type": "TEXT",
				"implicit": 1
			},
			{
				"name": "sshaper.lanes.js",
				"bootpath": ".",
				"patcherrelativepath": ".",
				"type": "TEXT",
				"implicit": 1
			},
			{
				"name": "sshaper.rcol.js",
				"bootpath": ".",
				"patcherrelativepath": ".",
				"type": "TEXT",
				"implicit": 1
			},
			{
				"name": "sshaper.random.js",
				"bootpath": ".",
				"patcherrelativepath": ".",
				"type": "TEXT",
				"implicit": 1
			},
			{
				"name": "sshaper~.mxo",
				"type": "iLaX"
			},
			{
				"name": "sshaper.circle.mxo",
				"type": "iLaX"
			},
			{
				"name": "sshaper.line.mxo",
				"type": "iLaX"
			},
			{
				"name": "sshaper.eq.mxo",
				"type": "iLaX"
			},
			{
				"name": "sshaper.show.mxo",
				"type": "iLaX"
			}
		],
		"latency": 96,
		"is_mpe": 0,
		"minimum_live_version": "",
		"minimum_max_version": "",
		"platform_compatibility": 0,
		"project": {
			"version": 1,
			"creationdate": 3590052493,
			"modificationdate": 3590052493,
			"viewrect": [
				0.0,
				0.0,
				300.0,
				500.0
			],
			"autoorganize": 1,
			"hideprojectwindow": 1,
			"showdependencies": 1,
			"autolocalize": 0,
			"contents": {
				"patchers": {}
			},
			"layout": {},
			"searchpath": {},
			"detailsvisible": 0,
			"amxdtype": 1768515945,
			"readonly": 0,
			"devpathtype": 0,
			"devpath": ".",
			"sortmode": 0,
			"viewmode": 0,
			"includepackages": 0
		},
		"autosave": 0
	}
}