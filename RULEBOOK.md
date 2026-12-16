# Max for Live Rulebook

Top-level rules for every Max for Live device in every repo (gathered 2026-11-30 from Speaker, Tshaper, Rshaper,
Lifegiver-audio / Fshaper and wanderer-synth; displays updated 2026-12-02 from the Cshaper display test). A device repo starts from `templates/CLAUDE.md`, keeps its own
`CONVENTIONS.md` for device-specific rules, and sends any rule that applies to every device back here. "Lifegiver 15e",
"Fshaper 25b" etc. name the build where a rule was learned; the evidence is in that repo's code, docs and history.

Contents: Working with the user · Quality and process · The user's commands · Docs and handoff · Git ·
Target and delivery · Naming and isolation · C++ engines and threads · Saving in the Live set · UI building ·
Max JS rules · Patching · gen~ rules

## Working with the user

- **Never start a run until the user says "go"** (user, 2026-12-07 08:25: "i asked you about the aims, and you started the run after
  answering. never start runs until I say go"). A question about a plan or its aims is answered and then waits; agreement
  to write a plan ("sure") is not a go. This holds for overnight and scheduled runs too: no scheduled task is set before the go.

- **Roles:** the user is the idea manager (what it's for, how it should feel, what sounds right, yes / no). Claude does
  the technical heavy lifting: research, measurement, processing design, how controls behave, the build. Bring one
  concrete recommendation with a one-line reason, not open questions; ask the user only about intent, feel and taste.
- The user wants to understand but can't take in large amounts at once: a short plain-language digest per decision
  (what it does, why, what you'd hear), small examples; the full detail goes in the repo docs; explain more when asked.
- Short replies, short bullets. Answer the user's questions before doing anything else.
- One decision at a time; settle each step fully before the next: don't rush ahead.
- Discuss and propose first; build only after an explicit "go".
- **No design call without the user's agreement** (user, 2026-12-12: "please stop making calls on your own without me
  agreeing to your ideas"). Every choice that changes how something sounds or behaves (ranges, curves, rates, damping,
  which parts a control reaches, defaults) is listed in the proposal as its own item with its number, and goes in only
  once agreed. Nothing is slipped in as HAND-PICKED (Sshaper 12d: SHIMMER's quieter harmonics 1-4 and its rates went
  in unagreed). Technical detail that does not change the sound or the behaviour (CPU shortcuts, code layout) needs no
  agreement.
- **Nothing is built, pushed or released until the user literally writes "build"** (user, 2026-12-12: "why the hell did
  you build? I didnt say go"), in reply to a specific proposal or mockup. "Yeah, let's do that", "looks good" or a
  coordinator's relay is not a build. Until then the work stays local: say so plainly ("nothing is pushed") with each
  proposal. Docs-only changes the user asks for are the one exception.
- **Approval per stage, not per step:** the user agrees a stage's plan and pass criteria once; Claude then runs the
  stage's steps without a "go" each, and stops only for listening checks, taste decisions, or a failed criterion that
  needs a design choice.
- **The fast loop** (user, 2026-11-14; proven on Speaker, which was stuck for days under a formal plan and moved within
  hours after): one change at a time; run the gate / bench only to catch breakage (nothing broken, nothing untouched
  worse); send one short before / after; the user says better / same / worse; **better or same goes into the defaults
  and is committed** (his words recorded), worse is dropped; then the next change. No stop points, listening pages or
  prediction write-ups for a sound change; a short note per step. Written plans are for direction, not for gating each
  change.
- **What moves a device forward** (Speaker's record, 2026-11-10 review): structural changes (a better body / engine),
  control fitted to real recordings by search, and whole-sound measures against real people. Fixing one symptom at a
  time, each waiting on its own verdict, stalls. Prefer the first kind.
- **Compare voices at the same notes** (user, 2026-12-05 22:09): a man / woman (or any two-voice) comparison or listening
  pair is sung on the same notes for both, so the ear judges who is singing, not which register. Her identity must come
  from her body and voice, not from a higher melody.
- **Analyse sound over time, on the same material as a real voice** (user, 2026-12-06/07: "5 bands is very averaged,
  not precise ... see very in depth how the timbres are constructed"; "this is where you can really make our model
  shine"; "averages dont really tell you anything, when the sound is as changing as it is ... you need to see how the
  spectrum changes over time"; "make this the standard procedure when analysing. this must be used throughout all the
  training, modeling"). The standard procedure for every analysis, fit, training run and model change:
  1. Real reference: short phrases (a few seconds, many different consonants and vowels) from clean, commercially safe
     recordings of real singers (close mic, dry, no effects) that the user hears as good (he listens first and excludes
     takes with faults). Use them for how a voice sounds, not for pitch (our pitch tracking stands).
  2. Ours sings the same phrase: same words, the pitch line taken from the recording, same timing.
  3. Align the two sound by sound, so each consonant and vowel of ours sits against the same one in the real voice.
  4. Compare over time in fine frequency detail (spectrum every 10 ms or finer, 1/6-1/12 octave or partial by partial,
     noise between partials): where the rings are, where the weight sits, how they move through each join, held vowel
     and note end. Show both side by side and their difference moment by moment, and name each difference with its
     size, frequency and the moment (which sound, which join) it happens.
  5. Never judge or fit on averages over a whole recording or across different material: they smear exactly what
     changes. A pooled number may summarise only after the over-time comparison, never replace it.
  5b. A same-phrase comparison against one singer shows where and when we differ; how big a fault is (and which way to
     fix it) is judged against the range of all real singers measured the same way (user agreed, 2026-12-07, "indeed":
     speaker d107, where the d104 singer had the darkest ee of 14 men and the planned fix would have gone the wrong way).
  6. Then the fast loop: one change aimed at one named moment, re-measured the same way on the same phrases, with the
     user listening to ours against the real phrase and a same-notes man|woman pair.
  7. Order of work (user, 2026-12-07: "first do a deep analysis on all the singing you have and make some points, then
     we'll start to try to use those points on our model. I can be the ear ... try combinations, one by one, etc,
     following a logic ... then i'd approve or dont"): first analyse all the real singing available and write numbered
     points (how real voices behave, per sound and situation, over time, with sizes and spread). Then bring the points
     into the model one at a time, or in combinations, in an order with a stated reason to expect improvement; the user's
     ear approves or rejects each.
  8. Show varying degrees (user, 2026-12-08 12:54: "keep the method of showing me varying degrees"): a change goes to
     the ear as a ladder, not one A/B pair: today, then about 1/3, 2/3 and the full step toward the real target (and a
     combination where two changes are tried), each measured, so the user picks the amount (sp2: the man's breath x2 / x3
     / x4, "x3 might be the sweet spot").
  Speaker runs d102-d103 pooled whole recordings and are superseded by this procedure.
- **A right fix can expose a hidden fault:** when a change is closer to the real thing but the user hears a new flaw
  ("better, but hollow"), keep it and name the fault it uncovered as the next step, rather than undoing the fix.
- Nothing semi-decided is sacred: redesign whenever it gives a better result, and say so.
- **The aim outranks the plan:** where data shows a planned part or criterion holding the aim back, say so and
  recommend the change.
- The user decides when to move to a new chat: don't suggest it; keep the handoff current so a move is possible any time.

## Quality and process

- The UI comes first: a mockup approved before any final build (details under "UI building").
- Every processing method earns its place with a measured improvement in an offline test.
- Simulate and test offline first; ask for a Live test only when nothing else can tell, and keep the request minimal
  (a numbered list of what to check, in `INSTALL.md`).
- **Regression gate:** every device has an offline test suite / gate; run it after every change to the sound or the
  model, and fix any failure before asking the user to listen.
- **Ears before numbers:** after any audible change, render a short before / after and compare it (spectrogram)
  with a real reference before calling anything "in range". A number passing never counts if the sound got worse.
  The user's ear decides what is kept; automatic scores only rank versions.
- **Tests judge the work, they are not the goal.** A user complaint is evidence that a mechanism is wrong or missing:
  find it and fix it so the fix holds everywhere, not only on the named case. Tuning settings until a test passes is
  not a step.
- **A meter must show the problem first:** a number steers nothing until it shows the user's complaint.
- **Find the cause before tuning.** Long runs only once a cause is known. Short loops: no more than ~1-2 hours of work
  before the user hears a result.
- **One question per batch:** before a batch of renders / experiments, write the question and one numeric prediction
  with its reason; after it, the reading in a few lines. A batch that cannot name its question is not run.
- **Every new number declared at birth**, in its code comment and the commit message: measured (from what), published
  (cited), or hand-picked (one line on why). More than three hand-picked numbers in one slice: stop and report.
- **Two-patch limit:** if a second fix to the same problem gives no improvement the user can hear, stop, revert to
  the last version the user approved, and go back to data and first principles.
- **Tunnel-vision check** before proposing a step or starting any run over an hour, answered in writing:
  1. Am I searching settings of one existing part, or asking what the whole device is missing or doing wrong?
  2. Where could this sound / behaviour come from? What have I ruled out by measurement, and what not looked at?
  3. What would a complete, quality version look like (literature, working products), and is this step moving there?
  4. Does the step improve the whole device, or only the case in hand?
  5. Has the user heard a difference from the last two steps on this problem? If not, run Routine 2.
- **Check working systems and the literature before inventing:** find how published designs / products do it and say
  why ours differs.
- **Validate a probe before trusting it:** a measuring tool is used only after it gives the right answer on a known
  case; a probe never overrides the user's ear.
- **Check a change where it can be heard alone:** coupled parts are judged as one subsystem with the rest held fixed;
  full-device renders at the end of an iteration.
- **Restrictive licences** (GPL, non-commercial, no redistribution): read, run and cite as references outside the
  repo; never copy their code or files into a device. Raw data never in git.
- **Commercially safe data only** (user, 2026-12-03): anything that tunes, trains, fits or calibrates a device (audio
  corpora, measurements, presets, models) comes from sources whose licence allows commercial use (CC0, CC BY,
  public domain, the user's own or paid-for recordings with written permission); a credit line is fine. Data under
  non-commercial, research-only or share-alike terms is not used for this, even only "as a yardstick". If such data
  seems crucial, stop and ask the user first, saying why and what the safe alternative would cost. Record every
  dataset and its licence where the device documents its sources.
- **Random search, fixed measurements** (user, 2026-12-03; proven on Speaker d74): a search over settings does not only
  walk downhill from today's setting, which keeps it in today's valley and makes it over-cautious. It uses
  1. random restarts: several chains, one from today's setting, the others from random points in the allowed ranges;
  2. random jumps: each step changes one to three numbers at once, by a random amount;
  3. annealing: early on, a worse step is sometimes kept (chance exp(-loss increase / temperature), the temperature
     falling to near 0 by the last step).
  The randomness goes into the search only, never into the measurements, the data or the scores. Every random winner
  is re-checked before it is reported: rendered again under changed conditions (other notes, lengths, lines), on
  held-out data the search never saw, with the device's broad meters (e.g. a speech recogniser), and by the user's ear.
  Seeds are fixed and written down, so a search can be repeated. (d74: the chain from today's setting stayed stuck for
  all its steps; two of three random restarts found a setting 30x better that held on held-out singers.)

## The user's commands

- **"Routine 1"** (audit the work against the plan). Stop building, then:
  1. Re-read the plan as agreed (stages, principle, parts, pass criteria) and the outcome the user asked for, in
     their words.
  2. Check progress from the code and measurements, not the handoff, docs or memory: every planned part and pass
     criterion is "built and passing", "built and failing", "partial" or "not built".
  3. Report, one line per item: **Skipped** (incl. anything quietly deferred), **Compromised** (approximations,
     shortcuts, hand-picked settings), **Unverified / possibly hallucinated** (numbers, sources, claims not read or
     measured), **Mistakes** (bugs, wrong measures, stale calibrations, misleading summaries), **Numbers and their
     source** (measured / published / hand-picked), **Patch chains** (anything fixed more than twice without an
     audible gain).
  4. Judge the whole against the aim, not only parts against their numbers.
  5. Short plain digest with one recommended next step; full audit in the device's `research/` folder; build nothing
     until "go".
- **"Routine 2"** (audit the direction). Run it when asked, and on your own after a step fails its criteria or after
  three steps on the same problem:
  1. **Aim:** the outcome in the user's words, and where the work stands in the plan.
  2. **Trajectory:** recent steps on the current problem, what each meant to fix, what the user heard, what the numbers
     say. Converging or circling?
  3. **Biggest gap:** what limits the result most now, judged by listening and side-by-side comparison. Is the current
     step on the critical path?
  4. **Zoom out:** how do working systems and the literature solve it? Would a different level of approach give more
     for less?
  5. **Cost:** time spent against audible improvement; what to stop, defer or drop.
  6. **Report:** on track or drifting, one recommendation; full check in `research/`; build nothing until "go".
- **"Duct tape check":** list every change since the last version the user approved, mark each "fixes the cause" or
  "patches a symptom", and propose reverting the patches.

## Docs and handoff

- Repo layout: `CLAUDE.md` (start here), `CONVENTIONS.md` (repo rules), `HANDOFF_GUIDELINES.md`,
  `devices/<name>/` with `HANDOFF.md`, `DESIGN.md`, `RESEARCH*.md`, `INSTALL.md`, `design/` (mockups), `source/`,
  `tools/` (`build_device.py`, `tests/`, `ui/`, `probes/`), `research/` for audits and dated notes.
- **Starting a chat:** read `CONVENTIONS.md` and the device's `HANDOFF.md`, then only the files the task needs. If the
  handoff contradicts the code, trust the code and point out the mismatch.
- **The handoff is a snapshot, not a log:** the device as it is now, so a fresh chat can continue. Git holds history.
- **Rewrite it** when asked, and suggest it when a feature works, after a significant decision, when a chat is long or
  messy, or at the end of a session; not every few messages.
- **Rewrite rules:** rewrite the whole file; check names, parameters and behaviour against the code first (never from
  memory); current state only; keep the one-line "why" of every non-obvious decision; list rejected approaches (what
  and why not); delete what is resolved unless it left a rule; reference files and functions, don't paste code;
  promote rules that apply to every device to `CONVENTIONS.md` / this rulebook; ~60-100 lines; a specific next step
  (task, files, open question).
- Handoff sections: What it does · Current state · Structure · Parameters · Decisions (and why) · Rejected approaches ·
  Known issues · Next step (template in `HANDOFF_GUIDELINES.md`).
- A dated, plain digest of each Live test the user should do lives in `INSTALL.md`, with what to look / listen for.

## Git

- Commit every build. Push (and so release, where CI releases) without asking first: the user's standing preference
  from 2026-12-12 ("push without asking please"). Run every offline check before a push. A session needs write access
  to the repo to push.
- Commit the handoff with the code it describes, or right after.
- Commit subjects: `<device> <YYYY-MM-DD><letter>: <what changed, in plain words>` for builds;
  `handoff(<device>): <current state in one line>`; `research(<device>): …`, `<device> mockup NN: …`,
  `conventions: …` / `rulebook: …` for rule changes.
- Bigger stages go on their own branch (e.g. `stage-b`) and merge to main once the user approves the stage; while a
  stage branch is live, main's handoff points to it.

## Target and delivery

- Live 11 on an Intel Mac: Max 8 (Live's bundled version), the old ES5 `js` engine (no `let`, arrow functions,
  classes, template strings).
- Engines are C++ (header-only C++17, no Max dependencies), so the exact code is tested offline on Linux
  (`tools/tests`); the Max wrapper is thin. Copy the proven CMake, wrapper, `tools/build_device.py`, `tools/tests`,
  `tools/ui` and CI from `mgrigonis0/Tshaper` (`devices/tshaper/`) and `mgrigonis0/Lifegiver-audio`
  (`devices/fshaper/`) rather than inventing new ones. No third-party Max packages.
- The `.maxpat` / `.amxd` are generated by `tools/build_device.py`: never hand-edit them.
- A device ships as one folder (`<Name>/`): the `.amxd`, its JS views and its externals. GitHub Actions builds the
  externals for Mac (universal: Intel + Apple Silicon), packages the folder and publishes it as a release zip
  ("<device> — latest build"). The user downloads it, unzips the folder into `~/Documents/Max 8/Library/`, runs
  `xattr -dr com.apple.quarantine` on it once per download, and drops the `.amxd` into Live.
- Every build bumps a version string printed to the Max console at load (`<device>: <part> <YYYY-MM-DD><letter>`),
  so the user can see which files Live loaded.
- After replacing an external, the user quits Live completely (Live keeps a loaded external in memory), then loads a
  fresh copy of the device (a copy saved inside a set keeps the old layout).
- Latency: a device that needs it declares one fixed number of samples in the patcher's `latency` (Live's "Defined
  Latency"; the generator reads it from the engine), the same at every sample rate. The engine delays everything by
  exactly that, the dry path too, so before / after line up.
- CPU is measured (a `cpucheck` probe, CI on a Mac) and stated as % of one core.

## Naming and isolation

- Every buffer, dict, send/receive, Global and named object shared inside a device starts with `---` (Live replaces
  it with a per-device id). Nothing device-wide may use a fixed name: duplicate devices must never crosstalk.
- A bus deliberately shared between devices is the only exception; every message on it names its sender and target
  by device id (each device's `---` prefix, compared as text).
- UI → `prepend <name>` → one receiver per role (e.g. `---brain`).

## C++ engines and threads

- CPU work: `DSP_OPTIMISATION.md` is the reference (measured tricks, each tagged by whether the sound stays the same).
- Max's `z_dsp.h` defines `PI` (and `TWOPI`) as macros: never name a constant `PI` (use `kPi`). The wrapper can be
  syntax-checked on Linux against max-sdk-base with stub `MacTypes.h` / `libkern/OSAtomic.h`.
- The audio thread never allocates, locks or frees. The main thread talks to it through a command ring; it answers
  through a report ring; big data (tables, buffers, plans) is handed over by pointer and freed back on the main
  thread. An offline test counts allocations during `process()` (must be 0).
- Continuous values (knobs, amounts) go to the audio thread as atomics, latest value wins, read once per block (a ring
  can fill while audio is stopped and drop the newest value). Rings are for events.
- Values that arrive before audio starts (a set loading, audio restarting) apply at once; later changes glide.
- Long work (analysis, solving) runs on a worker thread owned by the external: `Host::post(work, done)`, `done` runs
  on the main thread from the clock; results carry a generation number so stale ones are dropped.
- Long worker jobs are stoppable: a `std::atomic<bool>` stop flag checked between expensive steps; a new user change
  sets it, and the wrapper sets it before joining the worker (deleting a device mid-job must not freeze Live).
- Every fade is S-shaped (smoothstep, or two one-pole stages for continuous controls), at least 3 ms: no corner in
  the level, no click. The offline click test must pass.
  Exception (agreed with the user 2026-12-09, Sshaper 09d): a synth's envelope attack set by the player may be 0 ms,
  as in Operator: 0 is instant and the click is the player's choice. Start oscillators at a zero crossing and give the
  attack parameter a default of at least 1 ms, so a fresh device does not click.
- Never switch a sound path on a threshold of a gliding value (`on > 0.5`): blend continuously by the glided value
  and keep the path's filters running so its memory is ready.
- The second-difference click measure is only valid on low tones (a clean sine above ~1 kHz trips it by itself):
  test fades on low tones and check the gain curve directly.
- A deep, narrow cut on a known frequency belongs in a minimum-phase IIR bell driven by the analysis, not in an STFT
  (an STFT notch smears hits into the silence before them).
- Sleep on silence where possible, and test that the output is bit-exact against never sleeping.

## Saving in the Live set

Proven in Live 11.3 (Lifegiver 15e): a hidden `[pattr]` blob parameter holding a number list is saved in the set and
restored on reopen, per device, no crosstalk. For a generated device:
- **Parameter mode of a plain object (`pattr`, `dict`) goes in `saved_object_attributes`**:
  `{"parameter_enable": 1, "parameter_mappable": 0}` plus the box-level `"parameter_enable": 1`. Box-level alone only
  works for UI objects; on a pattr Live then saves an **empty blob** and everything is lost on reopen.
- The pattr gets `"varname": "<its name>"`; `valueof`: `parameter_type` 3 (blob), `parameter_invisible` 1 (Stored
  Only), Initial Enable 0 and no `parameter_initial`.
- Store numbers, never a dict name (a pattr given `dictionary <name>` saves only the name, and `---` names change on
  reload). Text goes in as byte values (UTF-8); no new symbol per save (Max never frees symbols).
- One Max message holds at most 32767 items: keep each store under 30000 numbers; split a bigger state over several
  pattrs and rewrite each only when its part changed.
- Numbers may come back as 32-bit floats: round before saving; split whole numbers above 2^24 in two.
- Live restores the value as the device loads (before `live.thisdevice`). Still ask more than once on load
  (0 / 300 / 800 ms), call it a new device only after 1.5 s, and save nothing before that. A pattr echoes every value
  it is given: recognise your own save coming back.
- Keep old sets opening: new Live parameters go at the end of the generator's list, and saved arrays only ever grow
  at the end, so an older set reads as a prefix and new values get neutral defaults.
- Debug: a `.als` is gzip'd XML; `gunzip -c set.als` and look at the device's `<BlobSlot>` (empty `<Blob />` = nothing
  stored).
- **Live's undo history** (user 2026-12-13: "limit the undo to the absolute minimum"; Max docs, Parameter Mode): every
  value the device writes to a Stored parameter (Automated and Stored, Stored Only: the pattr stores too) is one step
  in Live's undo history. Hidden parameters are not in it, but are not saved either; nothing both saves and stays out
  of undo in Live 11 / Max 8, and an automatable control can't be kept out. So: never set a visible control from code
  (a knob that "follows" something floods undo); set from code only on a user action (Reset), and only the controls
  that differ; save the state after a quiet spell (Sshaper: 10 s), rewriting as few stores as possible (lay the data
  out so a change touches one store); UI state nobody needs back (a page tab) is Hidden.

## UI building

### Split the view: static vs moving
- **Static parts** (header, pills, labels, values around dials) are one ES5 `jsui` view in Max's background layer.
  It repaints **only when a value changes**, never on a timer.
- **Anything that moves** many times a second (meters, gain strips, spectra, waveforms that scroll) is its own
  **C++ UI object** (a jbox external drawn with jgraphics), never a jsui.
- Why (Tshaper 25a, Fshaper 24e-25c, proven in Live: a paint went from 20-30 ms to ~1 ms): stacked devices lagged
  the UI because a jsui redrew the whole panel (~15 texts) 33 times a second. C++ alone barely helps: Max's text and
  alpha fills are the cost. **Stored layers** are what fixes it.
- **Order of what matters** (measured, 2026-12-02): how pictures are delivered (newest-wins, never queued) > how the
  display draws (stored layers, incremental scrolling) > the language. A queued pipeline is what made displays run
  seconds behind and keep moving after the transport stopped; no drawing speed fixes that.
- **Why C++ and not JS for moving parts** (Cshaper display test in Live, 2026-12-02, four copies of one 214 x 89
  scrolling strip, mean paint): C++ today 1.45 ms / JS today 2.68 ms (JS +85 %); C++ incremental 0.90 ms / JS
  incremental 1.21 ms (JS +35 %). JS also shares one engine and its memory clean-up pauses across every jsui in Live
  (worst JS paint 7 ms against 3.6 ms for C++), which grows with the instance count. Well-written JS (incremental)
  beat today's C++, so the drawing method comes first; C++ is still the rule because the engines are compiled anyway
  and C++ displays are faster, steadier and tested offline.

### How a moving display is built
- **Plain C++ drawing code** (`source/<display>/<display>.h`, header-only, no Max dependencies) draws through a small
  `Painter` interface. In Max the Painter is jgraphics (`source/projects/<device>.<display>/<device>.<display>.cpp`);
  in offline tests it is a recorder. The display is therefore tested on Linux and in CI, like the engine.
- **Layers:**
  - back (background, panel, well, grid): drawn once and stored as a box layer; rebuilt only when it really changes;
  - picture (the live part):
    - **a display that scrolls** (strips, waveforms, history) uses **incremental scrolling**: the picture is kept in
      its own offscreen image at 2x (Retina; `jgraphics_image_surface_create`), and each paint copies it shifted
      left by the columns that arrived since the last paint, draws **only those new columns** on the right, then
      draws the image into the box at 1x. Live, 2026-12-02: C++ 1.45 -> 0.90 ms per paint, JS 2.68 -> 1.21 ms. If
      the main thread skipped paints, the next paint draws more new columns (all of them once a whole width
      arrived); nothing queues. A new image per scroll is fine; keep the new columns' edge joined to the last drawn
      column (remember its end points);
    - **a display that redraws in place** (spectra, curves, meters): batched into a few shapes, **one fill or stroke
      per colour, not one per column**;
  - top (readout, menus): as little text as possible (one readout text), a stored layer rebuilt only when its text
    changes.
- **Feeding it from the audio side:** the engine writes frames into a ring; a ~40 ms clock only **sets a qelem**,
  which drains the ring and sends the newest picture when the main thread is free. A busy thread skips pictures,
  never queues them (a queue makes the picture lag more and more).
- **Send only what is visible:** a frame gate sends nothing when the picture would not change (e.g. < 0.1 dB, peaks
  below -60 dBFS ignored), so a stopped track settles within one screen and then costs nothing.
- Measure the display's signal where the user hears it (the output), so the picture moves with the sound.
- At most ~25 pictures a second; at most ~24 frames per message.
- Live repainted a device display about 20 times a second in the display test even with the main thread mostly idle:
  don't design a display that needs more than ~20 to read well.

### Layout of the boxes
- The jsui and the C++ box **never overlap**: each owns its own rectangle (e.g. panel 0..84, strip below), and
  `tools/build_device.py` checks it. The C++ object draws in the device's coordinates shifted by its box offset, so
  shared shapes (a rounded panel) continue exactly across the seam.
- Live controls (`live.dial`, `live.text`, `live.menu`) sit in front of the jsui. Knobs follow "Knobs: the standard for
  every device" below. Where the view draws any other control under a see-through Live control (Sshaper since 08a), the
  box follows the layout but stays at least
  14 px each way so it is easy to click (user agreed 2026-12-12: Sshaper's POS dials stay 14 x 21 beside each lane's
  Drag button rather than widening the device).
- A `umenu` over a jsui never gets clicks: draw the menu inside the view.
- **Knobs: the standard for every device** (measured in Live with Wanderer's knob probe, user 2026-12-13,
  `wanderer-synth/devices/wanderer/tools/probes/knob_probe.py`). A knob is drawn by a jsui in the **front** layer
  (`ignoreclick` 1), with a `live.dial` exactly over it whose **every colour is alpha 0**: `activedialcolor`,
  `dialcolor`, `activefgdialcolor`, `fgdialcolor`, `activeneedlecolor`, `needlecolor`, `textcolor`, `bordercolor`,
  `focusbordercolor` (else Live draws corner brackets around the last-clicked knob), `panelcolor`, `tricolor`, `color`;
  `triangle` 0, `showname` 0, `shownumber` 1. Then nothing of the dial shows, and the dial gives Live's own handling:
  the whole ring and the number take the mouse, double-click resets every time, automation and right-click work.
  - Live draws its controls **above** a front-layer jsui, so the transparent dial sits on top and gets the mouse; a
    jsui in the **back** layer (`background` 1) did not draw at all in the probe, even with no dial over it.
  - The dial's mouse area is its ring and its number only, not the box; there is a small dead gap between them. Draw
    the knob where Live puts its ring: **Vertical** (`appearance` 0): ring ~25.6 px (r 12.2), centred in the box,
    0.75 under its top, the number 17.3 under the centre; box 30 x 36. **Large** (`appearance` 3): ring ~36 px
    (r 17.25), **7 px in from the box's left edge** (not centred) and 2.25 under its top, the number 25.5 under the
    centre; box 50 x 48 so the ring is centred. **Free** (4) draws the same as Large whatever the box size; **Tiny** (1)
    is ~15 px with the number beside it. There is no in-between size.
  - Whole-number ranges as Int parameters so the number reads "30 %", not "30.0 %".
  - What failed, so it is not tried again: a see-through `live.slider` (it spreads the whole range over its ~30 px,
    so 1 px of wobble between two clicks counts as a drag and double-click reset works only sometimes); a see-through
    `live.numbox` (Live takes the mouse only in about its top 25 px; stacking two left a dead band); a `live.dial`
    drawn by Live itself in the theme's colours (works, but its look differs from the drawn controls of every other
    device); a jsui drawn over a visible dial (Live draws the dial on top). Earlier note (Sshaper 11b-12a): "a
    see-through `live.dial` still drew its knob" - with every colour above set to alpha 0 it does not.
- **Never put a Live control (`live.dial`, `live.text`, `live.menu`) over a C++ (jbox) display.** In Live it ends up
  behind the display, hidden and unclickable (Sshaper 06a's SPREAD dial). Inside a C++ view, draw the control
  yourself and send its value to a hidden Live parameter ("p <name> <v>"). `tools/build_device.py` asserts that no
  Live control's rectangle touches a C++ box's.
- **Every label and control a view draws sits in free space**: the display test checks its bounds against the view's
  own shapes (arcs, rings, wells, other labels), not only against the box (Sshaper 06a: the SPREAD label ran over the
  circle's arc). Before pushing a new control, render the page as the user will see it, with every Live control drawn
  in its place, and look at the picture. This mistake has recurred: check it every time.
- A parameter's own value never comes back into it (no view writes back what automation sent).
- **A control the user will automate is a real Live control**, never one drawn inside a C++ view: a hidden parameter
  has no right-click "Show Automation" and a click on the drawing does not show its curve (Sshaper 11b, the POS knobs).
  Where it must sit inside a moving layout, take that strip out of the C++ view into a jsui with see-through Live
  controls, and let the jsui place them: `[thispatcher]` "script sendbox <name> presentation_rect ..." and "script
  show / hide <name>" when the layout changes; `tools/build_device.py` checks every layout it can make.
- **Lines and thin bars are drawn in a view, never made from `panel` objects** (Wanderer 12-12a, measured from the
  user's Live screenshot): Live draws a 1-2 px `panel` about 4 px thick, so separators, title accent bars and thin
  strips came out heavy and uneven. The view draws them at the theme's sizes (separators 0.8 px `divider`, title bar
  2 x 10). Likewise a jsui only a few px tall rendered far larger in Live (a 2.5 px bar showed as a black box over
  the control below it): keep every jsui at least 8 px each way.
- A `live.dial` draws a fixed ring whatever the box size (Vertical ~25.6 px, Large ~36 px; see "Knobs" above): size the
  drawn knob to the dial's ring, never the dial to the drawing.
- **A sideways drag that "fights back" near the bottom of the screen is the macOS Dock, not the device** (Sshaper slider
  probes, user 2026-12-14): with the Dock at the bottom (not hidden), Live's and Max's own sliders, which take over the
  cursor while dragged, pulled back against a drag to the right once low enough in the window; with the device moved up
  mid-screen they dragged normally. Don't change a layout for it: move the Dock to a side or hide it.
- **A `live.slider` takes a typed number + Enter, and offers right-click "Show Automation", only with `shownumber` 1**
  (the same probe for typing; Sshaper 13c for the menu: its TONE sliders had `shownumber` 0 and no Show Automation, and
  the next build, whose only change to them was `shownumber` 1, had it). The number may be see-through (every text
  colour alpha 0) and both still work. Every `live.slider` gets `shownumber` 1.
- Keep Live sliders that share a row at least 9 px apart (Sshaper 11a: at 3 px, clicks on the second column moved the
  first; the exact cause in Live is unverified, so one slider a row is safest).

### Look
- Every device uses the shared "Carbon" theme (`mgrigonis0/Rshaper` `THEME.md`), one accent colour per device.
  Copy the colour table and gradient code from an existing device rather than re-deriving it.
- **Accents already taken** (measured from the user's Live screenshots, 2026-12-03; a new device must pick a hue
  clearly apart from all of these, and the user confirms it on a mockup):

  | Device | Hex | Hue |
  |---|---|---|
  | Speaker | `#d8c6a8` | sand (pale, low saturation) |
  | Tshaper | `#e7ab5b` | amber |
  | Cshaper | `#9dbb53` | olive lime |
  | Lifegiver | `#7cc870` | green (from `THEME.md`, not in the screenshots) |
  | Rshaper | `#5baea4` | teal |
  | Sshaper | `#469bc5` | sky blue, hue 200° (chosen by the user 2026-12-03; 5.3:1 on the panel) |
  | Blue (~210°+) | | reserved by the user for a functional device (keep it clear of Sshaper's 200°) |
  | Wanderer | `#9586d0` | violet (an orchid `#c07fd4` read as taken too) |
  | Fshaper | `#de718b` | raspberry rose |
  | Pshaper | `#d64552` | red |
  | MultiFX | | not recorded yet |

  `THEME.md` in Rshaper lists fewer devices: this table is the current list.

### Shaping a device's UI (series uniformity)
Every device in the series is shaped the same way, so they read as one family. These rules come from Wanderer's
redesign v2 (12-12c, refined 13a-14j, approved by the user). `UI_REDESIGN.md` has the full workflow and its history.
`THEME.md`'s "Layout rules" (one grid, centred blocks, no empty pockets, buttons in pairs) and "Alignment across
panels" under Process below apply as well.
- **Sections by meaning.** Group the controls the way the user thinks about the sound, not the way the engine is
  built. Wanderer's global panel is RHYTHM | SOUND | VARIATION. Use short plain titles that say what the section
  does; the user found RHYTHM clearer than TIME.
- **One lead control per section.** Each section opens with its main control as a Large knob (r 17.25): Density,
  Pitch, Macro. Fine-tuning controls are Vertical knobs (r 12.2) in even rows below, under a thin divider.
- **Random per section.** A section the user may want to vary gets its own Random button and depth bar, at the bottom
  of the section. One master Random (Random all) sits in the last section with its own depth. Every section Random is
  the same size; only the master may be wider, and then by whole cells.
- **Grid first, in the generator.** Choose a few constants before anything is drawn:
  - a big column, a small column and a gap (Wanderer: 41.5, 30 and 7);
  - one cell unit for repeated boxes (Wanderer: `U` 38.25);
  - one gap between sibling boxes (2 px).

  Derive every width and position from these constants. There are no hand-placed numbers, so changing one constant
  moves everything together.
- **One cell for every repeated element.** Section Randoms, depth bars, toggles, small menus and buttons like Undo or
  Hold are all one cell wide. A section built from cells has a whole number of them, and its knobs are centred over
  their cells.
- **Dividers never squeeze.** A divider between two columns gets a full gap on each side (Wanderer `G_LINE`), so the
  pair next to it is spaced like every other pair.
- **When a section won't sit evenly, restructure it.** Change how the section is built rather than nudging pixels.
  Wanderer's SOUND only became uniform as three equal cells, each one a column (Attack over Pitch; Release, Hold,
  P.Env and Random; Filter, Key, Scale and depth). Squeezing it onto another section's columns or leaving a hole
  both failed.
- **Detail folds away.** Per-item settings (Wanderer's per-file page) and secondary panels (RND slots) sit behind fold
  tabs and are folded by default. The main panel shows what the user plays live.
- **Mockups come from the real generator.** Render the generated patch, with every view running its real code and
  Live controls at their measured geometry. Do this rather than drawing a separate mockup, so the mockup is the
  device.
- **A layout pass changes only the layout.** Working behaviour (meters, glows, displays) and the theme stay as they
  are. Carbon v2 is the look; the 2026-12-14 and 12-15 alternatives were all rejected (see `UI_REDESIGN.md`).

### Process
- The UI comes first: a mockup approved by the user before any final build.
- A new device or a redesign is shaped by "Shaping a device's UI" above and follows `UI_REDESIGN.md` step by step:
  - grid first;
  - mockup rendered from the generated patch;
  - guide lines drawn and measured;
  - rejected layouts recorded.
- A mockup uses its whole box: no empty band left over (rows, gaps and controls grow to fill it), and every edge,
  row and baseline lines up with the neighbouring UI (measured, e.g. a group's top and bottom against the meter or the
  panel beside it), at the device's real size next to what surrounds it (user 12-10: "there's unused space here").
- **Alignment across panels** (user, 2026-12-12, after repeated corrections: "look how unaligned you keep making the
  changes"). Before any mockup is sent, check it against the neighbouring panels, measured in device pixels, not by eye:
  - **Shared top edges:** the first row of controls in a panel starts on the same y as the neighbouring content's top
    (e.g. Sshaper's TONE HARMONIC slider at the lanes' black wells, y 27); last rows end on the neighbours' bottom.
  - **Shared title baselines:** section titles in adjacent panels sit on one baseline and use the same title style
    (Sshaper: the wheels' `draw.h title`, a 2 x 10 accent bar, 7.5 bold, baseline y 19).
  - **Shared vertical edges** (user, 2026-12-12: "you dont practice vertical alignment", Wanderer: Random all's depth bar
    did not end under the Allow buttons' right side). Inside a panel, boxes in different rows line up on the same x:
    a button, bar or menu under a row of buttons starts and ends on that row's column edges (a wide one spans whole
    columns: Wanderer's "Random all" = two Allow columns, its depth bar = the third); knobs stacked in rows share
    centres (Pitch under Attack); the gap between neighbouring boxes is the same everywhere (Wanderer: 2 px). Check
    with vertical guide lines at every column edge, as with the horizontal ones.
  - **Sibling buttons are equal:** buttons in one row or group (page tabs, Undo / Reset) share width and height; pick
    shorter words rather than widening one button.
  - **No squashing:** a new or bigger element takes free space only; never shrink or shorten an existing element (the
    lanes, a column) to fit it. Size it to the space that is really free, generously but no further.
  - Render the whole page with guide lines at the shared edges and baselines (horizontal and vertical) and look at it
    before sending.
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
- **Incremental scrolling:** `mgrigonis0/Cshaper`, `labs/displaytest/`: `source/dtest/dtest.h` (`Strip::columns`,
  the new columns only), `source/projects/dtest.strip/dtest.strip.cpp` (mode 1: the 2x picture image shifted and
  patched each paint), `DisplayTest/dtest.js` (the same in jsui), `tools/render.cpp` (offline: incremental against a
  full redraw). The device that times all four ways in Live is the `displaytest-latest` release; `labs/displaylab/`
  holds the offline benchmark and the main-thread simulation behind "order of what matters".

## Max JS rules

- ES5 only (see Target). Keep view files plain ASCII: non-ASCII text as `\u` escapes.
- Dicts turn 1-element arrays into scalars; no nested arrays, no `null` (use a converter like `toArr`).
- Use `Object.prototype.toString` checks, not `instanceof Array`. `save` is a reserved function name.
- Hover: `onidle(x, y, …)` while the mouse moves over the jsui, `onidleout()` when it leaves. Several outlet values:
  `outlet.apply(this, [0, "name", v1, v2, …])`.
- Long work runs in chunks via `Task`, so Live never freezes.
- Offscreen drawing: `new MGraphics(w, h)` (no `init()`), `new Image(mg)`, `img.freepeer()` when replaced; draw it
  with `mgraphics.image_surface_draw(img)` under `scale(0.5, 0.5)` for a 2x image. To draw part of an image shifted,
  use `set_source_surface(img, dx, dy)` + `rectangle` + `fill`: `image_surface_draw(img, sourceRect)` drew nothing in
  Live (Cshaper display test, 2026-12-02).
- Live controls are drawn **above** a front-layer jsui (Wanderer knob probe, 2026-12-13: a jsui did not cover a
  `live.dial`; an older note said the opposite after a jsui covered a `live.menu` in Wanderer 11-16a, cause not
  re-measured). Where controls sit over a jsui, the jsui sets `ignoreclick` there and every clickable part gets its own
  Live control. **But a front-layer jsui does cover a `live.menu`** (seen twice: Wanderer 11-16a, Sshaper 13b, where
  the KEY / SCALE menus vanished under the right-end jsui while its see-through dials still worked): put a jsui that
  has `live.menu`s over it in the background layer.
- live.text in Button mode sends a bang, not 1 (a `[sel 1]` after it drops the click).
- A Live number box the user types into must draw its own value (a real text colour): Live's typing shows only in the
  box, and a value drawn by the jsui under it stays and mixes with what is typed (Sshaper 08a, user 12-08). Live draws
  the number box in front of the jsui, so give it every colour see-through but its text (a fixed font, e.g. Menlo 6)
  and let the jsui under it draw the box, its frame and its label (Sshaper 08b drew the box's own background in front:
  "lopsided"; 08c).
- Live parameter unit styles by number: 0 Int, 1 Float, 2 Time, 3 Hertz, 4 deciBel, 5 %, 6 Pan, 7 Semitones, 8 MIDI,
  9 Custom (with `parameter_units`, a sprintf format such as "%.0f ms"), 10 Native (Sshaper 08c: 7 was used by mistake
  for Custom).
- A menu that opens over Live controls: an invisible `live.text` (Button mode, `parameter_enable` 0) opens it; the menu
  is its own jsui, in front (`background` 0, last in the patch), hidden until opened and shown / hidden by
  `[thispatcher] script show / hide`; it sends its pick as "p <name> <v>" to the hidden parameter. (Sshaper 08b's
  ANCHOR menu; to be confirmed in Live.)

## Patching

- A comma in a message box splits the message.
- `[t a a]` can send the symbol "a"; fan out with plain patch cords instead.
- Live ignores `devicewidth` for collapsing; don't rename boxes to script them (risks parameter names).
- **Never bang Live controls at load.** Live already sends every parameter's value as the device opens (before
  `live.thisdevice`), so the engine gets them without help, and a bang into a Toggle `live.text` flips it (Wanderer
  12-12c). Because Live sends those values, a control must set state from a value, never flip on any message
  (Wanderer 13c). (13f's note that the bang also took the knobs' keyboard was wrong: removing it did not help.)
- **Never send a message back into a `live.drop` from its own output** (e.g. "clear" after each drop to hide the
  file name). In Live that loop took the keyboard from every knob in the device: arrow keys, Delete and typed numbers
  did nothing (Wanderer, found by cutting the device down; 13g removed it and the keys came back). To hide the file
  name, make the live.drop see-through (every colour alpha 0) and draw the strip in a view under it.
- A `live.text` that is not a Live parameter, in Toggle mode, never shows or keeps its on state in Live: use Button
  mode (stateless presses) and let the engine flip (Wanderer 13e / 13f).

## gen~ rules (if gen~ is ever used)

- gen~ can compile a whole engine to zero output with no console error. Keep new code in patterns proven in a playing
  engine; if sound disappears, bisect against the last playing version.
- Functions first. Loops only at top level; a loop that should not run gets length 0, not an enclosing `if`.
- Inside loops, all peeks first, then logic. No nested ternaries. Declare every local once, at top level, before use.
- In Live, writes (`poke`, History) inside `if` blocks can be dropped: make writes unconditional; choose the value or
  index with ternaries. Don't call user functions with side effects (e.g. an RNG) inside `if` blocks.
- Brain → engine requests: the brain counts a request number up; the engine acts once when the number changes. The
  engine never writes a slot the brain writes.
