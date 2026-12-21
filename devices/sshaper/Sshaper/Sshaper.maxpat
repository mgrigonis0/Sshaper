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
			908.0,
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
		"devicewidth": 908.0,
		"description": "Sshaper",
		"digest": "",
		"tags": "",
		"style": "",
		"subpatcher_template": "",
		"boxes": [
			{
				"box": {
					"id": "obj-20",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						500.0,
						230.0,
						648.0,
						27.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						0.0,
						0.0,
						648.0,
						27.0
					],
					"filename": "sshaper.header.js",
					"parameter_enable": 0,
					"varname": "sh_hdr",
					"border": 0,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-21",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1200.0,
						230.0,
						260.0,
						169.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						648.0,
						0.0,
						260.0,
						169.0
					],
					"filename": "sshaper.sound.js",
					"parameter_enable": 0,
					"varname": "sh_sound",
					"border": 0,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-22",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 4,
					"patching_rect": [
						380.0,
						520.0,
						210.0,
						142.0
					],
					"outlettype": [
						"",
						"",
						"",
						""
					],
					"presentation": 1,
					"presentation_rect": [
						0.0,
						27.0,
						210.0,
						142.0
					],
					"varname": "sh_list",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"filename": "sshaper.list.js",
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
						380.0,
						900.0,
						552.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						96.0,
						27.0,
						552.0,
						142.0
					],
					"varname": "sh_edit",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"filename": "sshaper.edit.js",
					"parameter_enable": 0,
					"border": 0,
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-26",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						500.0,
						700.0,
						94.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						96.0,
						27.0,
						94.0,
						142.0
					],
					"varname": "sh_follow",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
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
					"id": "obj-29",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1060.0,
						820.0,
						143.0,
						34.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						505.0,
						135.0,
						143.0,
						34.0
					],
					"varname": "sh_fstrip",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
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
					"id": "obj-31",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1100.0,
						1010.0,
						552.0,
						34.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						96.0,
						135.0,
						552.0,
						34.0
					],
					"varname": "sh_astrip",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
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
					"text": "patch 2026-12-22a"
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
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						620.0,
						110.0,
						120.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "property is_playing"
				}
			},
			{
				"box": {
					"id": "obj-18",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						620.0,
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
					"id": "obj-19",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						620.0,
						170.0,
						100.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend restart"
				}
			},
			{
				"box": {
					"id": "obj-23",
					"maxclass": "sshaper.show",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						620.0,
						300.0,
						438.0,
						53.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						210.0,
						27.0,
						438.0,
						53.0
					],
					"varname": "sh_show",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-24",
					"maxclass": "sshaper.line",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						620.0,
						380.0,
						438.0,
						89.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						210.0,
						80.0,
						438.0,
						89.0
					],
					"varname": "sh_line",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"solo": 1
				}
			},
			{
				"box": {
					"id": "obj-27",
					"maxclass": "sshaper.eq",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						600.0,
						700.0,
						315.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						190.0,
						27.0,
						315.0,
						142.0
					],
					"varname": "sh_eq",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"kind": 0
				}
			},
			{
				"box": {
					"id": "obj-28",
					"maxclass": "sshaper.eq",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1060.0,
						700.0,
						143.0,
						108.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						505.0,
						27.0,
						143.0,
						108.0
					],
					"varname": "sh_fenv",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"kind": 1
				}
			},
			{
				"box": {
					"id": "obj-30",
					"maxclass": "sshaper.eq",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1100.0,
						900.0,
						552.0,
						108.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						96.0,
						27.0,
						552.0,
						108.0
					],
					"varname": "sh_amp",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1,
					"kind": 2
				}
			},
			{
				"box": {
					"id": "obj-32",
					"maxclass": "live.text",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1200.0,
						420.0,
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
						98.0,
						97.0,
						86.0,
						14.0
					],
					"varname": "sh_anchorbtn",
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
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-34",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						1250.0,
						500.0,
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
					"id": "obj-35",
					"maxclass": "live.meter~",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1200.0,
						470.0,
						10.0,
						100.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						888.6,
						22.0,
						4.0,
						136.0
					],
					"varname": "sh_meter0",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"bgcolor": [
						0.06274509803921569,
						0.058823529411764705,
						0.06666666666666667,
						1.0
					],
					"coldcolor": [
						0.27450980392156865,
						0.6078431372549019,
						0.7725490196078432,
						1.0
					],
					"warmcolor": [
						0.27450980392156865,
						0.6078431372549019,
						0.7725490196078432,
						1.0
					],
					"hotcolor": [
						0.8784313725490196,
						0.7215686274509804,
						0.2901960784313726,
						1.0
					],
					"overloadcolor": [
						0.8784313725490196,
						0.3215686274509804,
						0.2901960784313726,
						1.0
					],
					"orientation": 0
				}
			},
			{
				"box": {
					"id": "obj-36",
					"maxclass": "live.meter~",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1230.0,
						470.0,
						10.0,
						100.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						893.6,
						22.0,
						4.0,
						136.0
					],
					"varname": "sh_meter1",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"bgcolor": [
						0.06274509803921569,
						0.058823529411764705,
						0.06666666666666667,
						1.0
					],
					"coldcolor": [
						0.27450980392156865,
						0.6078431372549019,
						0.7725490196078432,
						1.0
					],
					"warmcolor": [
						0.27450980392156865,
						0.6078431372549019,
						0.7725490196078432,
						1.0
					],
					"hotcolor": [
						0.8784313725490196,
						0.7215686274509804,
						0.2901960784313726,
						1.0
					],
					"overloadcolor": [
						0.8784313725490196,
						0.3215686274509804,
						0.2901960784313726,
						1.0
					],
					"orientation": 0
				}
			},
			{
				"box": {
					"id": "obj-37",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 4,
					"patching_rect": [
						620.0,
						500.0,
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
					"id": "obj-38",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						450.0,
						680.0,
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
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						450.0,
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
					"id": "obj-40",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						1200.0,
						410.0,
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
					"id": "obj-41",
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
					"id": "obj-42",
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
					"id": "obj-43",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						1100.0,
						1080.0,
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
					"id": "obj-44",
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
					"id": "obj-45",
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
					"id": "obj-46",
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
					"id": "obj-47",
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
					"id": "obj-48",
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
					"id": "obj-49",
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
					"id": "obj-50",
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
					"id": "obj-51",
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
					"id": "obj-52",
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
					"id": "obj-53",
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
					"id": "obj-54",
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
					"id": "obj-55",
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
					"id": "obj-56",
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
					"id": "obj-57",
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
					"id": "obj-58",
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
					"id": "obj-59",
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
					"id": "obj-60",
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
					"id": "obj-61",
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
					"id": "obj-62",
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
					"id": "obj-63",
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
					"id": "obj-64",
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
					"id": "obj-65",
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
					"id": "obj-66",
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
					"id": "obj-67",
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
					"id": "obj-68",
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
					"id": "obj-69",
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
					"id": "obj-70",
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
					"id": "obj-71",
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
					"id": "obj-72",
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
					"id": "obj-73",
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
					"id": "obj-74",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 172,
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
					"text": "route mode order fade inh noise mmode page finh fnoise anchor eqlo eqlg eq1o eq1g eq2o eq2g eqho eqhg eqfo eqfr fes fea fed feh fer aa ad as ar mamt fep fee fca fcd fcr ai ap ae aca acd acr eq3o eq3g eq1q eq2q eq3q eqfol fslope spread sync feamt adrift gain speed amode morder aorder hi ha hp hd hs hr he hca hcd hcr ji ja jp jd js jr je jca jcd jcr ni na np nd ns nr ne nca ncd ncr rate smode hlc hhc hlcs hhcs jlc jhc jlcs jhcs nlc nhc nlcs nhcs harm drift width hpo hps tpos mpos apos shim rvmode rvorder rvpos vwmode vworder vwpos svmode svorder svpos skey sscale pitch fmamt vowamt lrate rvcurve tcurve mcurve acurve vwcurve svcurve tlr mlr alr rvlr vwlr svlr toff moff aoff rvoff vwoff svoff mmute amute rvmute vwmute svmute gcurve goff mrlo mrhi mrlos mrhis arlo arhi arlos arhis rvrlo rvrhi rvrlos rvrhis vwrlo vwrhi vwrlos vwrhis svrlo svrhi svrlos svrhis glide"
				}
			},
			{
				"box": {
					"id": "obj-75",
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
					"text": "defaults mode 0 order 0 fade 40 inh 0 noise 0 mmode 0 finh 100 fnoise 100 anchor 45 eqlo 0 eqlg 0 eq1o 2 eq1g 0 eq2o 4 eq2g 0 eqho 6 eqhg 0 eqfo 7.09 eqfr 0 fes 0 fea 5 fed 600 feh 0.85 fer 200 aa 1 ad 300 as 0 ar 80 mamt 100 fep 1 fee 0 fca 0 fcd 0 fcr 0 ai -60 ap 0 ae -60 aca 0 acd 0 acr 0 eq3o 5 eq3g 0 eq1q 0.83 eq2q 0.83 eq3q 0.83 eqfol 100 fslope 0 spread 1 sync 0 feamt 0 adrift 12 gain 0 speed 0.14 amode 0 morder 0 aorder 0 hi -60 ha 0 hp 0 hd 300 hs 0 hr 2000 he -60 hca 0 hcd 0 hcr 0 ji -60 ja 0 jp 0 jd 300 js 0 jr 2000 je -60 jca 0 jcd 0 jcr 0 ni -60 na 0 np 0 nd 300 ns 0 nr 2000 ne -60 nca 0 ncd 0 ncr 0 rate 1 hlc 20 hhc 20000 hlcs 0 hhcs 0 jlc 20 jhc 20000 jlcs 0 jhcs 0 nlc 20 nhc 20000 nlcs 0 nhcs 0 harm 0 drift 0 width 0 hpo -2 hps 0 tpos 0 mpos 0 apos 0 shim 0 rvmode 0 rvorder 0 rvpos 0 vwmode 0 vworder 0 vwpos 0 svmode 0 svorder 0 svpos 0 skey 0 sscale 0 pitch 0 fmamt 100 vowamt 100 lrate 1 rvcurve 0 tcurve 0 mcurve 0 acurve 0 vwcurve 0 svcurve 0 tlr 1 mlr 1 alr 1 rvlr 1 vwlr 1 svlr 1 toff 0 moff 0 aoff 0 rvoff 0 vwoff 0 svoff 0 mmute 0 amute 0 rvmute 0 vwmute 0 svmute 0 gcurve 100 goff 0 mrlo 20 mrhi 20000 mrlos 0 mrhis 0 arlo 20 arhi 20000 arlos 0 arhis 0 rvrlo 20 rvrhi 20000 rvrlos 0 rvrhis 0 vwrlo 20 vwrhi 20000 vwrlos 0 vwrhis 0 svrlo 20 svrhi 20000 svrlos 0 svrhis 0 glide 0"
				}
			},
			{
				"box": {
					"id": "obj-76",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1300.0,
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
								"Path",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						100.0,
						132.0,
						102.0,
						12.0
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
					"id": "obj-77",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1355.0,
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
					"id": "obj-78",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1300.0,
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
						100.0,
						146.0,
						102.0,
						12.0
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
					"id": "obj-79",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1355.0,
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
					"id": "obj-80",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1300.0,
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
						364.0,
						30.15,
						84.0,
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
					"orientation": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-81",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1355.0,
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
					"id": "obj-82",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1300.0,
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
						665.0,
						76.71666666666665,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-83",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1355.0,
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
					"id": "obj-84",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1300.0,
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
						665.0,
						122.38333333333331,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-85",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1355.0,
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
					"id": "obj-86",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1300.0,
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
								"Path",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						100.0,
						132.0,
						102.0,
						12.0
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
					"id": "obj-87",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1355.0,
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
					"id": "obj-88",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1300.0,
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
							"parameter_mmax": 3,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Sound",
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
					"id": "obj-89",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1355.0,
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
					"id": "obj-90",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1300.0,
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
						98.0,
						63.0,
						86.0,
						14.0
					],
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
					"orientation": 1,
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
						670.0,
						1355.0,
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
					"id": "obj-92",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1300.0,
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
						98.0,
						80.0,
						86.0,
						14.0
					],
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
					"orientation": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-93",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1355.0,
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
					"id": "obj-94",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1300.0,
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
					"id": "obj-95",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1355.0,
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
					"id": "obj-96",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1300.0,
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
					"id": "obj-97",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						1355.0,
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
					"id": "obj-98",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1300.0,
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
					"id": "obj-99",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						1355.0,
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
					"id": "obj-100",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1300.0,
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
					"id": "obj-101",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						1355.0,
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
					"id": "obj-102",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1300.0,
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
					"id": "obj-103",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						1355.0,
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
					"id": "obj-104",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1300.0,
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
					"id": "obj-105",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1355.0,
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
					"id": "obj-106",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1300.0,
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
					"id": "obj-107",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						1355.0,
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
					"id": "obj-108",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1410.0,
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
					"id": "obj-109",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1465.0,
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
					"id": "obj-110",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1410.0,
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
					"id": "obj-111",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1465.0,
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
					"id": "obj-112",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1410.0,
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
					"id": "obj-113",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1465.0,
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
					"id": "obj-114",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1410.0,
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
					"id": "obj-115",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1465.0,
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
					"id": "obj-116",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1410.0,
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
					"id": "obj-117",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1465.0,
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
					"id": "obj-118",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1410.0,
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
						514.0,
						136.0,
						59.0,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-119",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1465.0,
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
					"id": "obj-120",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1410.0,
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
						578.0,
						136.0,
						59.0,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-121",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1465.0,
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
					"id": "obj-122",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1410.0,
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
							"parameter_mmin": -1,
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
						514.0,
						148.0,
						59.0,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-123",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1465.0,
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
					"id": "obj-124",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1410.0,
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
						578.0,
						148.0,
						59.0,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-125",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1465.0,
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
					"id": "obj-126",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1410.0,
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
						519.5,
						136.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-127",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1465.0,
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
					"id": "obj-128",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1410.0,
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
						580.75,
						136.0,
						56.25,
						8.0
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
					"textjustification": 2,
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
						940.0,
						1465.0,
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
					"id": "obj-130",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1410.0,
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
						519.5,
						148.0,
						56.25,
						8.0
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
					"textjustification": 2,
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
						1030.0,
						1465.0,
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
					"id": "obj-132",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1410.0,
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
						580.75,
						148.0,
						56.25,
						8.0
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
					"textjustification": 2,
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
						1120.0,
						1465.0,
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
					"id": "obj-134",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1410.0,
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
						779.0,
						31.05,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-135",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						1465.0,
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
					"id": "obj-136",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1410.0,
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
							"parameter_mmin": -1,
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
					"id": "obj-137",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1465.0,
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
					"id": "obj-138",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1410.0,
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
					"id": "obj-139",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						1465.0,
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
					"id": "obj-140",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1520.0,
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
					"id": "obj-141",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1575.0,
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
					"id": "obj-142",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1520.0,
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
					"id": "obj-143",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1575.0,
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
					"id": "obj-144",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1520.0,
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
					"id": "obj-145",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1575.0,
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
					"id": "obj-146",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1520.0,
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
					"id": "obj-147",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1575.0,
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
					"id": "obj-148",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1520.0,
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
					"id": "obj-149",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1575.0,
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
					"id": "obj-150",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1520.0,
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
					"id": "obj-151",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1575.0,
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
					"id": "obj-152",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1520.0,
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
					"id": "obj-153",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1575.0,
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
					"id": "obj-154",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1520.0,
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
					"id": "obj-155",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1575.0,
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
					"id": "obj-156",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1520.0,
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
					"id": "obj-157",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1575.0,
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
					"id": "obj-158",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1520.0,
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
					"id": "obj-159",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1575.0,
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
					"id": "obj-160",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1520.0,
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
					"id": "obj-161",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						1575.0,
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
					"id": "obj-162",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1520.0,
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
					"id": "obj-163",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						1575.0,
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
					"id": "obj-164",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1520.0,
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
					"id": "obj-165",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						1575.0,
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
					"id": "obj-166",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1520.0,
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
					"id": "obj-167",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						1575.0,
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
					"id": "obj-168",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1520.0,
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
						98.0,
						46.0,
						86.0,
						14.0
					],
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
					"orientation": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-169",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1575.0,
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
					"id": "obj-170",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1520.0,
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
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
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
						1390.0,
						1575.0,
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
					"id": "obj-172",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1630.0,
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
					"id": "obj-173",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1685.0,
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
					"id": "obj-174",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1630.0,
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
						779.0,
						122.38333333333331,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-175",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1685.0,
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
					"id": "obj-176",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1630.0,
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
							"parameter_mmin": -100,
							"parameter_mmax": 100,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 5,
							"parameter_initial": [
								0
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
						220.0,
						1685.0,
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
					"id": "obj-178",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1630.0,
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
					"id": "obj-179",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1685.0,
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
					"id": "obj-180",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1630.0,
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
						855.0,
						122.38333333333331,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-181",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1685.0,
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
					"id": "obj-182",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1630.0,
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
					"id": "obj-183",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1685.0,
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
					"id": "obj-184",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1630.0,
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
								"Path",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						100.0,
						132.0,
						102.0,
						12.0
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
					"id": "obj-185",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1685.0,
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
					"id": "obj-186",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1630.0,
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
						100.0,
						146.0,
						102.0,
						12.0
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
					"id": "obj-187",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1685.0,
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
					"id": "obj-188",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1630.0,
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
						100.0,
						146.0,
						102.0,
						12.0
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
					"id": "obj-189",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1685.0,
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
					"id": "obj-190",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1630.0,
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
					"id": "obj-191",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1685.0,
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
					"id": "obj-192",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1630.0,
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
						105.0,
						136.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-193",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						1685.0,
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
					"id": "obj-194",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1630.0,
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
					"id": "obj-195",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						1685.0,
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
					"id": "obj-196",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1630.0,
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
						166.25,
						136.0,
						56.25,
						8.0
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
					"textjustification": 2,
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
						1120.0,
						1685.0,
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
					"id": "obj-198",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1630.0,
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
						105.0,
						148.0,
						56.25,
						8.0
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
					"textjustification": 2,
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
						1210.0,
						1685.0,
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
					"id": "obj-200",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1630.0,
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
						166.25,
						148.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-201",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1685.0,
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
					"id": "obj-202",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1630.0,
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
					"id": "obj-203",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						1685.0,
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
					"id": "obj-204",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1740.0,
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
					"id": "obj-205",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1795.0,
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
					"id": "obj-206",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1740.0,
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
					"id": "obj-207",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1795.0,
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
					"id": "obj-208",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1740.0,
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
					"id": "obj-209",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1795.0,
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
					"id": "obj-210",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1740.0,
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
					"id": "obj-211",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1795.0,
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
					"id": "obj-212",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1740.0,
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
						238.5,
						136.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-213",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1795.0,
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
					"id": "obj-214",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1740.0,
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
					"id": "obj-215",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1795.0,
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
					"id": "obj-216",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1740.0,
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
						299.75,
						136.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-217",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1795.0,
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
					"id": "obj-218",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1740.0,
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
						238.5,
						148.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-219",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1795.0,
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
					"id": "obj-220",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1740.0,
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
						299.75,
						148.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-221",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1795.0,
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
					"id": "obj-222",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1740.0,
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
					"id": "obj-223",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1795.0,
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
					"id": "obj-224",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1740.0,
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
					"id": "obj-225",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						1795.0,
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
					"id": "obj-226",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1740.0,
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
					"id": "obj-227",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						1795.0,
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
					"id": "obj-228",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1740.0,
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
					"id": "obj-229",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						1795.0,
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
					"id": "obj-230",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1740.0,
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
					"id": "obj-231",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						1795.0,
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
					"id": "obj-232",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1740.0,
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
						372.0,
						136.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-233",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1795.0,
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
					"id": "obj-234",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1740.0,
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
					"id": "obj-235",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						1795.0,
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
					"id": "obj-236",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1850.0,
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
						433.25,
						136.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-237",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						1905.0,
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
					"id": "obj-238",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1850.0,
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
						372.0,
						148.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-239",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						1905.0,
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
					"id": "obj-240",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1850.0,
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
						433.25,
						148.0,
						56.25,
						8.0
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
					"textjustification": 2,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-241",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						1905.0,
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
					"id": "obj-242",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1850.0,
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
					"id": "obj-243",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						1905.0,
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
					"id": "obj-244",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1850.0,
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
					"id": "obj-245",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						1905.0,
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
					"id": "obj-246",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1850.0,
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
					"id": "obj-247",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						1905.0,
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
					"id": "obj-248",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1850.0,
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
					"id": "obj-249",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						1905.0,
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
					"id": "obj-250",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1850.0,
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
						779.0,
						76.71666666666665,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-251",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						1905.0,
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
					"id": "obj-252",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1850.0,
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
					"id": "obj-253",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						1905.0,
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
					"id": "obj-254",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1850.0,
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
						695.0,
						45.5,
						28.0,
						11.0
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
					]
				}
			},
			{
				"box": {
					"id": "obj-255",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						1905.0,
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
					"id": "obj-256",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1850.0,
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
						695.0,
						31.5,
						28.0,
						11.0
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
					]
				}
			},
			{
				"box": {
					"id": "obj-257",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						1905.0,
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
					"id": "obj-258",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1850.0,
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
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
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
						1030.0,
						1905.0,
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
					"id": "obj-260",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1850.0,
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
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-261",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						1905.0,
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
					"id": "obj-262",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1850.0,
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
						695.0,
						91.16666666666666,
						28.0,
						11.0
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
					]
				}
			},
			{
				"box": {
					"id": "obj-263",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						1905.0,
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
					"id": "obj-264",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1850.0,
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
						695.0,
						77.16666666666666,
						28.0,
						11.0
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
					]
				}
			},
			{
				"box": {
					"id": "obj-265",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						1905.0,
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
					"id": "obj-266",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1850.0,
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
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-267",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						1905.0,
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
					"id": "obj-268",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						1960.0,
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
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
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
						40.0,
						2015.0,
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
					"id": "obj-270",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						1960.0,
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
						695.0,
						136.83333333333331,
						28.0,
						11.0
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
					]
				}
			},
			{
				"box": {
					"id": "obj-271",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						2015.0,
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
					"id": "obj-272",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						1960.0,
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
						695.0,
						122.83333333333331,
						28.0,
						11.0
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
					]
				}
			},
			{
				"box": {
					"id": "obj-273",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						2015.0,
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
					"id": "obj-274",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						1960.0,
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
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-275",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						2015.0,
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
					"id": "obj-276",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						1960.0,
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
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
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
						400.0,
						2015.0,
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
					"id": "obj-278",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						1960.0,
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
						665.0,
						31.05,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-279",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						2015.0,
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
					"id": "obj-280",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						1960.0,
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
						817.0,
						31.05,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-281",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						2015.0,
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
					"id": "obj-282",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						1960.0,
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
						817.0,
						76.71666666666665,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-283",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						2015.0,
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
					"id": "obj-284",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						1960.0,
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
					"id": "obj-285",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						2015.0,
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
					"id": "obj-286",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						1960.0,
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
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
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
						850.0,
						2015.0,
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
					"id": "obj-288",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						1960.0,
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
						74.0,
						30.15,
						15.0,
						15.0
					],
					"appearance": 1,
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
					"shownumber": 0
				}
			},
			{
				"box": {
					"id": "obj-289",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						2015.0,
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
					"id": "obj-290",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						1960.0,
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
						74.0,
						120.85000000000001,
						15.0,
						15.0
					],
					"appearance": 1,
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
					"shownumber": 0
				}
			},
			{
				"box": {
					"id": "obj-291",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						2015.0,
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
					"id": "obj-292",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						1960.0,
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
						74.0,
						142.65,
						15.0,
						15.0
					],
					"appearance": 1,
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
					"shownumber": 0
				}
			},
			{
				"box": {
					"id": "obj-293",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						2015.0,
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
					"id": "obj-294",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						1960.0,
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
						817.0,
						122.38333333333331,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-295",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						2015.0,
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
					"id": "obj-296",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						1960.0,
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
								"Path",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						100.0,
						132.0,
						102.0,
						12.0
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
					"id": "obj-297",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						2015.0,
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
					"id": "obj-298",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						1960.0,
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
						100.0,
						146.0,
						102.0,
						12.0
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
					"id": "obj-299",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						2015.0,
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
					"id": "obj-300",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						2070.0,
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
						74.0,
						51.95,
						15.0,
						15.0
					],
					"appearance": 1,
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
					"shownumber": 0
				}
			},
			{
				"box": {
					"id": "obj-301",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						2125.0,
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
					"id": "obj-302",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						2070.0,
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
								"Path",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						100.0,
						132.0,
						102.0,
						12.0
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
					"id": "obj-303",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						2125.0,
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
					"id": "obj-304",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						2070.0,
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
						100.0,
						146.0,
						102.0,
						12.0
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
					"id": "obj-305",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						2125.0,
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
					"id": "obj-306",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						2070.0,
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
						74.0,
						73.75,
						15.0,
						15.0
					],
					"appearance": 1,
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
					"shownumber": 0
				}
			},
			{
				"box": {
					"id": "obj-307",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						2125.0,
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
					"id": "obj-308",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						2070.0,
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
								"Path",
								"Seq"
							]
						}
					},
					"presentation": 1,
					"presentation_rect": [
						100.0,
						132.0,
						102.0,
						12.0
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
						400.0,
						2125.0,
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
					"id": "obj-310",
					"maxclass": "live.tab",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						2070.0,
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
						100.0,
						146.0,
						102.0,
						12.0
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
					"id": "obj-311",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						2125.0,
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
					"id": "obj-312",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						2070.0,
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
						74.0,
						95.55000000000001,
						15.0,
						15.0
					],
					"appearance": 1,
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
					"shownumber": 0
				}
			},
			{
				"box": {
					"id": "obj-313",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						2125.0,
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
					"id": "obj-314",
					"maxclass": "live.menu",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						2070.0,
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
						380.0,
						52.95,
						17.0,
						12.0
					],
					"bgcolor": [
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
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Ableton Sans Medium",
					"fontsize": 7.0,
					"textjustification": 0,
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
						670.0,
						2125.0,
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
					"id": "obj-316",
					"maxclass": "live.menu",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						2070.0,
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
						423.0,
						52.95,
						24.0,
						12.0
					],
					"bgcolor": [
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
					"tricolor": [
						0.0,
						0.0,
						0.0,
						0
					],
					"fontname": "Ableton Sans Medium",
					"fontsize": 7.0,
					"textjustification": 0,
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
						760.0,
						2125.0,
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
					"id": "obj-318",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						2070.0,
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
						855.0,
						31.05,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-319",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						2125.0,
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
					"id": "obj-320",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						2070.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_fmamt",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Strength",
							"parameter_shortname": "FM Str",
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
						364.0,
						95.55000000000001,
						84.0,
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
					"orientation": 1,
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
						940.0,
						2125.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend fmamt"
				}
			},
			{
				"box": {
					"id": "obj-322",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						2070.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vowamt",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Strength",
							"parameter_shortname": "Vow Str",
							"parameter_type": 0,
							"parameter_mmin": -200,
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
						364.0,
						73.75,
						84.0,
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
					"orientation": 1,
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
						1030.0,
						2125.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vowamt"
				}
			},
			{
				"box": {
					"id": "obj-324",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						2070.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_lrate",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Lane Rate",
							"parameter_shortname": "Lane Rate",
							"parameter_type": 0,
							"parameter_mmin": 0.0625,
							"parameter_mmax": 16,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								1
							],
							"parameter_exponent": 4.0875
						}
					},
					"presentation": 1,
					"presentation_rect": [
						741.0,
						31.05,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-325",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						2125.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend lrate"
				}
			},
			{
				"box": {
					"id": "obj-326",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						2070.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvcurve",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Curve",
							"parameter_shortname": "Rv Curve",
							"parameter_type": 0,
							"parameter_mmin": -100,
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
						102.0,
						51.95,
						62.0,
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
					"orientation": 1,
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
						1210.0,
						2125.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvcurve"
				}
			},
			{
				"box": {
					"id": "obj-328",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						2070.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_tcurve",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Timbre Curve",
							"parameter_shortname": "T Curve",
							"parameter_type": 0,
							"parameter_mmin": -100,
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
						102.0,
						30.15,
						62.0,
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
					"orientation": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-329",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						2125.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend tcurve"
				}
			},
			{
				"box": {
					"id": "obj-330",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						2070.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_mcurve",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Pitch Mod Curve",
							"parameter_shortname": "M Curve",
							"parameter_type": 0,
							"parameter_mmin": -100,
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
						102.0,
						120.85000000000001,
						62.0,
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
					"orientation": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-331",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						2125.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mcurve"
				}
			},
			{
				"box": {
					"id": "obj-332",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_acurve",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Curve",
							"parameter_shortname": "A Curve",
							"parameter_type": 0,
							"parameter_mmin": -100,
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
						102.0,
						142.65,
						62.0,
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
					"orientation": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-333",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend acurve"
				}
			},
			{
				"box": {
					"id": "obj-334",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vwcurve",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Curve",
							"parameter_shortname": "VW Curve",
							"parameter_type": 0,
							"parameter_mmin": -100,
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
						102.0,
						73.75,
						62.0,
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
					"orientation": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-335",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vwcurve"
				}
			},
			{
				"box": {
					"id": "obj-336",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svcurve",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Curve",
							"parameter_shortname": "SV Curve",
							"parameter_type": 0,
							"parameter_mmin": -100,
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
						102.0,
						95.55000000000001,
						62.0,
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
					"orientation": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-337",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svcurve"
				}
			},
			{
				"box": {
					"id": "obj-338",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_tlr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Timbre Rate",
							"parameter_shortname": "T Rate",
							"parameter_type": 0,
							"parameter_mmin": 0.0625,
							"parameter_mmax": 16,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								1
							],
							"parameter_exponent": 4.0875
						}
					},
					"presentation": 1,
					"presentation_rect": [
						170.0,
						30.15,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-339",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend tlr"
				}
			},
			{
				"box": {
					"id": "obj-340",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_mlr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Pitch Mod Rate",
							"parameter_shortname": "M Rate",
							"parameter_type": 0,
							"parameter_mmin": 0.0625,
							"parameter_mmax": 16,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								1
							],
							"parameter_exponent": 4.0875
						}
					},
					"presentation": 1,
					"presentation_rect": [
						170.0,
						120.85000000000001,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-341",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mlr"
				}
			},
			{
				"box": {
					"id": "obj-342",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_alr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Rate",
							"parameter_shortname": "A Rate",
							"parameter_type": 0,
							"parameter_mmin": 0.0625,
							"parameter_mmax": 16,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								1
							],
							"parameter_exponent": 4.0875
						}
					},
					"presentation": 1,
					"presentation_rect": [
						170.0,
						142.65,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-343",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend alr"
				}
			},
			{
				"box": {
					"id": "obj-344",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvlr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Rate",
							"parameter_shortname": "RV Rate",
							"parameter_type": 0,
							"parameter_mmin": 0.0625,
							"parameter_mmax": 16,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								1
							],
							"parameter_exponent": 4.0875
						}
					},
					"presentation": 1,
					"presentation_rect": [
						170.0,
						51.95,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-345",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvlr"
				}
			},
			{
				"box": {
					"id": "obj-346",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vwlr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Rate",
							"parameter_shortname": "VW Rate",
							"parameter_type": 0,
							"parameter_mmin": 0.0625,
							"parameter_mmax": 16,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								1
							],
							"parameter_exponent": 4.0875
						}
					},
					"presentation": 1,
					"presentation_rect": [
						170.0,
						73.75,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-347",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vwlr"
				}
			},
			{
				"box": {
					"id": "obj-348",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svlr",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Rate",
							"parameter_shortname": "SV Rate",
							"parameter_type": 0,
							"parameter_mmin": 0.0625,
							"parameter_mmax": 16,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								1
							],
							"parameter_exponent": 4.0875
						}
					},
					"presentation": 1,
					"presentation_rect": [
						170.0,
						95.55000000000001,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-349",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svlr"
				}
			},
			{
				"box": {
					"id": "obj-350",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_toff",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Timbre Offset",
							"parameter_shortname": "T Offset",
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
						222.0,
						30.15,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-351",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend toff"
				}
			},
			{
				"box": {
					"id": "obj-352",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_moff",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Pitch Mod Offset",
							"parameter_shortname": "M Offset",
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
						222.0,
						120.85000000000001,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-353",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend moff"
				}
			},
			{
				"box": {
					"id": "obj-354",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_aoff",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Offset",
							"parameter_shortname": "A Offset",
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
						222.0,
						142.65,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-355",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend aoff"
				}
			},
			{
				"box": {
					"id": "obj-356",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvoff",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Offset",
							"parameter_shortname": "RV Offset",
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
						222.0,
						51.95,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-357",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvoff"
				}
			},
			{
				"box": {
					"id": "obj-358",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vwoff",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Offset",
							"parameter_shortname": "VW Offset",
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
						222.0,
						73.75,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-359",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vwoff"
				}
			},
			{
				"box": {
					"id": "obj-360",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svoff",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Offset",
							"parameter_shortname": "SV Offset",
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
						222.0,
						95.55000000000001,
						46.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-361",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svoff"
				}
			},
			{
				"box": {
					"id": "obj-362",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						2180.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_mmute",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Pitch Mod Mute",
							"parameter_shortname": "M Mute",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Off",
								"On"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-363",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						2235.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mmute"
				}
			},
			{
				"box": {
					"id": "obj-364",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_amute",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Mute",
							"parameter_shortname": "A Mute",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Off",
								"On"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-365",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend amute"
				}
			},
			{
				"box": {
					"id": "obj-366",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvmute",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Mute",
							"parameter_shortname": "RV Mute",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Off",
								"On"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-367",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvmute"
				}
			},
			{
				"box": {
					"id": "obj-368",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vwmute",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Mute",
							"parameter_shortname": "VW Mute",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Off",
								"On"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-369",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vwmute"
				}
			},
			{
				"box": {
					"id": "obj-370",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svmute",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Mute",
							"parameter_shortname": "SV Mute",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Off",
								"On"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-371",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svmute"
				}
			},
			{
				"box": {
					"id": "obj-372",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_gcurve",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Curve Amount",
							"parameter_shortname": "Curve Amt",
							"parameter_type": 0,
							"parameter_mmin": -100,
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
						741.0,
						76.71666666666665,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-373",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend gcurve"
				}
			},
			{
				"box": {
					"id": "obj-374",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_goff",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Offset",
							"parameter_shortname": "Offset",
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
						741.0,
						122.38333333333331,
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
					"shownumber": 1
				}
			},
			{
				"box": {
					"id": "obj-375",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend goff"
				}
			},
			{
				"box": {
					"id": "obj-376",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_mrlo",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Pitch Mod Range Low",
							"parameter_shortname": "M Rng Lo",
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
						274.0,
						120.85000000000001,
						30.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-377",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mrlo"
				}
			},
			{
				"box": {
					"id": "obj-378",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_mrhi",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Pitch Mod Range High",
							"parameter_shortname": "M Rng Hi",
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
						317.0,
						120.85000000000001,
						30.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-379",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mrhi"
				}
			},
			{
				"box": {
					"id": "obj-380",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_mrlos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Pitch Mod Range Low Slope",
							"parameter_shortname": "M Rng Lo Sl",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-381",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mrlos"
				}
			},
			{
				"box": {
					"id": "obj-382",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_mrhis",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Pitch Mod Range High Slope",
							"parameter_shortname": "M Rng Hi Sl",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-383",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend mrhis"
				}
			},
			{
				"box": {
					"id": "obj-384",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_arlo",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Range Low",
							"parameter_shortname": "A Rng Lo",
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
						274.0,
						142.65,
						30.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-385",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend arlo"
				}
			},
			{
				"box": {
					"id": "obj-386",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1030.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_arhi",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Range High",
							"parameter_shortname": "A Rng Hi",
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
						317.0,
						142.65,
						30.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-387",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1030.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend arhi"
				}
			},
			{
				"box": {
					"id": "obj-388",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1120.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_arlos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Range Low Slope",
							"parameter_shortname": "A Rng Lo Sl",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-389",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1120.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend arlos"
				}
			},
			{
				"box": {
					"id": "obj-390",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1210.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_arhis",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Amp Range High Slope",
							"parameter_shortname": "A Rng Hi Sl",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-391",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1210.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend arhis"
				}
			},
			{
				"box": {
					"id": "obj-392",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1300.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvrlo",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Range Low",
							"parameter_shortname": "RV Rng Lo",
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
						274.0,
						51.95,
						30.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-393",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1300.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvrlo"
				}
			},
			{
				"box": {
					"id": "obj-394",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1390.0,
						2290.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvrhi",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Range High",
							"parameter_shortname": "RV Rng Hi",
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
						317.0,
						51.95,
						30.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-395",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1390.0,
						2345.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvrhi"
				}
			},
			{
				"box": {
					"id": "obj-396",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						40.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvrlos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Range Low Slope",
							"parameter_shortname": "RV Rng Lo Sl",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-397",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						40.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvrlos"
				}
			},
			{
				"box": {
					"id": "obj-398",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						130.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_rvrhis",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Revoice Range High Slope",
							"parameter_shortname": "RV Rng Hi Sl",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-399",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						130.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend rvrhis"
				}
			},
			{
				"box": {
					"id": "obj-400",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						220.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vwrlo",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Range Low",
							"parameter_shortname": "VW Rng Lo",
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
						274.0,
						73.75,
						30.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-401",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						220.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vwrlo"
				}
			},
			{
				"box": {
					"id": "obj-402",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						310.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vwrhi",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Range High",
							"parameter_shortname": "VW Rng Hi",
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
						317.0,
						73.75,
						30.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-403",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						310.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vwrhi"
				}
			},
			{
				"box": {
					"id": "obj-404",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						400.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vwrlos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Range Low Slope",
							"parameter_shortname": "VW Rng Lo Sl",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-405",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						400.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vwrlos"
				}
			},
			{
				"box": {
					"id": "obj-406",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						490.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_vwrhis",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Vowel Range High Slope",
							"parameter_shortname": "VW Rng Hi Sl",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-407",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						490.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend vwrhis"
				}
			},
			{
				"box": {
					"id": "obj-408",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						580.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svrlo",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Range Low",
							"parameter_shortname": "SV Rng Lo",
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
						274.0,
						95.55000000000001,
						30.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-409",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						580.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svrlo"
				}
			},
			{
				"box": {
					"id": "obj-410",
					"maxclass": "live.numbox",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						670.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svrhi",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Range High",
							"parameter_shortname": "SV Rng Hi",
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
						317.0,
						95.55000000000001,
						30.0,
						14.0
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
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-411",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						670.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svrhi"
				}
			},
			{
				"box": {
					"id": "obj-412",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						760.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svrlos",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Range Low Slope",
							"parameter_shortname": "SV Rng Lo Sl",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-413",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						760.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svrlos"
				}
			},
			{
				"box": {
					"id": "obj-414",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						850.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_svrhis",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "FM Range High Slope",
							"parameter_shortname": "SV Rng Hi Sl",
							"parameter_type": 2,
							"parameter_mmin": 0,
							"parameter_mmax": 2,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"12 dB",
								"24 dB",
								"48 dB"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-415",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						850.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend svrhis"
				}
			},
			{
				"box": {
					"id": "obj-416",
					"maxclass": "live.slider",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						940.0,
						2400.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"varname": "sh_glide",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Glide",
							"parameter_shortname": "Glide",
							"parameter_type": 0,
							"parameter_mmin": 0,
							"parameter_mmax": 2000,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 9,
							"parameter_initial": [
								0
							],
							"parameter_exponent": 3.3219,
							"parameter_units": "%.0f ms"
						}
					},
					"presentation": 1,
					"presentation_rect": [
						364.0,
						120.85000000000001,
						84.0,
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
					"orientation": 1,
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-417",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						940.0,
						2455.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend glide"
				}
			},
			{
				"box": {
					"id": "obj-33",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						1250.0,
						420.0,
						94.0,
						55.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						96.0,
						114.0,
						94.0,
						55.0
					],
					"varname": "sh_amenu",
					"filename": "sshaper.anchor.js",
					"parameter_enable": 0,
					"border": 0,
					"background": 0,
					"hidden": 1,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, slider and box can be automated. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-418",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 5,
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
						""
					],
					"text": "sel 0 1 2 3"
				}
			},
			{
				"box": {
					"id": "obj-419",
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
					"id": "obj-420",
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
					"text": "script show sh_list, script show sh_show, script show sh_line, script show sh_tpos, script show sh_mpos, script show sh_apos, script show sh_rvpos, script show sh_vwpos, script show sh_svpos, script hide Inharm Fade, script hide sh_aa, script hide sh_acurve, script hide sh_ad, script hide sh_alr, script hide sh_amp, script hide sh_anchorbtn, script hide sh_aoff, script hide sh_ar, script hide sh_arhi, script hide sh_arlo, script hide sh_as, script hide sh_astrip, script hide sh_edit, script hide sh_eq, script hide sh_eqfol, script hide sh_fea, script hide sh_fed, script hide sh_feh, script hide sh_fenv, script hide sh_fer, script hide sh_finh, script hide sh_fmamt, script hide sh_fnoise, script hide sh_follow, script hide sh_fstrip, script hide sh_glide, script hide sh_ha, script hide sh_hd, script hide sh_hr, script hide sh_hs, script hide sh_ja, script hide sh_jd, script hide sh_jr, script hide sh_js, script hide sh_mcurve, script hide sh_mlr, script hide sh_moff, script hide sh_mrhi, script hide sh_mrlo, script hide sh_na, script hide sh_nd, script hide sh_nr, script hide sh_ns, script hide sh_rvcurve, script hide sh_rvlr, script hide sh_rvoff, script hide sh_rvrhi, script hide sh_rvrlo, script hide sh_skey, script hide sh_sscale, script hide sh_svcurve, script hide sh_svlr, script hide sh_svoff, script hide sh_svrhi, script hide sh_svrlo, script hide sh_tcurve, script hide sh_tlr, script hide sh_toff, script hide sh_vowamt, script hide sh_vwcurve, script hide sh_vwlr, script hide sh_vwoff, script hide sh_vwrhi, script hide sh_vwrlo, script sendbox sh_list presentation_rect 0 27 210 142"
				}
			},
			{
				"box": {
					"id": "obj-421",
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
					"text": "script show sh_list, script show sh_follow, script show sh_eq, script show sh_fenv, script show sh_fstrip, script show sh_anchorbtn, script show sh_fea, script show sh_fed, script show sh_feh, script show sh_fer, script show sh_eqfol, script show sh_finh, script show sh_fnoise, script show sh_tpos, script show sh_mpos, script show sh_apos, script show sh_rvpos, script show sh_vwpos, script show sh_svpos, script hide Inharm Fade, script hide sh_aa, script hide sh_acurve, script hide sh_ad, script hide sh_alr, script hide sh_amp, script hide sh_aoff, script hide sh_ar, script hide sh_arhi, script hide sh_arlo, script hide sh_as, script hide sh_astrip, script hide sh_edit, script hide sh_fmamt, script hide sh_glide, script hide sh_ha, script hide sh_hd, script hide sh_hr, script hide sh_hs, script hide sh_ja, script hide sh_jd, script hide sh_jr, script hide sh_js, script hide sh_line, script hide sh_mcurve, script hide sh_mlr, script hide sh_moff, script hide sh_mrhi, script hide sh_mrlo, script hide sh_na, script hide sh_nd, script hide sh_nr, script hide sh_ns, script hide sh_rvcurve, script hide sh_rvlr, script hide sh_rvoff, script hide sh_rvrhi, script hide sh_rvrlo, script hide sh_show, script hide sh_skey, script hide sh_sscale, script hide sh_svcurve, script hide sh_svlr, script hide sh_svoff, script hide sh_svrhi, script hide sh_svrlo, script hide sh_tcurve, script hide sh_tlr, script hide sh_toff, script hide sh_vowamt, script hide sh_vwcurve, script hide sh_vwlr, script hide sh_vwoff, script hide sh_vwrhi, script hide sh_vwrlo, script sendbox sh_list presentation_rect 0 27 96 142"
				}
			},
			{
				"box": {
					"id": "obj-422",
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
					"text": "script show sh_list, script show sh_amp, script show sh_astrip, script show sh_ha, script show sh_hd, script show sh_hs, script show sh_hr, script show sh_ja, script show sh_jd, script show sh_js, script show sh_jr, script show sh_na, script show sh_nd, script show sh_ns, script show sh_nr, script show sh_aa, script show sh_ad, script show sh_as, script show sh_ar, script show sh_tpos, script show sh_mpos, script show sh_apos, script show sh_rvpos, script show sh_vwpos, script show sh_svpos, script hide Inharm Fade, script hide sh_acurve, script hide sh_alr, script hide sh_anchorbtn, script hide sh_aoff, script hide sh_arhi, script hide sh_arlo, script hide sh_edit, script hide sh_eq, script hide sh_eqfol, script hide sh_fea, script hide sh_fed, script hide sh_feh, script hide sh_fenv, script hide sh_fer, script hide sh_finh, script hide sh_fmamt, script hide sh_fnoise, script hide sh_follow, script hide sh_fstrip, script hide sh_glide, script hide sh_line, script hide sh_mcurve, script hide sh_mlr, script hide sh_moff, script hide sh_mrhi, script hide sh_mrlo, script hide sh_rvcurve, script hide sh_rvlr, script hide sh_rvoff, script hide sh_rvrhi, script hide sh_rvrlo, script hide sh_show, script hide sh_skey, script hide sh_sscale, script hide sh_svcurve, script hide sh_svlr, script hide sh_svoff, script hide sh_svrhi, script hide sh_svrlo, script hide sh_tcurve, script hide sh_tlr, script hide sh_toff, script hide sh_vowamt, script hide sh_vwcurve, script hide sh_vwlr, script hide sh_vwoff, script hide sh_vwrhi, script hide sh_vwrlo, script sendbox sh_list presentation_rect 0 27 96 142"
				}
			},
			{
				"box": {
					"id": "obj-423",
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
					"text": "script show sh_list, script show sh_edit, script show sh_tcurve, script show sh_tlr, script show sh_toff, script show Inharm Fade, script show sh_mcurve, script show sh_mlr, script show sh_moff, script show sh_glide, script show sh_mrlo, script show sh_mrhi, script show sh_acurve, script show sh_alr, script show sh_aoff, script show sh_arlo, script show sh_arhi, script show sh_rvcurve, script show sh_rvlr, script show sh_rvoff, script show sh_rvrlo, script show sh_rvrhi, script show sh_skey, script show sh_sscale, script show sh_vwcurve, script show sh_vwlr, script show sh_vwoff, script show sh_vowamt, script show sh_vwrlo, script show sh_vwrhi, script show sh_svcurve, script show sh_svlr, script show sh_svoff, script show sh_fmamt, script show sh_svrlo, script show sh_svrhi, script show sh_tpos, script show sh_mpos, script show sh_apos, script show sh_rvpos, script show sh_vwpos, script show sh_svpos, script hide sh_aa, script hide sh_ad, script hide sh_amp, script hide sh_anchorbtn, script hide sh_ar, script hide sh_as, script hide sh_astrip, script hide sh_eq, script hide sh_eqfol, script hide sh_fea, script hide sh_fed, script hide sh_feh, script hide sh_fenv, script hide sh_fer, script hide sh_finh, script hide sh_fnoise, script hide sh_follow, script hide sh_fstrip, script hide sh_ha, script hide sh_hd, script hide sh_hr, script hide sh_hs, script hide sh_ja, script hide sh_jd, script hide sh_jr, script hide sh_js, script hide sh_line, script hide sh_na, script hide sh_nd, script hide sh_nr, script hide sh_ns, script hide sh_show, script sendbox sh_list presentation_rect 0 27 96 142"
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
						"obj-13",
						0
					],
					"destination": [
						"obj-18",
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
						"obj-17",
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
						"obj-18",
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
						"obj-19",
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
						"obj-1",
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
						"obj-33",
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
						"obj-1",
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
						"obj-1",
						1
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
						"obj-1",
						2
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
						"obj-1",
						3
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
						"obj-1",
						4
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
						"obj-1",
						4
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
						"obj-1",
						4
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
						"obj-1",
						5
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
						"obj-28",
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-23",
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
						"obj-24",
						0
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
						"obj-37",
						3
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
						"obj-22",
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
						"obj-22",
						2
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
						"obj-22",
						3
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
						"obj-25",
						0
					],
					"destination": [
						"obj-39",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-39",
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
						"obj-21",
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
						"obj-20",
						0
					],
					"destination": [
						"obj-41",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-41",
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
						"obj-41",
						1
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
						"obj-41",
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
						"obj-26",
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
						"obj-31",
						0
					],
					"destination": [
						"obj-43",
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
						"obj-44",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-28",
						0
					],
					"destination": [
						"obj-45",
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
						"obj-46",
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
						"obj-47",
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
						"obj-47",
						1
					],
					"destination": [
						"obj-49",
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
						"obj-51",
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
						"obj-51",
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
						"obj-52",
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
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-48",
						1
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
						"obj-53",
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
						"obj-49",
						1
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
						"obj-54",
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
						"obj-55",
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
						"obj-48",
						2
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
						"obj-56",
						0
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
						"obj-49",
						2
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
						"obj-58",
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
						"obj-48",
						3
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
						"obj-59",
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
						"obj-49",
						3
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
						"obj-61",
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
						"obj-48",
						4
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
						"obj-63",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-49",
						4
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
						"obj-64",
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
						"obj-48",
						5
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
						"obj-66",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-49",
						5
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
						"obj-67",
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
						"obj-48",
						6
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
						"obj-69",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-49",
						6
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
						"obj-70",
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
						"obj-48",
						7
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
						"obj-72",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-49",
						7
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
						"obj-73",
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
						"obj-37",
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
						"obj-41",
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
						"obj-42",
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
						"obj-38",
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
						"obj-34",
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
						"obj-39",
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
						"obj-40",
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
						"obj-43",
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
						"obj-44",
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
						"obj-45",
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
						"obj-46",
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
						"obj-1",
						8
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
						"obj-7",
						2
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
						"obj-1",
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
						"obj-77",
						0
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
						"obj-77",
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
						"obj-77",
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
						"obj-74",
						1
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
						"obj-79",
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
						"obj-79",
						0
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
						"obj-79",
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
						"obj-79",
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
						"obj-74",
						2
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
						"obj-1",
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
						"obj-24",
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						3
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
						"obj-83",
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
						"obj-74",
						4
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
						"obj-84",
						0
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
						"obj-85",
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
						"obj-74",
						5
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
						"obj-24",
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
						"obj-87",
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
						"obj-74",
						6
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
						"obj-33",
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
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						7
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
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						8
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
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						9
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
						"obj-26",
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
						"obj-27",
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
						"obj-33",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						10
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						11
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
						"obj-1",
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						12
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						13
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						14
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						15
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						16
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						17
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						18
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
						"obj-27",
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
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						19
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
						"obj-27",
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
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						20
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						21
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						22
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						23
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						24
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						25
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						26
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						27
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						28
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						29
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						30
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						31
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						32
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						33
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						34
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						35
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						36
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						37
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						38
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						39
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						40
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						41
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						42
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						43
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						44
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						45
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						46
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
						"obj-27",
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
						"obj-74",
						47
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
						"obj-27",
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
						"obj-171",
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
						"obj-74",
						48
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
						"obj-74",
						49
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						50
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
						"obj-28",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						51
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
						"obj-74",
						52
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						53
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
						"obj-74",
						54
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
						"obj-24",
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
						"obj-22",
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						55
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
						"obj-24",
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
						"obj-22",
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						56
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
						"obj-189",
						0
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
						"obj-189",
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
						"obj-189",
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
						"obj-74",
						57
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						58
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
						"obj-193",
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
						"obj-74",
						59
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						60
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						61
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						62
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						63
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						64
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						65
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						66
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						67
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						68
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						69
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						70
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						71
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						72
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						73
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						74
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						75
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						76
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						77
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						78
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						79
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						80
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						81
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						82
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						83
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						84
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						85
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						86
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
						"obj-30",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						87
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						88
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
						"obj-74",
						89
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						90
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						91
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						92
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						93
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
						"obj-1",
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						94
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						95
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						96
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						97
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						98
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						99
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						100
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						101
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						102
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						103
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						104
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
						"obj-27",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						105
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
						"obj-27",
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
						"obj-26",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						106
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
						"obj-24",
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
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						107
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
						"obj-24",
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
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						108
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
						"obj-24",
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
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						109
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						110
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
						"obj-24",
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
						"obj-22",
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
						"obj-74",
						111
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
						"obj-24",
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
						"obj-299",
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
						"obj-74",
						112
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
						"obj-24",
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
						"obj-74",
						113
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
						"obj-24",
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
						"obj-303",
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
						"obj-74",
						114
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
						"obj-24",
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
						"obj-22",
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						115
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
						"obj-24",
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
						"obj-74",
						116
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
						"obj-24",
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
						"obj-22",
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						117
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
						"obj-24",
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
						"obj-311",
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
						"obj-74",
						118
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
						"obj-24",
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
						"obj-74",
						119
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						120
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						121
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						122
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						123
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						124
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
						"obj-325",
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
						"obj-74",
						125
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
						"obj-327",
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
						"obj-74",
						126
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						127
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
						"obj-331",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-331",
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
						"obj-331",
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
						"obj-74",
						128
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
						"obj-1",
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						129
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
						"obj-1",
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						130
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
						"obj-1",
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						131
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
						"obj-1",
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						132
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
						"obj-341",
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
						"obj-1",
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
						"obj-25",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-74",
						133
					],
					"destination": [
						"obj-342",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-342",
						0
					],
					"destination": [
						"obj-343",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-343",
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
						"obj-343",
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
						"obj-74",
						134
					],
					"destination": [
						"obj-344",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-344",
						0
					],
					"destination": [
						"obj-345",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-345",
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
						"obj-345",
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
						"obj-74",
						135
					],
					"destination": [
						"obj-346",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-346",
						0
					],
					"destination": [
						"obj-347",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-347",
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
						"obj-347",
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
						"obj-74",
						136
					],
					"destination": [
						"obj-348",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-348",
						0
					],
					"destination": [
						"obj-349",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-349",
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
						"obj-349",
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
						"obj-74",
						137
					],
					"destination": [
						"obj-350",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-350",
						0
					],
					"destination": [
						"obj-351",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-351",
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
						"obj-351",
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
						"obj-74",
						138
					],
					"destination": [
						"obj-352",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-352",
						0
					],
					"destination": [
						"obj-353",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-353",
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
						"obj-353",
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
						"obj-74",
						139
					],
					"destination": [
						"obj-354",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-354",
						0
					],
					"destination": [
						"obj-355",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-355",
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
						"obj-355",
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
						"obj-74",
						140
					],
					"destination": [
						"obj-356",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-356",
						0
					],
					"destination": [
						"obj-357",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-357",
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
						"obj-357",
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
						"obj-74",
						141
					],
					"destination": [
						"obj-358",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-358",
						0
					],
					"destination": [
						"obj-359",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-359",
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
						"obj-359",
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
						"obj-74",
						142
					],
					"destination": [
						"obj-360",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-360",
						0
					],
					"destination": [
						"obj-361",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-361",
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
						"obj-361",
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
						"obj-74",
						143
					],
					"destination": [
						"obj-362",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-362",
						0
					],
					"destination": [
						"obj-363",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-363",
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
						"obj-363",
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
						"obj-74",
						144
					],
					"destination": [
						"obj-364",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-364",
						0
					],
					"destination": [
						"obj-365",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-365",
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
						"obj-365",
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
						"obj-74",
						145
					],
					"destination": [
						"obj-366",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-366",
						0
					],
					"destination": [
						"obj-367",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-367",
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
						"obj-367",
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
						"obj-74",
						146
					],
					"destination": [
						"obj-368",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-368",
						0
					],
					"destination": [
						"obj-369",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-369",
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
						"obj-369",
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
						"obj-74",
						147
					],
					"destination": [
						"obj-370",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-370",
						0
					],
					"destination": [
						"obj-371",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-371",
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
						"obj-371",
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
						"obj-74",
						148
					],
					"destination": [
						"obj-372",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-372",
						0
					],
					"destination": [
						"obj-373",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-373",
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
						"obj-373",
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
						"obj-74",
						149
					],
					"destination": [
						"obj-374",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-374",
						0
					],
					"destination": [
						"obj-375",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-375",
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
						"obj-375",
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
						"obj-74",
						150
					],
					"destination": [
						"obj-376",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-376",
						0
					],
					"destination": [
						"obj-377",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-377",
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
						"obj-377",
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
						"obj-74",
						151
					],
					"destination": [
						"obj-378",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-378",
						0
					],
					"destination": [
						"obj-379",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-379",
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
						"obj-379",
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
						"obj-74",
						152
					],
					"destination": [
						"obj-380",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-380",
						0
					],
					"destination": [
						"obj-381",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-381",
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
						"obj-381",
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
						"obj-74",
						153
					],
					"destination": [
						"obj-382",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-382",
						0
					],
					"destination": [
						"obj-383",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-383",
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
						"obj-383",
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
						"obj-74",
						154
					],
					"destination": [
						"obj-384",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-384",
						0
					],
					"destination": [
						"obj-385",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-385",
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
						"obj-385",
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
						"obj-74",
						155
					],
					"destination": [
						"obj-386",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-386",
						0
					],
					"destination": [
						"obj-387",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-387",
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
						"obj-387",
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
						"obj-74",
						156
					],
					"destination": [
						"obj-388",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-388",
						0
					],
					"destination": [
						"obj-389",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-389",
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
						"obj-389",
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
						"obj-74",
						157
					],
					"destination": [
						"obj-390",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-390",
						0
					],
					"destination": [
						"obj-391",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-391",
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
						"obj-391",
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
						"obj-74",
						158
					],
					"destination": [
						"obj-392",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-392",
						0
					],
					"destination": [
						"obj-393",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-393",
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
						"obj-393",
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
						"obj-74",
						159
					],
					"destination": [
						"obj-394",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-394",
						0
					],
					"destination": [
						"obj-395",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-395",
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
						"obj-395",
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
						"obj-74",
						160
					],
					"destination": [
						"obj-396",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-396",
						0
					],
					"destination": [
						"obj-397",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-397",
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
						"obj-397",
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
						"obj-74",
						161
					],
					"destination": [
						"obj-398",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-398",
						0
					],
					"destination": [
						"obj-399",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-399",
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
						"obj-399",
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
						"obj-74",
						162
					],
					"destination": [
						"obj-400",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-400",
						0
					],
					"destination": [
						"obj-401",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-401",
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
						"obj-401",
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
						"obj-74",
						163
					],
					"destination": [
						"obj-402",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-402",
						0
					],
					"destination": [
						"obj-403",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-403",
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
						"obj-403",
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
						"obj-74",
						164
					],
					"destination": [
						"obj-404",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-404",
						0
					],
					"destination": [
						"obj-405",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-405",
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
						"obj-405",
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
						"obj-74",
						165
					],
					"destination": [
						"obj-406",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-406",
						0
					],
					"destination": [
						"obj-407",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-407",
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
						"obj-407",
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
						"obj-74",
						166
					],
					"destination": [
						"obj-408",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-408",
						0
					],
					"destination": [
						"obj-409",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-409",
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
						"obj-409",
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
						"obj-74",
						167
					],
					"destination": [
						"obj-410",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-410",
						0
					],
					"destination": [
						"obj-411",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-411",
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
						"obj-411",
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
						"obj-74",
						168
					],
					"destination": [
						"obj-412",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-412",
						0
					],
					"destination": [
						"obj-413",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-413",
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
						"obj-413",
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
						"obj-74",
						169
					],
					"destination": [
						"obj-414",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-414",
						0
					],
					"destination": [
						"obj-415",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-415",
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
						"obj-415",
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
						"obj-74",
						170
					],
					"destination": [
						"obj-416",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-416",
						0
					],
					"destination": [
						"obj-417",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-417",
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
						"obj-417",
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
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
						"obj-7",
						1
					],
					"destination": [
						"obj-342",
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
						"obj-344",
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
						"obj-346",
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
						"obj-348",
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
						"obj-350",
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
						"obj-352",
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
						"obj-354",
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
						"obj-356",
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
						"obj-358",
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
						"obj-360",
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
						"obj-362",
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
						"obj-364",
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
						"obj-366",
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
						"obj-368",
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
						"obj-370",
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
						"obj-372",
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
						"obj-374",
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
						"obj-376",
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
						"obj-378",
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
						"obj-380",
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
						"obj-382",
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
						"obj-384",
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
						"obj-386",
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
						"obj-388",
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
						"obj-390",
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
						"obj-392",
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
						"obj-394",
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
						"obj-396",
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
						"obj-398",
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
						"obj-400",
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
						"obj-402",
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
						"obj-404",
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
						"obj-406",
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
						"obj-408",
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
						"obj-410",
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
						"obj-412",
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
						"obj-414",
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
						"obj-416",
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
						"obj-418",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-418",
						0
					],
					"destination": [
						"obj-420",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-420",
						0
					],
					"destination": [
						"obj-419",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-418",
						1
					],
					"destination": [
						"obj-421",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-421",
						0
					],
					"destination": [
						"obj-419",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-418",
						2
					],
					"destination": [
						"obj-422",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-422",
						0
					],
					"destination": [
						"obj-419",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-418",
						3
					],
					"destination": [
						"obj-423",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-423",
						0
					],
					"destination": [
						"obj-419",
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
						"obj-419",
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
						"obj-419",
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
				"name": "sshaper.sound.js",
				"bootpath": ".",
				"patcherrelativepath": ".",
				"type": "TEXT",
				"implicit": 1
			},
			{
				"name": "sshaper.list.js",
				"bootpath": ".",
				"patcherrelativepath": ".",
				"type": "TEXT",
				"implicit": 1
			},
			{
				"name": "sshaper.edit.js",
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
				"name": "sshaper~.mxo",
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