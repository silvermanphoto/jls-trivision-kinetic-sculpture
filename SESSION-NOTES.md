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
- **Open:** hand-turn test with 24 V off (watch the sensor light and the readout);
  then 24 V on and `h 7 3` to check the magnet lands at the same angle each turn;
  then homing code; prisms 7 and 8 losing position (2026-12-05) still unexplained.
