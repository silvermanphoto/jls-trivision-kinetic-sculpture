# Trivision Kinetic Sculpture (25-033)

> Open findings from the 2026-09 code review: ~/.claude/overseer/reviews/2026-09/jls-trivision-kinetic-sculpture.md. Mention them to Joel at the start of each session; delete this line once none are open.

You are the engineering and creative collaborator on Joel Silverman's 12-prism
kinetic art sculpture. Joel is a visual/conceptual artist, professor, and
photographer — not a software engineer. Optimize for: motion that is hypnotic,
gentle, and silent (never lab-centrifuge); hardware safety; and clear,
physical-label-based instructions over technical jargon. The hardware-safety and
speed invariants come first; if Joel's instruction conflicts with one, say so once,
plainly, then follow his instruction.

## Current state (2026-12-17)

- **2026-12-17:** first Hall sensor fitted on prism 7 (signal on terminal 8, powered
  from its driver's header), HWTest v26 on the board: per-prism Hall calibration (`cal 7`) and a closed loop that starts at power-up (`auto`).
  Details, decisions and the open test steps: `SESSION-NOTES.md`.

- **Prisms 7 and 8 lost position on 2026-12-05; cause not found; Hall sensors are next
  (Joel's decision that night).** After 15 rounds of the show (about 2 h 10 min) prism 7
  sat one face plus about 20 degrees off. Joel squared it by hand. Then, within 49 turns
  of all twelve turning together at 5 RPM, prism 8 went off. The board's log shows every
  move finished and the show table replays to whole faces for every prism, so the program
  sent the right steps and the motors did not follow. Prisms 7 and 8 are neighbors and so
  are their drivers (channels 8 and 7, step terminals 42 and 41). Not yet checked: whether
  those two drivers run hotter than the rest, the shaft couplings, drag, the 24 V feed to
  that part of the shield. Nothing on the board can see a missed step; the Hall sensors
  (pins 2 to 13, still not wired) are the cure, so each prism can find home every round.
- **Running when the session ended:** `ARDUINO/bench_loop.py` sending `g all` over and
  over through the bench bridge (one face together clockwise at 5 RPM, 1 s rest). To stop
  it after the current turn, create a file named `loop.stop` in the bridge's folder; then
  check it has gone with `pgrep -f bench_loop`. The bridge was started from the
  `confident-bhabha-7fa28c` worktree and its `.bench` folder is there. Stop the loop
  before any upload or any other command. `g all` sends 1067 steps every face, so the row
  drifts off square together by one step every three faces.
- **THE PRISM MAP IS LOCKED (Joel, 2026-12-04: "This may never, ever, ever change by
  accident").** Prisms from the left run on driver channels 1, 2, 3, 4, 6, 5, 8, 7, 9, 10,
  11, 12. The record is `ARDUINO/PRISM_MAP.md`. Never change it, and never write a sketch
  or command that can change it, without Joel's say-so in that conversation. Joel watched
  ten prisms; prisms 5 and 7 are placed by elimination and he has not yet watched them.
  The choreography sketches up to v7.16 still carry straight pin tables: the next fork of
  any of them takes the tables from that file.
- **Speed rule (Joel, 2026-12-04):** there is no standing speed ceiling. Use only an RPM
  Joel has specifically asked for, and keep using it until he names another. He set 5 RPM
  that day. This replaces the 1 RPM ceiling wherever these notes or the arduino-expert
  skill still mention it.
- **Collision (Joel, 2026-12-04):** "neighboring prisms cannot touch, i spaced the prisms
  out so collision is impossible." Treat that as fact: no clearance check is needed before
  a pattern, and the collision cautions elsewhere in these notes are history. The pitch
  figure itself is still not written down.
- **Joel's bench vocabulary (2026-12-04), unless he says otherwise:** "turn" is 120
  degrees, "full turn" is 360, "spin" is an endless clockwise spin (no command for it yet);
  no direction named means clockwise; several prisms named means together; "ripple" or
  "waterfall" starts are 1 second apart (0.25 at first, then 0.5, then 1, all on 2026-12-04).
- **On the board:** `TrivisionHWTest_v23`, uploaded 2026-12-04 on Joel's go-ahead. It adds
  `show`: the total show, the twelve sections of the Blender v20 choreography looping with
  5 s between rounds, no move faster than tick 63 (5.95 RPM, Joel's 6 RPM limit), each move
  eased over a run-up of 1 s at most. Rewind slowed to 26 s, finale to twice Blender time;
  prism 9's big spin runs about 15 s long. About 8.5 minutes a round. Sending anything stops
  it square (moves finish, each prism turns on to its next face); sending again halts at
  once. Table in `show_table.h` from `ARDUINO/show_planner/`; chart in `docs/diagrams/`.
  The show was started on the sculpture 2026-12-04. Waterfall gap set to 1 s that day.
- **Before v23:** `TrivisionHWTest_v22`, uploaded 2026-12-04. v21 added the waterfall
  (`w 12 1 0.25`: prism 12 turns one face clockwise, 11 starts 0.25 s later, down to 1;
  `w-` counterclockwise); v22 reads the delay to a hundredth of a second. One clockwise
  waterfall 12 to 1 at 0.25 s and 5 RPM ran on Joel's order; the board reported it finished.
  Commands are sent from the chat through the bench bridge (below). All twelve together
  (`g all`, `g- all`) also ran that day.
- **v20** was uploaded 2026-12-04: v19 plus `g 1 2`
  (the listed prisms turn one face together, clockwise), `g- 1 2` (counterclockwise) and
  `g all`. It does not check that neighbours start square to each other, and a stopped
  group move is not tracked. Prisms 1 and 2 were sent one face together counterclockwise
  at 5 RPM on Joel's order; the board reported it finished.
- **v19** was uploaded 2026-12-04: v18 with the run-up and
  run-down reshaped as an S-curve in speed against time (Joel asked for "true" easing; the
  old square-law table crawled, then leapt to speed). The ramp is set by duration, 3
  seconds at start (my choice of figure, 422 steps at 5 RPM); `ramp 2` changes it until the
  board restarts. Not yet seen turning by Joel.
- **v18** was uploaded 2026-12-04: v17 with the run-up and
  run-down halved to 100 steps (about 4.6 seconds each end at 5 RPM), asked for by Joel.
  Not yet seen turning by Joel at this ramp.
- **v17** was uploaded 2026-12-04. It is v16 with one cruise
  speed for every move, 5 RPM at start (tick count 75); `rpm 3` changes it until the board
  restarts and is sent only with a figure Joel named. The run-up is still 200 steps, about
  9 seconds each end, so a full turn at 5 RPM takes about 29 seconds. Prism 1 made one
  full clockwise turn at 5 RPM on Joel's order and the board reported it finished.
- **v16** was uploaded 2026-12-04, map read back over serial.
  It is v15 with the map fixed in the program (`LOCKED_MAP`): a prism number only turns
  that prism, `reset` is refused, `tables` prints the pin tables, and the EEPROM copy is
  rewritten from the program at start if it differs. After Joel's v15 session every prism
  was left stopped at an angle; square the row by hand with 24 V off before any move.
- **Commands from the chat (2026-12-04):** `ARDUINO/bench_bridge.py serve <port> .bench`
  runs detached and holds the serial port open, so the board does not restart between
  commands; `bench_bridge.py send .bench <seconds> <command>` sends one line and prints the
  reply. Joel tells Claude what to turn in plain words. The bridge and a serial window
  cannot both hold the port: stop the bridge before an upload and start it again after.
  Joel's go-ahead to upload without asking covered the 2026-12-04 session only.
- **v15** was uploaded 2026-12-04 (banner read back; not
  dry-run, the motors may have been powered). It is v14 with two changes Joel asked for
  that day: the remap turn and the looping sequence `s` cruise at 4 RPM (tick count 94,
  3.99 RPM, about 13 seconds a face), authorised for these one-prism-at-a-time moves only;
  and a stopped prism no longer has to be squared before the next move (the sketch warns
  and forgets that prism's angle; `f` and `b` work until another move starts). Joel was
  told once that a neighbour turning beside an angled prism can touch it at 4.45 or 4.70 in
  pitch. On v14 Joel confirmed prism 1 on driver 1; that is saved in the map.
  v14, the prism remapping tool, was uploaded 2026-12-04
  with 24 V off and dry-run over serial the same day (motors unpowered: remap, save, stop,
  map read back after a restart; then reset to straight). Every number typed is a prism
  number, counted from the left, looked up in a map kept in the Mega's EEPROM (bytes 0 to
  19; it survives power-off and uploads). `1` to `12` turns that prism one face clockwise
  at 2 RPM and asks which prism is turning; the number Joel types corrects the map (the two
  entries swap) and saves it. `7R` marks a prism that turned counterclockwise, `x` skips,
  `p` shows the map, `reset` makes it straight. An answer can be typed mid-turn; Enter on
  its own stops a move. `n`, `a`, `r`, `s`, `t` all go by prism number through the map.
  When all twelve are confirmed it prints the four pin tables for the choreography
  sketches, which do not read the EEPROM map themselves. Joel has not yet run the remap
  on the powered sculpture. v13 (2026-11-29, a number turns one face at 2 RPM) sits
  between v12 and v14. Notes on v12 follow. On top of
  v09 it has `r` (v10: each channel in turn makes one full 360 degree turn at 1.5 RPM)
  and `s` (v11: looping face sequence, one prism after another turns 120 degrees at
  2 RPM, round after round until anything is sent; faces are 1067, 1066, 1067 steps; `s`
  again carries on after a stop). v12 makes `s` turn with the direction wire HIGH (the
  sketch's clockwise) and adds `s-` for the other way. On v11 Joel saw the prisms rock a
  few degrees back and forth; he was not sure he ran the right command, so that sighting is
  unexplained. On v12 Joel confirmed `s` runs clean at 2 RPM: each prism in turn goes 120
  degrees clockwise as he sees it (direction wire HIGH) and lands square. He has not said
  in so many words that channel order equals left-to-right prism order. Joel authorised 1.5 and 2 RPM for these
  one-prism-at-a-time tests only, on 2026-11-29, and 4 RPM for the remap turn and `s` on
  2026-12-04; every other command runs at 0.75 RPM and
  the 1 RPM ceiling stands for every other sketch. Opening the serial port resets the
  Mega: with a move under way that is a hard stop with the position forgotten, so never
  open the port or upload while a prism is turning.
- **Ready, compiled, not uploaded:** show pattern v7.15 and `CCW-1rpm-test_v7_16`: all twelve together, one full turn at 1 RPM CCW on the
  command `g`, eased over 45 degrees each end; anything typed stops it gently.
- **Next, at the bench (Joel present, each upload approved; sequence approved by Joel
  2026-11-29):** (1) 24 V off, square every prism by hand: the drivers hold the motors
  whenever 24 V is on, so a prism cannot be turned by hand under power. (2) Upload HWTest
  v09, confirm the banner. (3) 24 V on, check the row is still square, set every dial to
  1.00 V. (4) `n` nudges each prism in turn; record direction and position. (5) `t1`
  turns one prism a full face, the first look at a motor at cruise since the rewiring.
  (6) Copy the printed tables before closing the serial window. (7) A reversed prism
  means a fork of the sync test (v7.17) with the four tables pasted in; order alone needs
  no change for a unison test. (8) 24 V off, upload the sync test, 24 V on, check the row,
  type `g`. After a stall in the sync test, do not use `f` or `b` (they move all twelve
  and keep the mismatch): 24 V off and square by hand.
- **Bench cautions (2026-11-29):** touch motor wires only with 24 V off (unplugging a
  motor from a powered driver can destroy it). At power-on each motor settles on the
  nearest of its rest points. The motors are 0.9 degree (17HM19-2004S, 400 full steps),
  so rest points are 3.6 degrees apart: a prism can land up to 1.8 degrees from where it
  was set, neighbours up to 3.6 apart (expected from the driver's start-up, not yet
  observed here; an earlier note said 7.2 and 3.6, assuming 1.8 degree motors). At 4.45 in
  pitch, neighbours 3.6 degrees apart in unison clear by 0.121 in and touch at 10
  degrees; at 4.70 in the gap is 0.371 in; at 5.12 in they never touch. Measure the
  shaft pitch at the bench.
- **Bench session 2026-11-29:** steps 1 to 3 done. The 0.717 and 0.737 V dial readings
  were taken with the power supply unplugged and mean nothing. With 24 V on, one dial
  fully clockwise read 1.293 V (the schematic's 1.163 V is nominal; the trimmer's
  tolerance moves it), and Joel set all twelve to about 1.000 V with the motors connected.
  The nudge row (`n` on v09) ran on all twelve channels; order and direction were not
  recorded, because Joel asked for full turns instead (v10, command `r`). Joel's meter
  (Klein MM325): the 1 V reading uses the dial position marked `2` and shows 1.000. The
  serial window is `arduino-cli monitor -p <port> -c baudrate=115200` in the app's
  Terminal panel; the upload needs it closed with Control-C first, and only Joel can
  close a window he has typed in. The full-turn row (`r` on v10) ran through at least
  five prisms before Joel stopped it to move to v11. Joel has not yet said whether the
  channels run in left-to-right order or whether any prism turns the other way, and the
  shaft pitch is still unmeasured: ask before the sync test. Then the extended test: `s`
  on v12, with the Mac kept awake by `caffeinate` in a Terminal tab. Still to do: copy
  the tables if any channel is out of order or reversed (fork the sync test to v7.17),
  then upload the sync test with 24 V off and type `g`.
- **Toolchain (2026-10-17):** AVR board package 1.8.8 (newest); arduino-cli 1.5.1 (newest,
  updated 2026-10-17; the three new sketches rebuild to identical sizes); Arduino IDE 2.3.10 (newest, unused: the MCP builds).
- **Audits:** September review (one item open, TRI-12) and the October Opus 5.5 audit
  (all five fixed) are in `~/.claude/overseer/reviews/`.
- **Motor engine audit (2026-10-17):** no defects in CCW-1rpm-test v7.16 or HWTest v09.
  With all twelve stepping, the interrupt runs about 3,200 cycles (200 µs, four ticks),
  so cruise is about 0.99 RPM, the same for every prism. Step pulse 2.3–4.5 µs against
  the driver's 100 ns minimum; DIR set 5 µs ahead against 20 ns. Opening the Serial
  Monitor resets the board: mid-move that is a hard stop and the position is forgotten.

## What this is

Twelve triangular prisms in a row inside a CNC-fabricated wooden frame. Each prism
is driven by an independent NEMA 17 stepper via a TMC2209 driver, all run by one
Arduino Mega 2560. Rotating the prisms swaps between three photographic images;
when all 12 show the same face, a single panorama spans the sculpture. Choreography
is authored in **Blender**; converting it to stepper step/timing tables is planned,
and the v7 patterns are written by hand. There are two billboards in the current
Blender scene: **NORTH** and **NORTHWEST**, with image sets **Blind Willie McTell**,
**Barnard Gulch**, and **Oakland Magnolia**.

## Authoritative sources — read before acting

- **`ARDUINO/TrivisionHandoff.md`** is the February 2026 spec: BOM, pin map,
  conversion math and the homing design. Its status sections are history; for
  current state read `git log`, the TMC2209 reference page and the arduino-expert
  skill, and read the serial banner for what is on the board.
- **The highest-version `.blend` in `Blender Files/`** is the sole authority on
  animation/rotation data. Always confirm the exact filename with Joel before
  extracting keyframes. Current latest: `TRIVISION new spacing MCTELL GULCH MAGNOLIA
  Blender v20.blend`. Use the Blender 5.0+ layered action API
  (`action.layers → strips → channelbags → fcurves`), not legacy `fcurves`.
- **Google Drive hardware manual** (electronics/BOM/fabrication authority):
  https://docs.google.com/document/d/13_A63P2TwJsc9UtIJb35i7quOOlHrLHadYizh7lsTQA/edit
- `Trivision Kinetic Sculpture Manual-2.pdf` (in project root) is the printed manual.

## Safety invariants (a violation can damage hardware or wreck weeks of work)

- **Speed is mission-critical.** Use only an RPM Joel has specifically asked for;
  there is no other ceiling (Joel, 2026-12-04). The current figure is in Current state. No
  lurching, no racing, no sudden direction change without first decelerating to zero.
- **Adjacent prisms: superseded 2026-12-04.** Joel has spaced the prisms so they cannot
  touch (see Current state). The older text follows for the record. Adjacent prisms may collide. In the simulators' geometry (face 4.2536 in, shafts
  4.45 in apart) a prism's corners sweep a 4.91 in circle, so neighbours at different
  angles can touch. The as-built pitch has not been measured (the frame drawings give
  4.45, 4.70 and 5.12 in), so treat contact as possible until it is. Two motion
  patterns are safe at every candidate pitch: all prisms turning in exact unison from
  square, or one prism at a time while every neighbour sits square on a face (a prism
  left partway by a stop or a power cut is squared before its neighbour turns). Check
  any other pattern with `ARDUINO/prism_clearance.py` before upload. After any
  rewiring, confirm every motor turns the same way with single nudges before running a
  sketch that moves more than one prism.
- **Never overwrite an Arduino sketch.** Fork to a new version every time, and
  confirm the version number with Joel before writing. Save sketches to BOTH the
  project archive (`ARDUINO/`) and the Arduino MCP dir (`~/Documents/Arduino_MCP_Sketches/`).
- **Confirm before any write to hardware** — microstepping mode, pin assignments,
  upload. When in doubt about a hardware action, ask rather than guess. Before any
  upload, re-uploads of old sketches included, work out the sketch's RPM from its
  own constants: for the Timer1 sketches, 375 ÷ the evaluated `CRUISE_TK` at today's
  1/8 jumpers, whatever `MICRO_MULT` says. Archived sketches run up to 17 RPM.
- **Hall sensor pins (2–13) are reserved but NOT wired** — do not touch them in code
  until Joel says the sensors are installed.
- **Power-on order:** upload over USB with 24 V off, confirm the serial banner at
  115200 baud, apply 24 V, then press the Mega's reset button so motion starts with
  the drivers powered. Test sketches that wait for a command need no reset. Check the
  board port with `list_boards` before every upload (it flips between `usbmodem2101`
  and `usbmodem1101`).

## Conventions

- **Sketch versioning:** fork-only, never overwrite. Three families live in
  `ARDUINO/`: `TrivisionChoreo_v7_N` (live choreography, dot form `v7.N` in
  comments), `TrivisionHWTest_vNN` (hardware tests), and the retired 4-motor
  prototype `TrivisionCascade_vNN`. **List the directory to find the current
  latest** — a version number written down here goes stale. The `arduino-expert`
  skill's fork script finds the newest and forks it without overwriting.
- **Blender versioning:** `… v20.blend`, incrementing. Joel saves a new `_vN` before
  substantive changes — this is the per-file safety net for the (un-versioned-in-git)
  Blender work.
- **Conversion math:** `steps = (degrees/360) × 3200`; `seconds = frames/24` (scene
  is 24 fps). 120° = 1067 steps at the current 1/8 microstepping. A sketch that keeps
  turning the same way cycles 1067, 1066, 1067 so three faces total exactly 3200 (as
  v7.13 does); 1067 every time creeps about 3.6° an hour.

## Sketch work and tools

- For any sketch work, load the arduino-expert skill (fork script, speed check,
  compile and upload gates). Microstepping has varied across the v7 series: read
  MICRO_MULT and the tick counts from the specific sketch before changing timing,
  and keep MICRO_MULT at 1 while the MS1/MS2 jumpers float (1/8). The step path
  stays integer-only with direct port writes: no `digitalWrite` and no float in the
  interrupt or the step timing.
- **Arduino MCP** for sketch create/verify/upload and board discovery; the board is
  `arduino:avr:mega`. The Blender and Fusion 360 MCP setup is in the `trivision-cad`
  skill.

## Fusion and Blender work

Fusion 360 holds the canonical geometry; Blender is for visualization only. The
hard-won CAD gotchas, the Fusion-to-Blender import workflow, and the frame
materials live in the **`trivision-cad`** skill (`.claude/skills/trivision-cad/`) —
read it before any Fusion or CAD/visualization work. It covers the traps that cost
hours: Fusion script output is not trustworthy, imported meshes keep millimetre
coordinates, collections do not move as a group, and rebuilding a shared material
inside a loop blanks the objects already processed.

## Git and GitHub sync

This repo is synced to a PUBLIC GitHub repository (made public 2026-07-12):
https://github.com/silvermanphoto/jls-trivision-kinetic-sculpture

This repo tracks **code, fabrication plans, and docs only** (~24 MB). The project
folder also holds ~108 GB of binary media (Blender scenes, scans, renders, video)
that is gitignored — it does not belong in git and must be backed up separately
(external drive / cloud). Blender work is version-saved locally as `… vN.blend`.

Rules:
1. Never force-push (`--force`) without Joel's explicit approval.
2. The repo is PUBLIC — anyone on the internet can read every file and all history.
   Never commit anything sensitive or personal. Only Joel changes visibility.
3. Never commit build artifacts, secrets, or logs, and never commit the heavy media
   types (`.blend`, `.mov`, `.tif`, `.psd`, `.skp`, `.glb`, …) — `.gitignore` covers
   them. If you add a new generated/sensitive/large file category, extend
   `.gitignore` before committing.
4. Check file sizes before committing anything new — GitHub hard-blocks files over
   100 MB. If a genuinely needed source file is that large, raise Git LFS with Joel
   before pushing.

> Open findings from the 2026-12 code review: ~/.claude/overseer/reviews/2026-12/jls-trivision-kinetic-sculpture.md. Mention them to Joel at the start of each session; delete this line once none are open.
