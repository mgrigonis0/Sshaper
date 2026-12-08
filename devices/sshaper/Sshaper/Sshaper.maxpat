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
			820.0,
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
		"devicewidth": 820.0,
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
						510.0,
						27.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						0.0,
						510.0,
						27.0
					],
					"filename": "sshaper.header.js",
					"parameter_enable": 0,
					"border": 0,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along + and -, left to right, the tones aim low .. mids .. high, and the SPREAD knob (bottom-right) sets how far around the aim they land; along the rings, a little .. a lot of change; the distance from the centre is the strength. Let go to keep it: a new point on the TIMBRE line. MOVEMENT circle (right): + (more tones wobble, or deeper), the third arc (a new speed, slow .. fast; the distance: how many tones take it), - (tones calm); the SYNC knob sets how much the tones move together, AMP DRIFT how deep each moving tone's loudness rises and falls over bars: a new point on the MOVEMENT line. LINES: each line has Drag, Road and Seq; shift and stretch move a road or a sequence. SHAPE: the EQ curve (alt-drag a bump: its width); F is the filter (drag up / down: resonance); the FILTER envelope (its AMOUNT knob: how far it moves F) and the AMP envelope beside it. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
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
						960.0,
						520.0,
						110.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						555.0,
						27.0,
						110.0,
						142.0
					],
					"filename": "sshaper.tone.js",
					"parameter_enable": 0,
					"border": 0,
					"varname": "sh_tone",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along + and -, left to right, the tones aim low .. mids .. high, and the SPREAD knob (bottom-right) sets how far around the aim they land; along the rings, a little .. a lot of change; the distance from the centre is the strength. Let go to keep it: a new point on the TIMBRE line. MOVEMENT circle (right): + (more tones wobble, or deeper), the third arc (a new speed, slow .. fast; the distance: how many tones take it), - (tones calm); the SYNC knob sets how much the tones move together, AMP DRIFT how deep each moving tone's loudness rises and falls over bars: a new point on the MOVEMENT line. LINES: each line has Drag, Road and Seq; shift and stretch move a road or a sequence. SHAPE: the EQ curve (alt-drag a bump: its width); F is the filter (drag up / down: resonance); the FILTER envelope (its AMOUNT knob: how far it moves F) and the AMP envelope beside it. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-22",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						500.0,
						700.0,
						88.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						27.0,
						88.0,
						142.0
					],
					"filename": "sshaper.follow.js",
					"parameter_enable": 0,
					"border": 0,
					"varname": "sh_follow",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along + and -, left to right, the tones aim low .. mids .. high, and the SPREAD knob (bottom-right) sets how far around the aim they land; along the rings, a little .. a lot of change; the distance from the centre is the strength. Let go to keep it: a new point on the TIMBRE line. MOVEMENT circle (right): + (more tones wobble, or deeper), the third arc (a new speed, slow .. fast; the distance: how many tones take it), - (tones calm); the SYNC knob sets how much the tones move together, AMP DRIFT how deep each moving tone's loudness rises and falls over bars: a new point on the MOVEMENT line. LINES: each line has Drag, Road and Seq; shift and stretch move a road or a sequence. SHAPE: the EQ curve (alt-drag a bump: its width); F is the filter (drag up / down: resonance); the FILTER envelope (its AMOUNT knob: how far it moves F) and the AMP envelope beside it. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"background": 1,
					"hidden": 1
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
					"text": "patch 2026-12-07b"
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
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along + and -, left to right, the tones aim low .. mids .. high, and the SPREAD knob (bottom-right) sets how far around the aim they land; along the rings, a little .. a lot of change; the distance from the centre is the strength. Let go to keep it: a new point on the TIMBRE line. MOVEMENT circle (right): + (more tones wobble, or deeper), the third arc (a new speed, slow .. fast; the distance: how many tones take it), - (tones calm); the SYNC knob sets how much the tones move together, AMP DRIFT how deep each moving tone's loudness rises and falls over bars: a new point on the MOVEMENT line. LINES: each line has Drag, Road and Seq; shift and stretch move a road or a sequence. SHAPE: the EQ curve (alt-drag a bump: its width); F is the filter (drag up / down: resonance); the FILTER envelope (its AMOUNT knob: how far it moves F) and the AMP envelope beside it. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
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
						665.0,
						0.0,
						155.0,
						169.0
					],
					"kind": 1,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along + and -, left to right, the tones aim low .. mids .. high, and the SPREAD knob (bottom-right) sets how far around the aim they land; along the rings, a little .. a lot of change; the distance from the centre is the strength. Let go to keep it: a new point on the TIMBRE line. MOVEMENT circle (right): + (more tones wobble, or deeper), the third arc (a new speed, slow .. fast; the distance: how many tones take it), - (tones calm); the SYNC knob sets how much the tones move together, AMP DRIFT how deep each moving tone's loudness rises and falls over bars: a new point on the MOVEMENT line. LINES: each line has Drag, Road and Seq; shift and stretch move a road or a sequence. SHAPE: the EQ curve (alt-drag a bump: its width); F is the filter (drag up / down: resonance); the FILTER envelope (its AMOUNT knob: how far it moves F) and the AMP envelope beside it. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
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
						400.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						27.0,
						400.0,
						142.0
					],
					"varname": "sh_line",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along + and -, left to right, the tones aim low .. mids .. high, and the SPREAD knob (bottom-right) sets how far around the aim they land; along the rings, a little .. a lot of change; the distance from the centre is the strength. Let go to keep it: a new point on the TIMBRE line. MOVEMENT circle (right): + (more tones wobble, or deeper), the third arc (a new speed, slow .. fast; the distance: how many tones take it), - (tones calm); the SYNC knob sets how much the tones move together, AMP DRIFT how deep each moving tone's loudness rises and falls over bars: a new point on the MOVEMENT line. LINES: each line has Drag, Road and Seq; shift and stretch move a road or a sequence. SHAPE: the EQ curve (alt-drag a bump: its width); F is the filter (drag up / down: resonance); the FILTER envelope (its AMOUNT knob: how far it moves F) and the AMP envelope beside it. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-23",
					"maxclass": "sshaper.eq",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						600.0,
						700.0,
						422.0,
						142.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						243.0,
						27.0,
						422.0,
						142.0
					],
					"varname": "sh_eq",
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along + and -, left to right, the tones aim low .. mids .. high, and the SPREAD knob (bottom-right) sets how far around the aim they land; along the rings, a little .. a lot of change; the distance from the centre is the strength. Let go to keep it: a new point on the TIMBRE line. MOVEMENT circle (right): + (more tones wobble, or deeper), the third arc (a new speed, slow .. fast; the distance: how many tones take it), - (tones calm); the SYNC knob sets how much the tones move together, AMP DRIFT how deep each moving tone's loudness rises and falls over bars: a new point on the MOVEMENT line. LINES: each line has Drag, Road and Seq; shift and stretch move a road or a sequence. SHAPE: the EQ curve (alt-drag a bump: its width); F is the filter (drag up / down: resonance); the FILTER envelope (its AMOUNT knob: how far it moves F) and the AMP envelope beside it. Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.",
					"annotation_name": "Sshaper",
					"hidden": 1
				}
			},
			{
				"box": {
					"id": "obj-24",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						500.0,
						480.0,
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
					"id": "obj-25",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						900.0,
						480.0,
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
					"id": "obj-26",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 3,
					"patching_rect": [
						500.0,
						680.0,
						80.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "route p hdr"
				}
			},
			{
				"box": {
					"id": "obj-27",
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
					"id": "obj-28",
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
					"id": "obj-29",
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
					"id": "obj-30",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						960.0,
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
					"id": "obj-31",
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
					"id": "obj-32",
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
					"id": "obj-33",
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
					"id": "obj-34",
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
					"id": "obj-35",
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
					"id": "obj-36",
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
					"id": "obj-37",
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
					"id": "obj-38",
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
					"id": "obj-39",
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
					"id": "obj-40",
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
					"id": "obj-41",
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
					"id": "obj-42",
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
					"id": "obj-43",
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
					"id": "obj-44",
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
					"id": "obj-45",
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
					"id": "obj-46",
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
					"id": "obj-47",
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
					"id": "obj-48",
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
					"id": "obj-49",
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
					"id": "obj-50",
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
					"id": "obj-51",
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
					"id": "obj-52",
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
					"id": "obj-53",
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
					"id": "obj-54",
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
					"id": "obj-55",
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
					"id": "obj-56",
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
					"id": "obj-57",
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
					"id": "obj-58",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 54,
					"patching_rect": [
						40.0,
						760.0,
						900.0,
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
						""
					],
					"text": "route mode order fade inh noise tilt mmode page finh fnoise anchor eqlo eqlg eq1o eq1g eq2o eq2g eqho eqhg eqfo eqfr fes fea fed feh fer aa ad as ar mamt fep fee fca fcd fcr ai ap ae aca acd acr eq3o eq3g eq1q eq2q eq3q eqfol fslope spread sync feamt adrift"
				}
			},
			{
				"box": {
					"id": "obj-59",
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
					"text": "defaults mode 0 order 0 fade 40 inh 0 noise 0 tilt 0 mmode 0 finh 100 fnoise 100 anchor 45 eqlo 0 eqlg 0 eq1o 2 eq1g 0 eq2o 4 eq2g 0 eqho 6 eqhg 0 eqfo 7.09 eqfr 0 fes 0 fea 5 fed 300 feh 0.4 fer 200 aa 5 ad 300 as 0 ar 80 mamt 100 fep 1 fee 0 fca 0 fcd 0 fcr 0 ai -60 ap 0 ae -60 aca 0 acd 0 acr 0 eq3o 5 eq3g 0 eq1q 0.83 eq2q 0.83 eq3q 0.83 eqfol 100 fslope 0 spread 1 sync 0 feamt 3 adrift 12"
				}
			},
			{
				"box": {
					"id": "obj-60",
					"maxclass": "live.dial",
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
					"id": "obj-62",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						120.0,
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
					}
				}
			},
			{
				"box": {
					"id": "obj-63",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						120.0,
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
					"id": "obj-64",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						200.0,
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
						200.0,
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
					"id": "obj-66",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						280.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"presentation": 1,
					"presentation_rect": [
						559.0,
						44.0,
						24.0,
						24.0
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
					"showname": 0,
					"shownumber": 0,
					"panelcolor": [
						0.12156862745098039,
						0.12156862745098039,
						0.12549019607843137,
						1.0
					],
					"dialcolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"activefgdialcolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"activedialcolor": [
						0.27450980392156865,
						0.6078431372549019,
						0.7725490196078432,
						1.0
					],
					"needlecolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"activeneedlecolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					]
				}
			},
			{
				"box": {
					"id": "obj-67",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						280.0,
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
					"id": "obj-68",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						360.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"presentation": 1,
					"presentation_rect": [
						559.0,
						74.0,
						24.0,
						24.0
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
					"showname": 0,
					"shownumber": 0,
					"panelcolor": [
						0.12156862745098039,
						0.12156862745098039,
						0.12549019607843137,
						1.0
					],
					"dialcolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"activefgdialcolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"activedialcolor": [
						0.27450980392156865,
						0.6078431372549019,
						0.7725490196078432,
						1.0
					],
					"needlecolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"activeneedlecolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					]
				}
			},
			{
				"box": {
					"id": "obj-69",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						360.0,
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
					"id": "obj-70",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						440.0,
						800.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"presentation": 1,
					"presentation_rect": [
						559.0,
						104.0,
						24.0,
						24.0
					],
					"varname": "Tilt",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Tilt",
							"parameter_shortname": "Tilt",
							"parameter_type": 0,
							"parameter_mmin": -12,
							"parameter_mmax": 6,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 1,
							"parameter_initial": [
								0
							]
						}
					},
					"showname": 0,
					"shownumber": 0,
					"panelcolor": [
						0.12156862745098039,
						0.12156862745098039,
						0.12549019607843137,
						1.0
					],
					"dialcolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"activefgdialcolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"activedialcolor": [
						0.27450980392156865,
						0.6078431372549019,
						0.7725490196078432,
						1.0
					],
					"needlecolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"activeneedlecolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					]
				}
			},
			{
				"box": {
					"id": "obj-71",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						440.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend tilt"
				}
			},
			{
				"box": {
					"id": "obj-72",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						520.0,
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
						520.0,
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
					"id": "obj-74",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						600.0,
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
							"parameter_mmax": 1,
							"parameter_initial_enable": 1,
							"parameter_unitstyle": 0,
							"parameter_initial": [
								0
							],
							"parameter_enum": [
								"Lines",
								"Shape"
							]
						}
					}
				}
			},
			{
				"box": {
					"id": "obj-75",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						600.0,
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
					"id": "obj-76",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						680.0,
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
						680.0,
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
					"id": "obj-78",
					"maxclass": "live.dial",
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
					}
				}
			},
			{
				"box": {
					"id": "obj-79",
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
					"id": "obj-80",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						840.0,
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
					"id": "obj-81",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						840.0,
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
					"id": "obj-82",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						920.0,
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
					"id": "obj-83",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						920.0,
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
					"id": "obj-84",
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
					"id": "obj-85",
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
					"text": "prepend eqlg"
				}
			},
			{
				"box": {
					"id": "obj-86",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						120.0,
						910.0,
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
					"id": "obj-87",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						120.0,
						965.0,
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
					"id": "obj-88",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						200.0,
						910.0,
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
					"id": "obj-89",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						200.0,
						965.0,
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
					"id": "obj-90",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						280.0,
						910.0,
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
					"id": "obj-91",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						280.0,
						965.0,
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
					"id": "obj-92",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						360.0,
						910.0,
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
					"id": "obj-93",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						360.0,
						965.0,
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
					"id": "obj-94",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						440.0,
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
					"id": "obj-95",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						440.0,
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
					"id": "obj-96",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						520.0,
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
					"id": "obj-97",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						520.0,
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
					"id": "obj-98",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						600.0,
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
					"id": "obj-99",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						600.0,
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
					"id": "obj-100",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						680.0,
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
					"id": "obj-101",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						680.0,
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
					"id": "obj-102",
					"maxclass": "live.dial",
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
					"id": "obj-103",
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
					"text": "prepend fes"
				}
			},
			{
				"box": {
					"id": "obj-104",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						840.0,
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
							"parameter_unitstyle": 2,
							"parameter_initial": [
								5
							],
							"parameter_exponent": 3.0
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
						840.0,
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
					"id": "obj-106",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						920.0,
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
							"parameter_unitstyle": 2,
							"parameter_initial": [
								300
							],
							"parameter_exponent": 3.0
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
						920.0,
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
					"id": "obj-108",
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
								0.4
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
						1075.0,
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
					"id": "obj-110",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						120.0,
						1020.0,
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
							"parameter_unitstyle": 2,
							"parameter_initial": [
								200
							],
							"parameter_exponent": 3.0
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
						120.0,
						1075.0,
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
					"id": "obj-112",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						200.0,
						1020.0,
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
							"parameter_unitstyle": 2,
							"parameter_initial": [
								5
							],
							"parameter_exponent": 3.0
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
						200.0,
						1075.0,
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
					"id": "obj-114",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						280.0,
						1020.0,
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
							"parameter_unitstyle": 2,
							"parameter_initial": [
								300
							],
							"parameter_exponent": 3.0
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
						280.0,
						1075.0,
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
					"id": "obj-116",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						360.0,
						1020.0,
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
						360.0,
						1075.0,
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
					"id": "obj-118",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						440.0,
						1020.0,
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
							"parameter_unitstyle": 2,
							"parameter_initial": [
								80
							],
							"parameter_exponent": 3.0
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
						440.0,
						1075.0,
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
					"id": "obj-120",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						520.0,
						1020.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"presentation": 1,
					"presentation_rect": [
						559.0,
						134.0,
						24.0,
						24.0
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
					"showname": 0,
					"shownumber": 0,
					"panelcolor": [
						0.12156862745098039,
						0.12156862745098039,
						0.12549019607843137,
						1.0
					],
					"dialcolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"activefgdialcolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"activedialcolor": [
						0.27450980392156865,
						0.6078431372549019,
						0.7725490196078432,
						1.0
					],
					"needlecolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"activeneedlecolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					]
				}
			},
			{
				"box": {
					"id": "obj-121",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						520.0,
						1075.0,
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
					"id": "obj-122",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						600.0,
						1020.0,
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
					"id": "obj-123",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						600.0,
						1075.0,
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
					"id": "obj-124",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						680.0,
						1020.0,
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
					"id": "obj-125",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						680.0,
						1075.0,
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
					"id": "obj-126",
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
					"id": "obj-127",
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
					"text": "prepend fca"
				}
			},
			{
				"box": {
					"id": "obj-128",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						840.0,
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
					"id": "obj-129",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						840.0,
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
					"id": "obj-130",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						920.0,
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
					"id": "obj-131",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						920.0,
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
					"id": "obj-132",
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
					"id": "obj-133",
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
					"text": "prepend ai"
				}
			},
			{
				"box": {
					"id": "obj-134",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						120.0,
						1130.0,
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
					"id": "obj-135",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						120.0,
						1185.0,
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
					"id": "obj-136",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						200.0,
						1130.0,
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
					"id": "obj-137",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						200.0,
						1185.0,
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
					"id": "obj-138",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						280.0,
						1130.0,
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
					"id": "obj-139",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						280.0,
						1185.0,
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
					"id": "obj-140",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						360.0,
						1130.0,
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
					"id": "obj-141",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						360.0,
						1185.0,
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
					"id": "obj-142",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						440.0,
						1130.0,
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
					"id": "obj-143",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						440.0,
						1185.0,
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
					"id": "obj-144",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						520.0,
						1130.0,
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
					"id": "obj-145",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						520.0,
						1185.0,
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
					"id": "obj-146",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						600.0,
						1130.0,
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
					"id": "obj-147",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						600.0,
						1185.0,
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
					"id": "obj-148",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						680.0,
						1130.0,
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
					"id": "obj-149",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						680.0,
						1185.0,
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
					"id": "obj-150",
					"maxclass": "live.dial",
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
					"id": "obj-151",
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
					"text": "prepend eq2q"
				}
			},
			{
				"box": {
					"id": "obj-152",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						840.0,
						1130.0,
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
					"id": "obj-153",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						840.0,
						1185.0,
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
					"id": "obj-154",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						920.0,
						1130.0,
						44.0,
						48.0
					],
					"outlettype": [
						"",
						"float"
					],
					"presentation": 1,
					"presentation_rect": [
						167.0,
						44.0,
						24.0,
						24.0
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
					"hidden": 1,
					"showname": 0,
					"shownumber": 0,
					"panelcolor": [
						0.12156862745098039,
						0.12156862745098039,
						0.12549019607843137,
						1.0
					],
					"dialcolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"activefgdialcolor": [
						0.29411764705882354,
						0.2980392156862745,
						0.3058823529411765,
						1.0
					],
					"activedialcolor": [
						0.27450980392156865,
						0.6078431372549019,
						0.7725490196078432,
						1.0
					],
					"needlecolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"activeneedlecolor": [
						0.9372549019607843,
						0.9333333333333333,
						0.9372549019607843,
						1.0
					],
					"focusbordercolor": [
						0.0,
						0.0,
						0.0,
						0
					]
				}
			},
			{
				"box": {
					"id": "obj-155",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						920.0,
						1185.0,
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
					"id": "obj-156",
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
					"id": "obj-157",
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
					"text": "prepend fslope"
				}
			},
			{
				"box": {
					"id": "obj-158",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						120.0,
						1240.0,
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
					"id": "obj-159",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						120.0,
						1295.0,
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
					"id": "obj-160",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						200.0,
						1240.0,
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
							"parameter_mmax": 70,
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
					"id": "obj-161",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						200.0,
						1295.0,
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
					"id": "obj-162",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						280.0,
						1240.0,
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
								3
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
						280.0,
						1295.0,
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
					"id": "obj-164",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						360.0,
						1240.0,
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
					"id": "obj-165",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						360.0,
						1295.0,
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
					"id": "obj-166",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 3,
					"patching_rect": [
						1050.0,
						800.0,
						60.0,
						22.0
					],
					"outlettype": [
						"",
						"",
						""
					],
					"text": "sel 0 1"
				}
			},
			{
				"box": {
					"id": "obj-167",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						1050.0,
						830.0,
						300.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "script show sh_line, script show sh_tone, script show Inharmonic, script show Noise, script show Tilt, script show sh_mamt, script hide sh_follow, script hide sh_eq, script hide sh_eqfol"
				}
			},
			{
				"box": {
					"id": "obj-168",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"patching_rect": [
						1050.0,
						860.0,
						300.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "script show sh_follow, script show sh_eq, script show sh_eqfol, script hide sh_line, script hide sh_tone, script hide Inharmonic, script hide Noise, script hide Tilt, script hide sh_mamt"
				}
			},
			{
				"box": {
					"id": "obj-169",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						1050.0,
						890.0,
						80.0,
						22.0
					],
					"outlettype": [
						"",
						""
					],
					"text": "thispatcher"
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
						"obj-23",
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
						"obj-24",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-24",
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
						"obj-18",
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
						"obj-25",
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
						"obj-20",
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
						"obj-26",
						1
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
						"obj-26",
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
						"obj-19",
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
						"obj-27",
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
						"obj-22",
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
						"obj-23",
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
						"obj-21",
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
						"obj-1",
						7
					],
					"destination": [
						"obj-31",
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
						"obj-31",
						1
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
						"obj-32",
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
						"obj-33",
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
						0
					],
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
						1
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
						"obj-38",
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
						"obj-38",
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
						"obj-39",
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
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-32",
						2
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
						"obj-41",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-33",
						2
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
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-32",
						3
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
						"obj-33",
						3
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
						"obj-45",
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
						"obj-1",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-32",
						4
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
						"obj-47",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-33",
						4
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
						"obj-48",
						0
					],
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
						5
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
						"obj-33",
						5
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
						"obj-51",
						0
					],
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
						6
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
						"obj-53",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-33",
						6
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
						"obj-54",
						0
					],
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
						7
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
						"obj-56",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-33",
						7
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
						"obj-57",
						0
					],
					"destination": [
						"obj-1",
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
						"obj-58",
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
						"obj-58",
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
						"obj-58",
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
						"obj-58",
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
						"obj-58",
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
						"obj-58",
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
						"obj-58",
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
						"obj-58",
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
						"obj-1",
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
						"obj-61",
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
						"obj-61",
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
						"obj-58",
						1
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
						"obj-63",
						0
					],
					"destination": [
						"obj-1",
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
						"obj-19",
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
						"obj-65",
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
						"obj-58",
						3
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
						"obj-67",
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
						"obj-58",
						4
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
						"obj-69",
						0
					],
					"destination": [
						"obj-1",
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
						"obj-21",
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
						"obj-71",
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
						"obj-58",
						6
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
						"obj-73",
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
						"obj-73",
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
						"obj-58",
						7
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
						"obj-19",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						8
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						9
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						10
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
						"obj-21",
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						11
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						12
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						13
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						14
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						15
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						16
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
						"obj-58",
						17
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
						"obj-58",
						18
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						19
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
						"obj-23",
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
						"obj-58",
						20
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
						"obj-101",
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
						"obj-58",
						21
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
						"obj-58",
						22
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
						"obj-58",
						23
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						24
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						25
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						26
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						27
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						28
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						29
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						30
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
						"obj-21",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						31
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						32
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						33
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						34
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						35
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						36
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						37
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						38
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						39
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						40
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						41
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						42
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
						"obj-58",
						43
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						44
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						45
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						46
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						47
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
						"obj-23",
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
						"obj-22",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						48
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
						"obj-23",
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
						"obj-22",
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
						"obj-19",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						49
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
						"obj-17",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						50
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
						"obj-18",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						51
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
						"obj-23",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-58",
						52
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
						"obj-18",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-74",
						0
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
						"obj-166",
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
						"obj-167",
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
						"obj-168",
						0
					],
					"destination": [
						"obj-169",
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