# How it works

![How motion gets from the Blender scene and the Mac to the twelve prisms; the dashed box is planned](diagrams/rendered/mermaid/architecture.png)

([diagram source](diagrams/architecture.mmd))

One Arduino Mega 2560 runs all twelve motors. Each motor is a NEMA 17
(17HM19-2004S, 0.9 degree steps) on a TMC2209 driver set to 1/8 microstepping,
so a full turn is 3,200 steps and one face is 1,067. A timer interrupt fires
every 50 microseconds and decides which motors step. Every move eases in and
out over about 3 seconds, and the prisms cruise at 5 RPM.

The choreography comes from a Blender scene where each prism is keyframed. A
small Python planner in `ARDUINO/show_planner/` reads the keyframes, fits
each section under 6 RPM, and writes a table that is compiled into the
firmware. That table is the `show` command: twelve sections in a loop, about
8.5 minutes a round.

The Mac talks to the board over USB through `ARDUINO/bench_bridge.py`, which
keeps the serial port open so commands can be sent without resetting the
Mega. The firmware understands a handful of commands: turn one prism, turn a
group together, run a waterfall from one end to the other, play the show,
and set the speed.

Which driver turns which prism is fixed in the firmware and recorded in
`ARDUINO/PRISM_MAP.md`. Two pairs were wired crossed, so from the left the
prisms run on drivers 1, 2, 3, 4, 6, 5, 8, 7, 9, 10, 11, 12.

Power comes from a Mean Well LRS-150-24 (24 V) for the drivers, with a buck
converter feeding the Mega.

## Where it stands (December 2026)

The full show has run on the sculpture. On December 5, after 15 rounds (about
2 hours 10 minutes), prism 7 had slipped one face plus about 20 degrees. Later
that night prism 8 slipped too. The board's log showed every move completing,
so the motors missed steps that the program had no way to see.

The fix is a Hall sensor on each prism: a magnet on the prism passes the sensor
once a turn, and the firmware uses that moment to correct where the turn ends.
The first sensor is on prism 7. After a one-time calibration it ran a closed
loop (a full turn, a 2 second rest, repeat), landing within one step of
home on 32 of its first 35 turns. The other three were off by 2 to 12 steps
(12 steps is 1.35 degrees). The other eleven sensors are next, followed by homing for
the whole show.

Hardware test firmware v27 is on the board. v28, with fixes from a code review,
is written and compiled but not yet uploaded.

