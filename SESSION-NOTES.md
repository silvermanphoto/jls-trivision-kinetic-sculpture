# Session notes (newest first)

## 2026-12-17 — Driver wiring drawing and first Hall sensor (prism 7)

- **Sensor part:** Twidec NJK-5002C, 10 mm barrel, NPN normally open, magnet supplied.
  Brown +, blue −, black signal. Listing says 5–30 V; one datasheet copy says 6–36 V,
  so 5 V operation is unconfirmed until the first test. Pole sensitivity unknown: try
  both magnet faces. Never power it from 24 V without measuring the black wire first
  (an internal pull-up would put 24 V on an Arduino pin).
- **Joel's decision, wiring:** each sensor takes power at its own driver: brown spliced
  to the red 5 V wire at driver header pin 1, blue to the yellow ground wire at pin 2.
  Only black runs to the screw shield. Reason: the buses are up to 4 ft away; this
  saves 24 long runs. No 10 kΩ resistors for now: the Mega's built-in pull-up
  (INPUT_PULLUP) is used; add 10 kΩ only if readings false-trigger with motors running.
- **Joel's correction:** my first drawing was hard to read; ChatGPT Astra's drawing
  replaced it in `docs/diagrams/driver-wiring.png`. Lessons are in the global
  wiring-diagram skill. New global rule: challenge a plan for a cheaper build
  before handing it over.
- **First sensor:** on prism 7 (7th from the left seen from the FRONT; Joel works from
  the back, where it is 6th from the left), driver channel 8. Black wire on screw
  shield terminal 8 (column 2, row 6). The wiring plan gives prism 7 terminal 9; for
  the full set, either rewire or map in software.
- **HWTest v25** uploaded 2026-12-17 (banner read back, 5.00 RPM, tick 75). Adds
  `h` (live sensor readout, nothing moves) and `h 7 3` (prism 7 turns 1–5 full turns
  clockwise, printing the angle where the magnet arrives and leaves). Pin 8 only;
  pins 2–7 and 9–13 untouched. First upload attempts failed (board silent, avrdude
  getsync timeout); unplugging and replugging the USB cable fixed it.
- **Sensor reading at upload:** clear (no magnet), 24 V off.
- **Later the same day — HWTest v26 uploaded (banner read back), 24 V off.** Joel
  confirmed the sensor works on 5 V (its light came on; 8 arrivals logged on one hand
  turn because he rocked the prism back and forth). His request: prism 7's present
  position is HOME; at 24 V on, only prism 7 moves: full clockwise turn, 1 s rest,
  forever, closed loop on the sensor. The dead band is wide, so trigger on ONE edge
  (entering or leaving). Each prism's magnet sits arbitrarily, so each needs its own
  permanent calibration.
- **v26 design:** `cal 7` saves present position as home, turns once, records both
  edges, keeps the one with most margin from the turn's ends, stores it in EEPROM
  bytes 32-79 (4 per prism), then starts the loop. `auto` loop: each turn the edge
  sets where the turn ends (only before the run-down begins), reporting the
  correction. At power-up the loop starts by itself for calibrated prisms; first turn
  searches up to 1.25 turns, and with 24 V off it retries every 3 s. `uncal 7` erases.
  Hall pins table in code: prism 7 = pin 8 only.
- **Calibrated 2026-12-17, 24 V on:** prism 7's magnet zone runs from 355.5 deg to
  2.7 deg clockwise of home (zone about 7.2 deg wide; home sits just inside it). Saved
  edge: where the magnet LEAVES, 2.7 deg (24 steps). Small margin, but lost steps leave
  a prism behind, which this edge tolerates. First 8 closed-loop turns: found home,
  then corrections of 1 step behind, 1 step ahead, then 5 turns exactly on home.
- **Joel's correction:** the 1 s rest did not read as a full stop (3 s easing creeps
  at both ends). His choice: keep the 3 s easing, rest 2 s. HWTest v27 does that and
  fixes a display bug (v25/v26 printed degrees 10 times too large). v27 uploaded;
  the loop restarted by itself after the upload.

- **Fable 5.2 review of v27 (high effort), 2026-12-17:** 13 findings. Serious: commands
  matched on first letter ("stop" started the all-prism sequence); `f` after a stopped
  loop turn went to the wrong place. Important: autostart stepped a motor with 24 V off,
  so 24 V arriving mid-search started at full speed; `rpm` accepted any figure.
  Joel's choices: a faster `rpm` needs `yes`; r, t, a default to clockwise.
- **HWTest v28 written and compiled, NOT uploaded:** whole-word commands (any case),
  loop stop says "type auto" (no f/b), 5 s cancelable countdown at power-up then one
  search (no magnet = loop stops), rpm-increase confirmation, clockwise defaults.
  Left open (minor): calibration write order/check byte, expected-edge wrap, dead remap
  code, 47-character line cut, bridge does not survive a USB drop or a second copy.
- **USB dropped at 21:22:** the board vanished from the Mac (bridge died, "Device not
  configured"); the upload could not run. Last loop turns before it: 33 = 12 steps
  behind, 34 = 9 ahead, 35 = 2 ahead (earlier turns 0-1 step).

- **Done:** Joel turns on 24 V; send `cal 7` over the bench bridge (running from the
  confident-bhabha worktree, log in `.bench/serial.log`); watch the per-turn
  corrections.

- **Earlier open list (now done):** hand-turn test with 24 V off (watch the sensor light and the readout);
  then 24 V on and `h 7 3` to check the magnet lands at the same angle each turn;
  then homing code; prisms 7 and 8 losing position (2026-12-05) still unexplained.
