# Trivision Kinetic Sculpture

![The sculpture mid-rotation: twelve prisms showing the map, the 2025 photograph, and the 1895 view at once](images/trivision-mid-rotation.jpg)

I found an 1895 carte-de-visite made about 800 feet away from Atlanta's "zero
mile post" which marked the founding spot of the city in 1837, and directly over
the site of Jacobs' Pharmacy where Coca-Cola was first served in 1886. A now
unknown photographer made the view from the rooftop of the now-demolished
original Equitable Building in Atlanta's Five Points. To capture the same
viewpoint, I had to figure out the rooftop height of that long-gone building,
and fly a drone camera to that elevation. The alignment of my 2025 photograph
with the 1895 postcard is almost perfect, yet there is almost no architectural
legacy left from the original scene, so I have paired the two photographs with
a map so the viewer can orient themselves.

Making the images rotate in the style of a 1950s trivision billboard came to me
when I was commissioned to create a 40 foot long immersive hallway for Hambidge
Hive in 2025. I created a zigzag in the style of a tabula scalata, an illusion
dating from the 16th century in which an image is painted on two faces of a
zigzag frame so that the picture seems to change from one image to another
while walking past it. I was happy/not happy with the result. I liked the idea
of activating an installation with the viewer's own participation. But I
wondered if a tabula scalata could reveal itself, and remembered vaguely that
in the 1950s there were "trivision" billboards on the highways that rotated ads
on prisms, the first "digital display" in history.

It took me six months of feverish work to figure out how to make the 12 motors
work in sync, and designing and fabricating the massive intricate plywood
cabinet it is housed in turned out to be one of the most fiendishly difficult
technical challenges of my studio career.

— Joel Silverman

## The sculpture

Twelve triangular prisms stand in a row inside a CNC-cut plywood cabinet. Each
prism carries vertical strips of three photographs, one per face, and each has
its own stepper motor. When all twelve show the same face, one panorama runs
the width of the piece. In between, the prisms turn in patterns choreographed
in Blender, and the picture breaks up and re-forms.

The current image sets are *Blind Willie McTell*, *Barnard Gulch* and
*Oakland Magnolia*. More of my work is at [joelsilverman.com](https://joelsilverman.com).

## How it works

![How motion gets from the Blender scene and the Mac to the twelve prisms; the dashed box is planned](docs/diagrams/rendered/mermaid/architecture.png)

([diagram source](docs/diagrams/architecture.mmd))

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

## What's in this repository

```
ARDUINO/                     firmware and tools
  TrivisionHWTest_v01-v28      the bench firmware now running the sculpture
  TrivisionChoreo_v7_*         earlier hand-written show patterns
  TrivisionCascade_*           the four-motor prototype
  show_planner/                Blender keyframes to firmware show table
  bench_bridge.py              send commands to the board from the Mac
  PRISM_MAP.md                 which driver turns which prism
  TrivisionHandoff.md          original spec: parts list, pin map, math
CNC Fabrication Plans/       cut files for the cabinet
ILLUSTRATOR FILES FOR CNC/   vector sources for the cut files
Woodworking Frame Plans/     joinery drawings
3D Printing Files/           printed brackets and fittings
Stepper Motor 17HM19-2004S/  motor data sheet and CAD
docs/diagrams/               system map, driver wiring, choreography chart
Trivision Kinetic Sculpture Manual-2.pdf   printed manual
```

Every firmware version is kept in its own folder; none is ever overwritten.
The Blender scenes, scans, renders and video are too large for git and are
stored separately.

The cabinet boxes were laid out with
[CNC-boxcreator](https://github.com/silvermanphoto/CNC-boxcreator), a
companion tool that generates their CNC toolpath SVGs.

## License

MIT, see [LICENSE](LICENSE).
