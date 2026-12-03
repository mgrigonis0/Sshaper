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
			758.0,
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
		"devicewidth": 758.0,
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
						660.0,
						352.0,
						55.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						114.0,
						352.0,
						55.0
					],
					"filename": "sshaper.view.js",
					"parameter_enable": 0,
					"border": 0,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along an arc, left to right, a few .. a lot of elements; the distance from the centre is the strength. Let go to keep it: a new point on the memory line. MOVEMENT circle (right): + (blocks join movement groups), the wave (groups get a new range and speed), - (blocks leave groups). MEMORY: Drag: drag along the line; Road: click commits to make a road, click a tag for its time; Seq: click a commit for a step, drag between two for a short road; each new note plays the next step (Order). Undo removes the last point.",
					"annotation_name": "Sshaper",
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-20",
					"maxclass": "jsui",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [
						900.0,
						660.0,
						96.0,
						169.0
					],
					"presentation": 1,
					"presentation_rect": [
						662.0,
						0.0,
						96.0,
						169.0
					],
					"filename": "sshaper.tone.js",
					"parameter_enable": 0,
					"border": 0,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along an arc, left to right, a few .. a lot of elements; the distance from the centre is the strength. Let go to keep it: a new point on the memory line. MOVEMENT circle (right): + (blocks join movement groups), the wave (groups get a new range and speed), - (blocks leave groups). MEMORY: Drag: drag along the line; Road: click commits to make a road, click a tag for its time; Seq: click a commit for a step, drag between two for a short road; each new note plays the next step (Order). Undo removes the last point.",
					"annotation_name": "Sshaper",
					"background": 1
				}
			},
			{
				"box": {
					"id": "obj-1",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 6,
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
					"text": "patch 2026-12-03c"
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
						160.0,
						80.0,
						50.0,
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
					"id": "obj-11",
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
					"id": "obj-12",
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
					"id": "obj-13",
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
					"id": "obj-14",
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
					"id": "obj-15",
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
					"id": "obj-16",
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
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along an arc, left to right, a few .. a lot of elements; the distance from the centre is the strength. Let go to keep it: a new point on the memory line. MOVEMENT circle (right): + (blocks join movement groups), the wave (groups get a new range and speed), - (blocks leave groups). MEMORY: Drag: drag along the line; Road: click commits to make a road, click a tag for its time; Seq: click a commit for a step, drag between two for a short road; each new note plays the next step (Order). Undo removes the last point.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-17",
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
						507.0,
						0.0,
						155.0,
						169.0
					],
					"kind": 1,
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along an arc, left to right, a few .. a lot of elements; the distance from the centre is the strength. Let go to keep it: a new point on the memory line. MOVEMENT circle (right): + (blocks join movement groups), the wave (groups get a new range and speed), - (blocks leave groups). MEMORY: Drag: drag along the line; Road: click commits to make a road, click a tag for its time; Seq: click a commit for a step, drag between two for a short road; each new note plays the next step (Order). Undo removes the last point.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-18",
					"maxclass": "sshaper.line",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						500.0,
						520.0,
						352.0,
						114.0
					],
					"outlettype": [
						""
					],
					"presentation": 1,
					"presentation_rect": [
						155.0,
						0.0,
						352.0,
						114.0
					],
					"annotation": "Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into + (add), the rings (blend into a newly rolled sound) or - (prune); along an arc, left to right, a few .. a lot of elements; the distance from the centre is the strength. Let go to keep it: a new point on the memory line. MOVEMENT circle (right): + (blocks join movement groups), the wave (groups get a new range and speed), - (blocks leave groups). MEMORY: Drag: drag along the line; Road: click commits to make a road, click a tag for its time; Seq: click a commit for a step, drag between two for a short road; each new note plays the next step (Order). Undo removes the last point.",
					"annotation_name": "Sshaper"
				}
			},
			{
				"box": {
					"id": "obj-21",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						500.0,
						650.0,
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
					"id": "obj-22",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"patching_rect": [
						700.0,
						740.0,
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
					"id": "obj-23",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 7,
					"patching_rect": [
						500.0,
						690.0,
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
						""
					],
					"text": "route mode order fade harm noise tilt"
				}
			},
			{
				"box": {
					"id": "obj-24",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 7,
					"patching_rect": [
						700.0,
						770.0,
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
						""
					],
					"text": "route mode order fade harm noise tilt"
				}
			},
			{
				"box": {
					"id": "obj-25",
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
							"parameter_initial": [
								0
							],
							"parameter_unitstyle": 0,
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
					"id": "obj-26",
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
					"id": "obj-27",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						140.0,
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
							"parameter_initial": [
								0
							],
							"parameter_unitstyle": 0,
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
					"id": "obj-28",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						140.0,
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
					"id": "obj-29",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						240.0,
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
						173.0,
						129.0,
						24.0,
						24.0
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
							"parameter_initial": [
								40
							],
							"parameter_unitstyle": 5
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
					"id": "obj-30",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						240.0,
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
					"id": "obj-31",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						340.0,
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
						670.0,
						38.0,
						24.0,
						24.0
					],
					"varname": "Harmonics",
					"parameter_enable": 1,
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_longname": "Harmonics",
							"parameter_shortname": "Harmonics",
							"parameter_type": 0,
							"parameter_mmin": -24,
							"parameter_mmax": 12,
							"parameter_initial_enable": 1,
							"parameter_initial": [
								0
							],
							"parameter_unitstyle": 4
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
					"id": "obj-32",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						340.0,
						855.0,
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
					"id": "obj-33",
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
						670.0,
						80.0,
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
							"parameter_initial": [
								0
							],
							"parameter_unitstyle": 4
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
					"id": "obj-34",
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
					"text": "prepend noise"
				}
			},
			{
				"box": {
					"id": "obj-35",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"patching_rect": [
						540.0,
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
						670.0,
						122.0,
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
							"parameter_mmin": -6,
							"parameter_mmax": 6,
							"parameter_initial_enable": 1,
							"parameter_initial": [
								0
							],
							"parameter_unitstyle": 1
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
					"id": "obj-36",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"patching_rect": [
						540.0,
						855.0,
						80.0,
						22.0
					],
					"outlettype": [
						""
					],
					"text": "prepend tilt"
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
						2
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
						3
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
						"obj-14",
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
						"obj-16",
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
						"obj-17",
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
						"obj-18",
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
						"obj-17",
						0
					],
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
						"obj-21",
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
						"obj-23",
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
						"obj-24",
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
						"obj-25",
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
						"obj-25",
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
						"obj-26",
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
						"obj-18",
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
						"obj-19",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-23",
						1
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
						"obj-24",
						1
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
						"obj-28",
						0
					],
					"destination": [
						"obj-1",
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
						"obj-19",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-23",
						2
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
						"obj-24",
						2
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
						"obj-29",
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
						"obj-30",
						0
					],
					"destination": [
						"obj-1",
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
						"obj-19",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-23",
						3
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
						"obj-24",
						3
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
						"obj-32",
						0
					],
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
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-23",
						4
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
						"obj-24",
						4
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
						"obj-34",
						0
					],
					"destination": [
						"obj-1",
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
						"obj-20",
						0
					]
				}
			},
			{
				"patchline": {
					"source": [
						"obj-23",
						5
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
						"obj-24",
						5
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
						"obj-36",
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
						"obj-7",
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
						1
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
						"obj-7",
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
						"obj-7",
						1
					],
					"destination": [
						"obj-35",
						0
					]
				}
			}
		],
		"dependency_cache": [
			{
				"name": "sshaper.view.js",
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
			}
		],
		"latency": 0,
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