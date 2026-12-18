/*
 * TrivisionHWTest v28 — PRISM REMAPPING, SMOKE TEST AND MOTOR IDENTIFICATION
 * ============================================================
 * Date: 2026-12-04 (forked from v22, the same day)
 *
 * WHAT CHANGED FROM v27 (in v28, 2026-12-17) — FIXES FROM THE FABLE REVIEW
 *   - Commands run only when typed in full. v27 read the first letter, so
 *     "stop" or "status" started the face sequence on all twelve prisms,
 *     "abort" or "Auto" turned every prism, "next" nudged all twelve.
 *     Command words are read without regard to capitals.
 *   - A closed-loop turn that is stopped part-way no longer offers f or b
 *     (f went to the uncorrected end, up to 90 degrees off a face). It says
 *     to type auto, which finds home again.
 *   - At power-up the closed loop waits 5 seconds (send anything to cancel),
 *     then searches ONCE. No magnet in that search (24 V off) stops the loop:
 *     turn on 24 V, then type auto or press the reset button. v27 searched
 *     forever, stepping a motor without power, so 24 V arriving mid-search
 *     started the prism at full speed with no ease-in.
 *   - rpm: a speed faster than the present one needs  yes  on the next line
 *     (Joel's choice). Anything else cancels it. Slower speeds apply at once.
 *   - r, t, a and r1..r12 now turn clockwise when no direction is given
 *     (Joel's rule); r-7 and t-7 turn counterclockwise.
 *
 * WHAT CHANGED FROM v26 (in v27, 2026-12-17)
 *   - The closed loop rests 2 seconds between turns (was 1). Joel's choice:
 *     keep the 3 second eased run-down and run-up, and double the still time
 *     so the stop reads clearly.
 *   - Angles now print correctly. v25 and v26 printed degrees ten times too
 *     large (27.0 for 2.7); the saved calibration, in steps, was right.
 *
 * WHAT CHANGED FROM v25 (in v26, 2026-12-17) — CLOSED LOOP ON THE HALL SENSOR
 *   - Each prism with a Hall sensor gets its own permanent calibration, kept
 *     in the board's EEPROM (bytes 32 to 79, four per prism) so it survives
 *     power-off and uploads. Only prism 7 has a sensor so far (pin 8).
 *   - cal 7    the prism's present position becomes HOME. It makes one full
 *              clockwise turn, records where the magnet zone starts and ends,
 *              keeps whichever edge sits furthest from the turn's ends (the
 *              sensor's dead band is wide, so one edge is used, always met
 *              turning clockwise), saves it, then starts the closed loop.
 *   - auto     closed loop: every calibrated prism makes one full clockwise
 *              turn, rests 1 second, and repeats until anything is sent.
 *              Each turn the edge is found and the turn's end is moved so the
 *              prism lands on HOME; the serial line reports the correction.
 *              The first turn after power-up searches (up to 1.25 turns).
 *              No magnet in the search (24 V off) = wait 3 s and search again.
 *   - At power-up the closed loop STARTS BY ITSELF if any prism is
 *     calibrated. Prisms without a calibration never move on their own.
 *   - uncal 7  erases that prism's calibration.
 *   - No speed, ramp or step change. Cruise stays 5 RPM (tick count 75).
 *
 * WHAT CHANGED FROM v24 (in v25, 2026-12-17) — THE FIRST HALL SENSOR
 *   - Joel installed one Twidec NJK-5002C Hall sensor (NPN, normally open)
 *     on prism 7 (driver channel 8). Its black signal wire is on Arduino
 *     pin 8, read with the Mega's built-in pull-up: LOW = magnet in front.
 *     Pin 8 is the only Hall pin this sketch touches; 2-7 and 9-13 stay
 *     untouched until more sensors are fitted.
 *   - h        watch the sensor with nothing moving; Enter stops watching.
 *   - h 7      prism 7 makes one full clockwise turn at the cruise speed and
 *              prints the angle where the magnet arrives and leaves.
 *     h 7 3    the same for 3 turns in a row (1 to 5), so the angles can be
 *              compared turn to turn. Any prism number works; only the one
 *              carrying the sensor will report a magnet.
 *   - No speed, ramp or step change. Cruise stays 5 RPM (tick count 75).
 *
 * WHAT CHANGED FROM v23 (in v24, 2026-12-15) — A STOP USES UP ITS WHOLE LINE
 *   - Every stop used to throw away only the characters already received, so
 *     the rest of the line arrived afterward and was read as a second stop
 *     (the show halted at angles) or run as a new command once the prisms
 *     had eased down ("g 3 4" during a move turned prism 3). Each stop now
 *     reads and discards the whole line, ending at 30 ms of silence, and
 *     says so when the line held text: "(that line was used as the stop and
 *     was not run)". The motors keep stepping during those 30 ms. No speed,
 *     ramp or step count changed.
 *
 * WHAT CHANGED FROM v22 (in v23) — THE TOTAL SHOW
 *   - New command "show": the twelve sections of the Blender v20
 *     choreography (waterfalls, the rewind, all at once, center out, edges
 *     in, uneven waterfalls, scatter, the finale), played as one show that
 *     loops until stopped, with 5 seconds between rounds. Asked for by Joel
 *     on 2026-12-04: "a total show running all 12 of those sequences at
 *     6 RPM speed limit with Ease Out as needed. The show should be a loop."
 *   - No move is faster than tick count 63, 5.95 RPM (62 would be 6.05).
 *     Each move keeps its Blender timing where that fits under the limit,
 *     with its own slower cruise speed; every move eases in and out over a
 *     run-up of 1 second at most. Where Blender is faster than the limit
 *     the section is slowed evenly: the rewind takes 26 s (Blender 16.7 s,
 *     the prisms still land together) and the finale twice its Blender
 *     time; prism 9's big spin still runs about 15 s long, so its last
 *     three twitches come after the others settle. Show length about 8.5
 *     minutes. Blender's positive rotation is sent as clockwise.
 *   - The move table is show_table.h, made from the Blender keyframes by
 *     the show planner; do not edit it by hand.
 *   - Positions are tracked in whole microsteps from the start of the show,
 *     so rounds never creep. To stop: send anything. Moves under way finish,
 *     then every prism turns on clockwise to its next face, so the row ends
 *     square. Send anything again during that to ease everything to a halt
 *     at once (prisms then sit at angles).
 *   - The engine now lets each prism cruise at its own speed during the
 *     show; every other command still uses the one cruise speed.
 *
 * WHAT CHANGED FROM v21 (in v22)
 *   - The waterfall delay is read to a hundredth of a second, so
 *     "w 12 1 0.25" is 0.25 seconds; v21 read only tenths. Joel asked for
 *     a 0.25 second ripple on 2026-12-04.
 *   - Joel, 2026-12-04: he spaced the prisms so that neighbours cannot
 *     touch at any angle. The collision cautions below are history.
 *
 * WHAT CHANGED FROM v20 (in v21) — WATERFALL
 *   - New command "w": a waterfall. "w 12 1 0.2" turns prism 12 one face
 *     clockwise, then 11 starts 0.2 seconds later, and so on down to 1,
 *     the turns overlapping. "w-" is counterclockwise. Asked for by Joel
 *     on 2026-12-04.
 *   - NEIGHBOURS IN A WATERFALL ARE AT DIFFERENT ANGLES AND CAN TOUCH.
 *     Check the delay with prism_clearance.py first. At 5 RPM with the 3
 *     second ramp, 0.2 s and 4.8 s or longer are touch-free at 4.45 in
 *     shaft spacing; 0.2 to 0.8 s and 3.6 s or longer at 4.70 in.
 *   - A stopped waterfall eases every moving prism down; prisms not yet
 *     started stay put. Angles are not tracked.
 *
 * WHAT CHANGED FROM v19 (in v20) — SEVERAL PRISMS TOGETHER
 *   - New command "g": the prisms listed turn one face (120 degrees) at
 *     the same moment, in step with each other. "g 1 2" is clockwise
 *     (direction wire HIGH), "g- 1 2" counterclockwise (LOW), "g all" the
 *     whole row. Asked for by Joel on 2026-12-04. Every other command
 *     still moves one prism at a time.
 *   - A group move that is stopped eases every prism down together. Their
 *     angle is reported once and not tracked: f and b do not apply.
 *   - Neighbours turning together must start square to each other; this
 *     sketch does not check that.
 *
 * WHAT CHANGED FROM v18 (in v19) — A TRUE EASE
 *   - The run-up and run-down are an S-curve in SPEED against TIME: the
 *     prism starts gently, gathers speed steadily, and settles into cruise
 *     with no jump (speed follows 3u^2 - 2u^3 over the ramp). Up to v18 the
 *     gap between steps shrank by a square law, which crawled for most of
 *     the ramp and then leapt to speed at the end. Joel asked for true
 *     easing on 2026-12-04.
 *   - The ramp is now set by its duration: 3 seconds at start (421 steps,
 *     about 47 degrees, at 5 RPM). "ramp 2" or "ramp 1.5" changes it until
 *     the board restarts; "ramp" alone shows it. The table holds at most
 *     800 steps, so a long ramp at a high speed is shortened and says so.
 *   - The table is worked out with floating point when the board starts or
 *     the speed or ramp changes, never while a motor moves. The interrupt
 *     is unchanged and integer-only.
 *
 * WHAT CHANGED FROM v17 (in v18)
 *   - The run-up and run-down are half as long: 100 steps (11.25 degrees)
 *     instead of 200, about 4.6 seconds each end at 5 RPM instead of 9.
 *     Joel asked for the ramp to be dialled back 50% on 2026-12-04. The
 *     starting crawl is unchanged. The nudge keeps its own 25-step ramp.
 *
 * WHAT CHANGED FROM v16 (in v17) — ONE SPEED, SET BY JOEL
 *   - Every move runs at one cruise speed, 5 RPM at start (tick count 75,
 *     exactly 5.00 RPM). "rpm 3" or "rpm 2.5" changes it until the board
 *     restarts; "rpm" alone shows it. The per-command speeds of v10 to v16
 *     (0.75, 1.5 and 4 RPM) are gone.
 *   - Joel, 2026-12-04: there is no speed ceiling beyond what he specifies,
 *     and no RPM is ever used that he did not specifically ask for. The
 *     compile-time speed guards are removed. Only send "rpm" with a figure
 *     Joel has named.
 *   - The run-up and run-down are still 200 steps (22.5 degrees) from the
 *     same starting crawl, so a faster speed means a harder push.
 *
 * WHAT CHANGED FROM v15 (in v16)
 *   THE PRISM MAP IS LOCKED
 *   - The map Joel recorded on v15 on 2026-12-04 is now written into this
 *     program (LOCKED_MAP below): straight, except prism 5 is on driver
 *     channel 6, prism 6 on channel 5, prism 7 on channel 8 and prism 8 on
 *     channel 7. Joel watched ten prisms turn and typed their numbers.
 *     Prisms 5 and 7 are placed by elimination and were not watched.
 *   - No typed command can change the map. A prism number only turns that
 *     prism; it no longer asks which one turned. "reset" is refused.
 *     Changing the map takes a new version of this sketch, with Joel's
 *     say-so.
 *   - At every start the sketch checks the copy in the board's permanent
 *     memory (EEPROM bytes 0 to 19) against LOCKED_MAP and rewrites it if
 *     it differs.
 *
 * WHAT CHANGED FROM v14 (in v15)
 *   - The remap turn (a typed prism number) and the looping face sequence
 *     "s" cruise at 4 RPM instead of 2 (SEQ_CRUISE_TK 94, which is 3.99
 *     RPM), about 13 seconds a face. Joel asked for double speed on
 *     2026-12-04 for these one-prism-at-a-time moves. Every other move
 *     keeps its speed and the 1 RPM ceiling stands for every other sketch.
 *   - A stopped prism no longer has to be squared before the next move,
 *     at Joel's instruction (2026-12-04). f and b still work until another
 *     move starts; after that the stopped prism's angle is forgotten.
 *     A NEIGHBOUR TURNING BESIDE A PRISM LEFT AT AN ANGLE CAN TOUCH IT at
 *     4.45 or 4.70 inch shaft spacing.
 *
 * WHAT CHANGED FROM v13 (in v14)
 *   PRISM REMAPPING, KEPT ON THE BOARD
 *   - Every number typed is now a PRISM number, counted from the left,
 *     looked up in a map of which driver channel turns which prism. The
 *     map starts out straight (prism 1 on channel 1, and so on).
 *   - Type 1 to 12 and that prism turns one face, 120 degrees clockwise
 *     (2 RPM in v14). The sketch asks at once which prism
 *     is turning. Type that prism's number: the map is corrected and
 *     written to the board's permanent memory (EEPROM), so it survives
 *     power-off and later uploads. The answer can be typed while the
 *     prism is still turning; the turn carries on. Enter on its own
 *     stops it.
 *   - A correction swaps two entries: the driver that just turned takes
 *     the number typed, and the number first asked for takes the driver
 *     that number used to have, unchecked until it is tried.
 *   - n, a, r, s, t and the stop messages all go by prism number through
 *     the same map, so "s" runs left to right once the map is right.
 *   - "p" shows the map, "reset" puts it back to straight 1 to 12. The
 *     old "3=7" recording and "c" are gone.
 *   - This is the first sketch in the family that writes to EEPROM
 *     (bytes 0 to 19).
 *
 * WHAT CHANGED FROM v12 (in v13)
 *   - A plain channel number (1 to 12) now turns that channel one face,
 *     120 degrees clockwise (direction wire HIGH) at 2 RPM, instead of
 *     the ten degree nudge, so Joel can see which prism each channel
 *     drives. A negative number turns it the other way. "n" still
 *     nudges the whole row.
 *
 * WHAT CHANGED FROM v11 (in v12)
 *   - The looping face sequence "s" now turns the way this sketch calls
 *     clockwise (direction wire HIGH); v11 turned the other way. "s-"
 *     runs the same sequence the other way, for a row whose wiring makes
 *     HIGH counterclockwise. Changing direction starts a fresh round at
 *     channel 1. Speed (2 RPM) and step counts are unchanged.
 *
 * WHAT CHANGED FROM v10 (in v11)
 *   - New command "s", a looping face sequence for an extended test:
 *     channel 1 turns one face (120 degrees) to reveal its next panel,
 *     then channel 2, and so on down the row; after channel 12 it goes
 *     round again onto the next face, until anything is sent. A stopped
 *     sequence carries on from where it stopped when "s" is typed again.
 *     This move alone cruises at 2 RPM (SEQ_CRUISE_TK 188, which is
 *     1.99 RPM), the speed Joel asked for on 2026-11-29 for this
 *     one-prism-at-a-time test. The 1 RPM ceiling stands for every
 *     other sketch.
 *   - Each prism's faces in the sequence are 1067, 1066 and 1067 steps,
 *     so three faces are exactly one turn and a long run does not creep.
 *
 * WHAT CHANGED FROM v09 (in v10)
 *   - New command "r": every channel in turn makes one full 360 degree
 *     turn and ends on the face it started on. "r3" or "r-3" does one
 *     channel. This move alone cruises at 1.5 RPM (FULL_CRUISE_TK 250),
 *     which Joel authorised for this one-prism-at-a-time test on
 *     2026-11-29. Every other command still runs at 0.75 RPM, and the
 *     1 RPM ceiling stands for every other sketch.
 *   - A stopped full turn is finished ("f") or backed out ("b") at
 *     0.75 RPM, like any other stopped move.
 *
 * WHAT CHANGED FROM v08 (in v09)
 *   - A stop sent during one of the short pauses (between a nudge's two
 *     legs, or between channels in n and a) is caught at once. v08 noticed
 *     it only when the next move began, so that move turned one microstep
 *     before stopping.
 *   - A prism stopped less than a degree from square is reported as "less
 *     than a degree off square" instead of "about 0 degrees".
 *   Motion, ramps and speed are unchanged from v08.
 *
 * WHAT CHANGED FROM v07 (in v08)
 *   - Short moves are smooth. Each step runs at the slower of the speed
 *     allowed by the steps already taken and by the steps still to go, so
 *     a finish or back-out shorter than two ramps speeds up only as far as
 *     it can slow down again, and always ends at the starting crawl. v07
 *     could stop dead from nearly full speed, or drop to under half speed
 *     in one step, on any move under 400 steps (under 50 for a nudge).
 *     Longer moves, full face turns included, run exactly as before.
 *   - With the Serial Monitor's line ending set to "Both NL & CR", the
 *     newline that follows a command's carriage return is taken with it.
 *     v07 read that newline as a stop request, so every move stopped one
 *     step in.
 *   - The corrected-tables printout says four blocks, not three, and
 *     names the choreography sketches that read the fourth (direction).
 *   - The sketch refuses to compile if its speed constants would pass the
 *     authorised 1 RPM.
 *
 * WHAT CHANGED FROM v06 — STOP RECOVERY
 *   - A stopped move is now remembered as one count: how far that prism
 *     sits from the square position it started from, adding every leg it
 *     actually turned. "b" drives the count back to zero; "f" drives it to
 *     the next face, or back to zero for a nudge, which has no next face.
 *     v06 remembered only the leg that was stopped, so finishing a stopped
 *     nudge's first leg, or backing out its return leg, left the prism ten
 *     degrees off while saying it was square.
 *   - While a prism sits off square, every command that moves anything
 *     other than "f" and "b" is refused, naming the channel to square
 *     first, so a neighbour never turns past it and a second stop can never
 *     overwrite the first.
 *   - "That prism is square again" is printed only after checking the
 *     count is back at zero or on the next face.
 *
 * PURPOSE
 *   Joel re-landed all four wires of all twelve motors onto A+ A- B+ B-.
 *   Two questions follow, and this sketch answers both in one pass:
 *     1. Does each motor turn smoothly, and which way round is it?
 *     2. Which prism, counting from the left, does each channel drive?
 *   When all twelve are recorded it prints corrected pin tables AND a
 *   direction table, ready to paste into the choreography sketch.
 *
 * WHAT CHANGED FROM v04
 *   - A plain channel number now does a short NUDGE: about ten degrees
 *     out and straight back, roughly seven seconds for the round trip.
 *     A dead or mis-paired motor shows itself immediately, and the prism
 *     ends exactly where it started. The whole row takes about two
 *     minutes instead of eight. The full 120-degree face turn is still
 *     there, on the "t" commands.
 *   - Any move can be STOPPED. Send anything on the serial line and the
 *     motor eases to a halt in about a second. If that leaves a prism at
 *     a partial angle, "f" finishes the turn and "b" backs it out.
 *   - Rotation direction is recorded alongside position, so a motor whose
 *     coil pair went on backwards is caught here rather than later.
 *
 * MOTION
 *   Same engine as the choreography (Timer1 interrupt, integer S-curve
 *   ramps, direct port writes). Cruise speed 0.75 RPM, unchanged from
 *   v04 and below the authorised 1 RPM ceiling. The full-turn command
 *   "r" cruises at 1.5 RPM and the face sequence "s" at 4 RPM, both
 *   authorised by Joel for these one-prism-at-a-time tests only.
 *
 * BEFORE YOU RUN THIS — SET THE CURRENT DIALS
 *   Measure DC volts between ground and the dial's single leg (the one
 *   facing the green screw terminal — the plastic body and slot are
 *   connected to nothing). Aim for 1.00 V, about 1.3 A per phase, which
 *   is ample at this speed. Twelve motors standing still then draw
 *   roughly 80 W of the 156 W supply.
 *
 *   The dial's voltage is generated inside the driver chip and needs 24 V
 *   present. The coloured lights on the board run off the Arduino's 5 V
 *   and prove nothing about the motor supply.
 *
 *   Correction, 29 July 2026: an earlier note here said the dials could
 *   reach 2 A and that twelve motors at rest drew 155 W. Adafruit's
 *   schematic shows the dial physically tops out near 1.5 A, so the real
 *   figure at maximum is closer to 110 W. Full working in
 *   "TMC2209 Wiring and Power Reference.html" in the project root.
 *
 * SAFETY
 *   Since v15 a prism stopped off square no longer blocks the next move.
 *   Of the Hall sensor pins 2-13, only those listed in HALL_PIN_OF_PRISM are
 *   read (pin 8, prism 7). Permanent memory: the prism map in EEPROM bytes
 *   0 to 19, Hall calibrations in bytes 32 to 79. Only calibrated prisms
 *   move without a command, after a 5 second countdown at power-up.
 *
 * HOW TO USE
 *   Open the Serial Monitor at 115200 baud, set line ending to Newline.
 *   Type "?" for the command list.
 * ============================================================
 */

#include <avr/interrupt.h>
#include <avr/io.h>
#include <EEPROM.h>
#include "show_table.h"

#define NUM_MOTORS 12

// === CHANNEL HARDWARE MAP (fixed by the shield — do not reorder) ===
// Channel 0 is the driver on STEP pin 35, channel 11 is STEP pin 46.
volatile uint8_t *chStepPort[NUM_MOTORS] = {
    &PORTC, &PORTC, &PORTC,
    &PORTD,
    &PORTG, &PORTG, &PORTG,
    &PORTL, &PORTL, &PORTL, &PORTL, &PORTL
};
const char chPortName[NUM_MOTORS][6] = {
    "PORTC", "PORTC", "PORTC",
    "PORTD",
    "PORTG", "PORTG", "PORTG",
    "PORTL", "PORTL", "PORTL", "PORTL", "PORTL"
};
const uint8_t chStepBit[NUM_MOTORS] = {2, 1, 0, 7, 2, 1, 0, 7, 6, 5, 4, 3};
const uint8_t chStepPinLabel[NUM_MOTORS] = {35, 36, 37, 38, 39, 40,
                                            41, 42, 43, 44, 45, 46};
const uint8_t chDirPin[NUM_MOTORS] = {18, 19, 20, 21, 22, 23,
                                      24, 25, 26, 27, 28, 29};

#define CCW LOW
#define CW  HIGH

#define MICRO_MULT 1
#define STEPS_120 (1067L * MICRO_MULT)
#define STEPS_NUDGE (89L * MICRO_MULT)   // about 10 degrees — visible, quick, reversible
#define STEPS_360 (3200L * MICRO_MULT)   // one full turn, back onto the starting face

// === SPEED: one cruise speed for every move, set by Joel ===
// RPM = 375 / cruiseTk (50 us tick, 1/8 microstepping). 75 is exactly 5 RPM,
// the speed Joel set on 2026-12-04. The "rpm" command changes it. There is no
// ceiling beyond what Joel specifies; use only a speed he has asked for.
#define RAMP_MAX 800
long rampSteps = 2;              // steps in the run-up, set by buildRampTables
unsigned int rampTenths = 30;    // run-up time Joel asked for, tenths of a second
#define NUDGE_RAMP_STEPS 25L
#define RAMP_START_TK 1333U
unsigned int cruiseTk = 75;

// Kept so the older callers still read as they did; every profile now runs at
// cruiseTk, and only the nudge has its own shorter ramp.
#define PROFILE_FACE  0
#define PROFILE_NUDGE 1
#define PROFILE_FULL  2
#define PROFILE_SEQ   3

// The middle face of every three is one step short, so three faces are 3200.
#define STEPS_120_SHORT (3200L * MICRO_MULT - 2 * STEPS_120)

static_assert(MICRO_MULT == 1, "drivers are jumpered for 1/8 microstepping");

// How much slower each step gets while stopping. 40 ticks per step walks the
// speed from cruise back to the starting crawl in about twenty steps — roughly
// one second — so a stop is a gentle ease-off, never a jolt.
#define ABORT_DECEL_TK 40U

// One table per ramp. Slowing down reads the same table from the other end,
// counting the steps still to go, so no separate down table is needed.
unsigned int rampUpTable[RAMP_MAX];
unsigned int nudgeUpTable[NUDGE_RAMP_STEPS];

static void fillRamp(unsigned int *up, long n, long rangeTk) {
  for (long i = 0; i < n; i++) {
    long denom = n * n;
    up[i] = RAMP_START_TK - (unsigned int)((i * i * rangeTk) / denom);
  }
}

// Distance covered, in steps, at fraction u of a ramp lasting T ticks whose
// speed eases from v0 to vc along 3u^2 - 2u^3.
static float easeX(float u, float T, float v0, float vc) {
  float u3 = u * u * u;
  return T * (v0 * u + (vc - v0) * (u3 - 0.5f * u3 * u));
}

// Called at start and by "rpm" and "ramp", never while a motor is moving.
// Floating point is used here only; the interrupt reads the finished table.
long buildEase(unsigned int *tbl, unsigned int ct, unsigned int tenths, long maxN);
void buildRampTables() {
  fillRamp(nudgeUpTable, NUDGE_RAMP_STEPS, RAMP_START_TK - cruiseTk);
  rampSteps = buildEase(rampUpTable, cruiseTk, rampTenths, RAMP_MAX);
}

// Fills tbl with the eased run-up to cruise tick count ct lasting about
// tenths/10 seconds; returns its length in steps.
long buildEase(unsigned int *tbl, unsigned int ct, unsigned int tenths, long maxN) {
  float v0 = 1.0f / RAMP_START_TK;            // steps per tick at the starting crawl
  float vc = 1.0f / ct;                       // steps per tick at cruise
  float mean = (v0 + vc) * 0.5f;
  long n = (long)(mean * tenths * 2000.0f);   // 0.1 s is 2000 ticks of 50 us
  if (n > maxN) n = maxN;
  if (n < 2) n = 2;
  float T = n / mean;
  float uPrev = 0, tPrev = 0;
  for (long i = 0; i < n; i++) {
    float lo = uPrev, hi = 1.0f;              // find where the prism reaches step i+1
    for (uint8_t k = 0; k < 20; k++) {
      float mid = (lo + hi) * 0.5f;
      if (easeX(mid, T, v0, vc) < (float)(i + 1)) lo = mid; else hi = mid;
    }
    float t = hi * T;
    long tk = (long)(t - tPrev + 0.5f);
    if (tk < (long)ct) tk = ct;
    if (tk > (long)RAMP_START_TK) tk = RAMP_START_TK;
    tbl[i] = (unsigned int)tk;
    uPrev = hi; tPrev = t;
  }
  return n;
}

// Prints the run-up time the table really gives, for example "3.0 seconds".
void printRamp() {
  unsigned long ticks = 0;
  for (long i = 0; i < rampSteps; i++) ticks += rampUpTable[i];
  unsigned long tenths = (ticks + 1000) / 2000;
  Serial.print(tenths / 10);
  Serial.print('.');
  Serial.print(tenths % 10);
  Serial.print(F(" seconds ("));
  Serial.print(rampSteps);
  Serial.print(F(" steps)"));
}

// Prints the cruise speed to two decimal places, for example "5.00 RPM".
void printRpm() {
  unsigned long c = 37500UL / cruiseTk;
  Serial.print(c / 100);
  Serial.print('.');
  if (c % 100 < 10) Serial.print('0');
  Serial.print(c % 100);
  Serial.print(F(" RPM"));
}

// === MOTOR STATE ===
struct MotorState {
  volatile long targetSteps;
  volatile long currentStep;
  volatile unsigned int ticksToNext;
  volatile unsigned int tickCounter;
  volatile bool active;
  volatile unsigned int cruise;   // the show's own cruise for this prism; 0 = moveCruiseTk
};
volatile MotorState motor[NUM_MOTORS];

// Which ramp profile the move in progress is using, and whether a stop has
// been asked for. Only one motor ever moves in this sketch, so one set of
// these serves the whole engine.
volatile long moveRampSteps = 2;
const unsigned int * volatile moveRamp = rampUpTable;
volatile unsigned int moveCruiseTk = 75;
volatile bool abortReq = false;

// === TIMER1 ISR — 50us tick ===
ISR(TIMER1_COMPA_vect) {
  for (uint8_t m = 0; m < NUM_MOTORS; m++) {
    if (!motor[m].active) continue;
    motor[m].tickCounter--;
    if (motor[m].tickCounter == 0) {
      *chStepPort[m] |= (1 << chStepBit[m]);
      __asm__ __volatile__("nop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\n"
                           "nop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\n");
      *chStepPort[m] &= ~(1 << chStepBit[m]);
      motor[m].currentStep++;
      if (motor[m].currentStep >= motor[m].targetSteps) {
        motor[m].active = false;
        continue;
      }
      if (abortReq) {
        // Ease off: lengthen the gap between steps until the motor is back at
        // its crawling start speed, then stop. Continuous from whatever speed
        // it was doing, so there is no lurch.
        unsigned int t = motor[m].ticksToNext;
        if (t + ABORT_DECEL_TK >= RAMP_START_TK) {
          motor[m].active = false;
          continue;
        }
        motor[m].ticksToNext = t + ABORT_DECEL_TK;
        motor[m].tickCounter = motor[m].ticksToNext;
        continue;
      }
      // The slower of the speed allowed by the steps taken and by the steps
      // left, so a move too short for a full ramp up and down never stops
      // hard or jumps in speed. Moves of two ramps or more are unchanged.
      long i = motor[m].currentStep;
      long r = motor[m].targetSteps - 1 - i;             // steps left after the next one
      const unsigned int *up = moveRamp;
      unsigned int cruise = motor[m].cruise ? motor[m].cruise : moveCruiseTk;
      unsigned int a = (i < moveRampSteps) ? up[i] : cruise;
      unsigned int b = (r < moveRampSteps) ? up[r] : cruise;
      unsigned int t = (a > b) ? a : b;
      motor[m].ticksToNext = (t > cruise) ? t : cruise;   // never faster than this move's cruise
      motor[m].tickCounter = motor[m].ticksToNext;
    }
  }
}

// === THE PRISM MAP ===
// chanOfPrism[p] = which driver channel (0..11) turns prism p (0 = leftmost).
// It starts straight and is corrected from Joel's answers. confirmedMask has
// bit p set once he has watched prism p turn and typed its own number.
// reversedOfChannel[c] = true if he marked that prism as turning the other way.
uint8_t chanOfPrism[NUM_MOTORS];
uint16_t confirmedMask = 0;
bool reversedOfChannel[NUM_MOTORS];

// The channel whose turn is waiting for "which prism was that?", or -1.
int askCh = -1;

#define MAP_ADDR 0
#define MAP_FORMAT 1

// The prism number (1..12) a channel is filed under.
int prismNo(int ch) {
  for (uint8_t p = 0; p < NUM_MOTORS; p++) if (chanOfPrism[p] == ch) return p + 1;
  return 0;
}

void straightMap() {
  for (uint8_t i = 0; i < NUM_MOTORS; i++) {
    chanOfPrism[i] = i;
    reversedOfChannel[i] = false;
  }
  confirmedMask = 0;
}

void saveMap() {
  uint16_t rev = 0;
  for (uint8_t c = 0; c < NUM_MOTORS; c++) if (reversedOfChannel[c]) rev |= (1U << c);
  uint8_t b[20];
  b[0] = 'T'; b[1] = 'V'; b[2] = MAP_FORMAT;
  for (uint8_t i = 0; i < NUM_MOTORS; i++) b[3 + i] = chanOfPrism[i];
  b[15] = confirmedMask & 0xFF; b[16] = confirmedMask >> 8;
  b[17] = rev & 0xFF;           b[18] = rev >> 8;
  uint8_t x = 0xA5;
  for (uint8_t i = 3; i < 19; i++) x ^= b[i];
  b[19] = x;
  for (uint8_t i = 0; i < 20; i++) EEPROM.update(MAP_ADDR + i, b[i]);
}

// THE LOCKED MAP. Entry p is the driver channel (1..12) that turns prism p+1,
// counted from the left. Recorded by Joel at the sculpture on 2026-12-04.
// DO NOT EDIT. Changing it means a new sketch version, with Joel's say-so.
const uint8_t LOCKED_MAP[NUM_MOTORS] = {1, 2, 3, 4, 6, 5, 8, 7, 9, 10, 11, 12};

// Loads LOCKED_MAP. Returns true if the board's permanent memory already held
// the same map; if it did not, the permanent copy is rewritten to match.
bool loadMap() {
  bool same = (EEPROM.read(MAP_ADDR) == 'T' && EEPROM.read(MAP_ADDR + 1) == 'V' &&
               EEPROM.read(MAP_ADDR + 2) == MAP_FORMAT);
  for (uint8_t i = 0; i < NUM_MOTORS; i++) {
    chanOfPrism[i] = LOCKED_MAP[i] - 1;
    reversedOfChannel[i] = false;
    if (EEPROM.read(MAP_ADDR + 3 + i) != chanOfPrism[i]) same = false;
  }
  confirmedMask = 0x0FFF;
  if (EEPROM.read(MAP_ADDR + 15) != 0xFF || EEPROM.read(MAP_ADDR + 16) != 0x0F ||
      EEPROM.read(MAP_ADDR + 17) != 0 || EEPROM.read(MAP_ADDR + 18) != 0) same = false;
  if (!same) saveMap();
  return same;
}

void printMapping();
void printCorrectedTables();
bool waitMotorLaunch(int ch, uint8_t dir, long steps, uint8_t profile);

// === A PRISM LEFT OFF SQUARE ===
// If a move is stopped part-way the prism is at an angle, which the rest of
// this sketch promises never to leave. offCh is that channel (-1 while every
// prism is square). offSteps is how far it sits from the square position the
// move started from, in microsteps, positive for CCW, summed over every leg it
// actually turned. offDest is where "f" takes it: the next face for a face
// turn, zero for a nudge. While offCh is set, only f and b move anything.
int  offCh = -1;
long offSteps = 0;
long offDest = 0;
bool offNudge = false;

// === MOVE HELPERS ===
void launchMotor(int m, uint8_t dir, long steps, uint8_t profile) {
  digitalWrite(chDirPin[m], dir);
  delayMicroseconds(5);
  cli();
  if (profile == PROFILE_NUDGE) { moveRamp = nudgeUpTable; moveRampSteps = NUDGE_RAMP_STEPS; }
  else                          { moveRamp = rampUpTable;  moveRampSteps = rampSteps; }
  moveCruiseTk = cruiseTk;
  abortReq = false;
  motor[m].targetSteps = steps;
  motor[m].currentStep = 0;
  motor[m].ticksToNext = RAMP_START_TK;
  motor[m].tickCounter = RAMP_START_TK;
  motor[m].active = true;
  sei();
}

// The line that asked for a stop is used up entirely: 30 ms of silence ends it.
// At 115200 baud a line's bytes arrive 87 us apart, so a plain drain of what has
// already landed leaves the rest to be read as a second stop or a new command.
// hadText: the caller already read a character of this line that was not a line
// ending. Says so when the line held text, so the sender knows it did not run.
void swallowLine(bool hadText) {
  unsigned long t0 = millis();
  while (millis() - t0 < 30) {
    if (Serial.available()) {
      char c = Serial.read();
      if (c != '\r' && c != '\n') hadText = true;
      t0 = millis();
    }
  }
  if (hadText) Serial.println(F("  (that line was used as the stop and was not run)"));
}

// Waits out a move, watching the serial line the whole time. Anything arriving
// stops the motor. Adds the steps the motor actually took, with their
// direction, to offSteps. Returns true if the move finished, false if it was
// stopped (even when the ease-off happened to carry it to the end).
bool waitMotor(int m, uint8_t dir) {
  bool stopped = false;
  while (motor[m].active) {
    if (!stopped && Serial.available()) {
      abortReq = true;
      stopped = true;
      swallowLine(false);
    }
  }
  cli();
  long done = motor[m].currentStep;
  sei();
  abortReq = false;
  offSteps += (dir == CCW) ? done : -done;
  return !stopped;
}

// Every move starts from a square prism: start its count at zero.
void beginOp(int ch, long dest, bool isNudge) {
  offCh = ch;
  offSteps = 0;
  offDest = dest;
  offNudge = isNudge;
}

int offDegrees() {
  long a = (offSteps < 0) ? -offSteps : offSteps;
  return (int)((a * 120L) / STEPS_120);
}

// "about 7 degrees", or "less than a degree" when that would round to zero.
void printOffAngle() {
  int d = offDegrees();
  if (d == 0) { Serial.print(F("less than a degree")); return; }
  Serial.print(F("about "));
  Serial.print(d);
  Serial.print(F(" degrees"));
}

// A pause that listens. Returns true, with the input cleared, if anything
// arrives during it, so a stop sent between moves is never left waiting for
// the next move to start.
bool pauseStopped(unsigned long ms) {
  unsigned long t0 = millis();
  while (millis() - t0 < ms) {
    if (Serial.available()) {
      swallowLine(false);
      return true;
    }
  }
  return false;
}

// After a stop: keep the record while the prism is off square, and say so.
void reportStop() {
  Serial.println();
  Serial.print(F("  STOPPED. Prism "));
  Serial.print(prismNo(offCh));
  if (offSteps == 0 || offSteps == offDest) {
    Serial.println(F(" was already square, so there is nothing to finish."));
    Serial.println();
    offCh = -1;
    return;
  }
  Serial.print(F(" is sitting "));
  printOffAngle();
  Serial.println(F(" off square."));
  if (offNudge) {
    Serial.println(F("  Type  f  or  b  to bring it back to where it started."));
  } else {
    Serial.println(F("  Type  f  to finish the turn, or  b  to back it out."));
  }
  Serial.println(F("  Or carry on with any other command and leave it there."));
  Serial.println();
}

// Every command that moves a prism calls this first. Since v15 it only warns
// and forgets the stopped prism; it never refuses (Joel, 2026-12-04).
extern int seqPendingCh;
bool refuseWhileOff() {
  if (offCh < 0) return false;
  Serial.print(F("  NOTE: prism "));
  Serial.print(prismNo(offCh));
  Serial.print(F(" is still sitting "));
  printOffAngle();
  Serial.println(F(" off square. Carrying on;"));
  Serial.println(F("  f and b no longer apply to it. Watch its neighbours."));
  offCh = -1;
  seqPendingCh = -1;
  return false;
}

// A short out-and-back. The prism ends exactly where it started, so this is
// safe to run on every channel in a row.
void nudge(int ch, uint8_t dir) {
  Serial.print(F("  Nudging prism "));
  Serial.print(prismNo(ch));
  Serial.print(F("  (step wire on terminal "));
  Serial.print(chStepPinLabel[ch]);
  Serial.print(F(", direction wire on terminal "));
  Serial.print(chDirPin[ch]);
  Serial.println(F(")  ten degrees and back..."));

  beginOp(ch, 0, true);
  if (!waitMotorLaunch(ch, dir, STEPS_NUDGE, true)) { reportStop(); return; }
  if (pauseStopped(400)) { reportStop(); return; }
  if (!waitMotorLaunch(ch, (dir == CCW) ? CW : CCW, STEPS_NUDGE, true)) { reportStop(); return; }
  offCh = -1;

  Serial.println(F("  Back where it started."));
  Serial.println();
}

// Launch plus wait, so the callers above read cleanly.
bool waitMotorLaunch(int ch, uint8_t dir, long steps, uint8_t profile) {
  launchMotor(ch, dir, steps, profile);
  return waitMotor(ch, dir);
}

// The full 120 degree face change — the old v04 behaviour, kept for when a
// prism genuinely needs to land on a different picture.
void faceTurn(int ch, uint8_t dir) {
  Serial.print(F("  Turning prism "));
  Serial.print(prismNo(ch));
  Serial.print(F(" a full face "));
  Serial.print(dir == CW ? F("clockwise") : F("counterclockwise"));
  Serial.println(F(". Enter on its own stops it."));

  beginOp(ch, (dir == CCW) ? STEPS_120 : -STEPS_120, false);
  if (!waitMotorLaunch(ch, dir, STEPS_120, false)) { reportStop(); return; }
  offCh = -1;
  Serial.println(F("  Done."));
  Serial.println();
}

// Joel's answer: channel c is really prism q (0-based). Corrects the map and
// writes it to permanent memory.
void applyAnswer(int c, int q, bool rev) {
  int p = prismNo(c) - 1;
  reversedOfChannel[c] = rev;
  if (q == p) {
    confirmedMask |= (1U << p);
    Serial.print(F("  Saved: prism "));
    Serial.print(p + 1);
    Serial.println(F(" is confirmed."));
  } else {
    uint8_t other = chanOfPrism[q];
    bool wasConfirmed = (confirmedMask >> q) & 1;
    chanOfPrism[q] = c;
    chanOfPrism[p] = other;
    confirmedMask |= (1U << q);
    confirmedMask &= ~(1U << p);
    Serial.print(F("  Saved: that one is prism "));
    Serial.print(q + 1);
    Serial.print(F(" from now on. The number "));
    Serial.print(p + 1);
    Serial.println(F(" now points at a"));
    Serial.println(F("  different motor, not checked yet."));
    if (wasConfirmed) {
      Serial.print(F("  NOTE: prism "));
      Serial.print(q + 1);
      Serial.println(F(" had already been confirmed on another motor. This"));
      Serial.println(F("  answer replaces that one."));
    }
  }
  saveMap();
}

// Reads "7" or "7R" as the answer to the waiting question. Returns false,
// with the question still waiting, if it is not a prism number.
bool takeAnswer(char *s) {
  int q = atoi(s);
  bool rev = (strchr(s, 'R') != NULL) || (strchr(s, 'r') != NULL);
  if (q < 1 || q > NUM_MOTORS) {
    Serial.println(F("  A prism number from 1 to 12, please."));
    return false;
  }
  int c = askCh;
  askCh = -1;
  applyAnswer(c, q - 1, rev);
  return true;
}

// Like waitMotor, but a prism number typed while the prism turns is taken as
// the answer and the turn carries on. Enter on its own, or anything that is
// not part of a number, stops the motor.
bool waitMotorAsk(int m, uint8_t dir) {
  bool stopped = false;
  bool prevCR = false;
  char buf[6];
  uint8_t n = 0;
  while (motor[m].active) {
    if (stopped || !Serial.available()) continue;
    char c = Serial.read();
    if (c == '\n' && prevCR) { prevCR = false; continue; }
    prevCR = (c == '\r');
    bool stopNow = false;
    if (c == '\n' || c == '\r') {
      buf[n] = '\0';
      if (n > 0 && askCh >= 0) { takeAnswer(buf); n = 0; }
      else stopNow = true;
    } else if (askCh >= 0 && n < sizeof(buf) - 1 &&
               ((c >= '0' && c <= '9') || c == 'R' || c == 'r' || c == ' ')) {
      buf[n++] = c;
    } else {
      stopNow = true;
    }
    if (stopNow) {
      abortReq = true;
      stopped = true;
      swallowLine(c != '\n' && c != '\r');
    }
  }
  cli();
  long done = motor[m].currentStep;
  sei();
  abortReq = false;
  offSteps += (dir == CCW) ? done : -done;
  return !stopped;
}

// One face on one prism.
void identifyTurn(int p, uint8_t dir) {
  int ch = chanOfPrism[p];
  Serial.println();
  Serial.print(F("  Turning prism "));
  Serial.print(p + 1);
  Serial.println(F(" one face (120 degrees)."));
  Serial.println(F("  Enter on its own stops it."));
  beginOp(ch, (dir == CCW) ? STEPS_120 : -STEPS_120, false);
  launchMotor(ch, dir, STEPS_120, PROFILE_SEQ);
  if (!waitMotorAsk(ch, dir)) reportStop();
  else {
    offCh = -1;
    Serial.println(F("  Turn finished."));
  }
  Serial.println();
}

// === REPORTING ===
void printMapping() {
  Serial.println();
  Serial.println(F("--- PRISM MAP (LOCKED: fixed in the program, copied to permanent memory) ---"));
  Serial.println(F("  prism from the left -> driver channel (step terminal)"));
  uint8_t confirmed = 0;
  for (uint8_t p = 0; p < NUM_MOTORS; p++) {
    uint8_t c = chanOfPrism[p];
    Serial.print(F("     "));
    if (p + 1 < 10) Serial.print(' ');
    Serial.print(p + 1);
    Serial.print(F("  ->  "));
    if (c + 1 < 10) Serial.print(' ');
    Serial.print(c + 1);
    Serial.print(F(" ("));
    Serial.print(chStepPinLabel[c]);
    Serial.print(F(")   "));
    if ((confirmedMask >> p) & 1) {
      Serial.print(F("locked"));
      confirmed++;
    } else {
      Serial.print(F("not checked"));
    }
    Serial.println(reversedOfChannel[c] ? F(", turns the other way") : F(""));
  }
  Serial.print(F("  "));
  Serial.print(confirmed);
  Serial.println(F(" of 12 locked. Type  tables  for the choreography pin tables."));
  Serial.println();
}

void printCorrectedTables() {
  const uint8_t *channelOfPhysical = chanOfPrism;

  Serial.println();
  Serial.println(F("=== PIN TABLES FROM THE LOCKED MAP ==="));
  Serial.println(F("Paste these four blocks over the matching lines near the"));
  Serial.println(F("top of the choreography sketch. They are in prism order,"));
  Serial.println(F("left to right, so prism 1 really is the leftmost."));
  Serial.println();

  Serial.println(F("volatile uint8_t *stepPort[NUM_MOTORS] = {"));
  Serial.print(F("    "));
  for (uint8_t p = 0; p < NUM_MOTORS; p++) {
    Serial.print('&');
    Serial.print(chPortName[channelOfPhysical[p]]);
    if (p < NUM_MOTORS - 1) Serial.print(F(", "));
    if (p == 5) { Serial.println(); Serial.print(F("    ")); }
  }
  Serial.println();
  Serial.println(F("};"));

  Serial.print(F("const uint8_t stepBit[NUM_MOTORS] = {"));
  for (uint8_t p = 0; p < NUM_MOTORS; p++) {
    Serial.print(chStepBit[channelOfPhysical[p]]);
    if (p < NUM_MOTORS - 1) Serial.print(F(", "));
  }
  Serial.println(F("};"));

  Serial.print(F("const uint8_t dirPin[NUM_MOTORS] = {"));
  for (uint8_t p = 0; p < NUM_MOTORS; p++) {
    Serial.print(chDirPin[channelOfPhysical[p]]);
    if (p < NUM_MOTORS - 1) Serial.print(F(", "));
  }
  Serial.println(F("};"));

  // The level to write on the direction wire to get the reference rotation.
  // A motor whose coil pair went on backwards needs the opposite level.
  Serial.print(F("const uint8_t dirCCW[NUM_MOTORS] = {"));
  bool anyReversed = false;
  for (uint8_t p = 0; p < NUM_MOTORS; p++) {
    bool rev = reversedOfChannel[channelOfPhysical[p]];
    if (rev) anyReversed = true;
    Serial.print(rev ? F("HIGH") : F("LOW"));
    if (p < NUM_MOTORS - 1) Serial.print(F(", "));
  }
  Serial.println(F("};"));

  Serial.println();
  if (anyReversed) {
    Serial.println(F("Some prisms turn the opposite way to the rest. The fourth"));
    Serial.println(F("block above cancels that out in software, so there is no"));
    Serial.println(F("need to re-wire, but only choreography v7.14 and later read"));
    Serial.println(F("it. An older sketch would turn those prisms into their"));
    Serial.println(F("neighbours."));
  } else {
    Serial.println(F("Every prism turns the same way. Nothing to correct."));
  }
  Serial.println(F("Check one prism by eye: if it turns the wrong way in the"));
  Serial.println(F("choreography, swap every LOW and HIGH in the fourth block."));
  Serial.println();
  Serial.println(F("Copy the blocks above somewhere safe before unplugging."));
  Serial.println();
}

void printHelp() {
  Serial.println();
  Serial.println(F("=== COMMANDS ==="));
  Serial.println(F("  1 .. 12      turn that prism, counted from the left, one face"));
  Serial.println(F("               (120 degrees) clockwise"));
  Serial.println(F("  -1 .. -12    the same turn, the other way"));
  Serial.println(F("  g 1 2        turn the listed prisms one face TOGETHER, clockwise;"));
  Serial.println(F("  g- 1 2       counterclockwise;  g all  the whole row"));
  Serial.println(F("  w 12 1 0.2   waterfall: prism 12 turns one face, 11 starts 0.2 seconds"));
  Serial.println(F("               later, and so on to 1;  w-  counterclockwise"));
  Serial.println(F("  show         THE TOTAL SHOW: the twelve Blender sections, looping;"));
  Serial.println(F("               send anything to stop it square"));
  Serial.println(F("  rpm 5        set the cruise speed for every move (rpm alone shows it)"));
  Serial.println(F("  ramp 3       set the eased run-up time in seconds (ramp alone shows it)"));
  Serial.println(F("  p            show the prism map (locked; no command changes it)"));
  Serial.println(F("  tables       print the pin tables for the choreography sketches"));
  Serial.println(F("  h            watch the Hall sensor (pin 8) with nothing moving"));
  Serial.println(F("  h 7          prism 7 turns once and reports where the magnet passes;"));
  Serial.println(F("  h 7 3        three turns in a row (1 to 5)"));
  Serial.println(F("  cal 7        prism 7's present position becomes HOME (saved for good);"));
  Serial.println(F("               it turns once to find its magnet, then the loop starts"));
  Serial.println(F("  auto         closed loop: calibrated prisms turn, rest 2 s, repeat"));
  Serial.println(F("               (starts by itself at power-up once a prism is calibrated)"));
  Serial.println(F("  uncal 7      erase prism 7's calibration"));
  Serial.println();
  Serial.println(F("  n            nudge every prism in turn, 1 through 12"));
  Serial.println(F("               (ten degrees out and back each)"));
  Serial.println();
  Serial.println(F("  t1 .. t12    full 120 degree face change, clockwise"));
  Serial.println(F("  t-1 .. t-12  the same face change counterclockwise"));
  Serial.println(F("  a            face-change every prism in turn, clockwise"));
  Serial.println();
  Serial.println(F("  r            one full clockwise turn on every prism in turn"));
  Serial.println(F("  r1 .. r12    one full clockwise turn;  r-1 .. r-12  counterclockwise"));
  Serial.println();
  Serial.println(F("  s            looping face sequence: one prism after another"));
  Serial.println(F("               turns one face down the row, then it"));
  Serial.println(F("               goes round again onto the next face until you stop it"));
  Serial.println(F("  s-           the same looping sequence, turning the other way"));
  Serial.println();
  Serial.println(F("  f            finish a turn that you stopped part-way (a stopped"));
  Serial.println(F("               nudge goes back to where it started)"));
  Serial.println(F("  b            back out a turn that you stopped part-way"));
  Serial.println(F("  ?            show this list again"));
  Serial.println();
  Serial.println(F("TO STOP A MOVE: press Enter on its own. The motor eases to a halt"));
  Serial.println(F("in about a second. f finishes that turn and b backs it out."));
  Serial.println();
  Serial.println(F("Nothing moves unless you ask it to, except calibrated prisms: their"));
  Serial.println(F("closed loop starts 5 seconds after power-up (send anything to cancel)."));
  Serial.println();
}

// A stop between channels: every prism is already square.
void stoppedBetween() {
  Serial.println();
  Serial.println(F("  STOPPED between prisms. Every prism is square."));
  Serial.println();
}

void nudgeAll() {
  Serial.println();
  Serial.println(F("Nudging prisms 1 through 12, one at a time, ten degrees each."));
  Serial.println(F("Watch the row. Every prism ends where it started."));
  Serial.println(F("Send anything to stop."));
  Serial.println();
  for (uint8_t p = 0; p < NUM_MOTORS; p++) {
    uint8_t c = chanOfPrism[p];
    Serial.print(F("  prism "));
    if (p + 1 < 10) Serial.print(' ');
    Serial.print(p + 1);
    Serial.println(F(" ..."));
    beginOp(c, 0, true);
    if (!waitMotorLaunch(c, CCW, STEPS_NUDGE, true)) { reportStop(); return; }
    if (pauseStopped(400)) { reportStop(); return; }
    if (!waitMotorLaunch(c, CW, STEPS_NUDGE, true)) { reportStop(); return; }
    offCh = -1;
    if (p + 1 < NUM_MOTORS && pauseStopped(700)) { stoppedBetween(); return; }
  }
  Serial.println();
  Serial.println(F("Row finished. Anything that stayed still, buzzed, or shuddered"));
  Serial.println(F("instead of turning is the one to look at."));
  Serial.println();
}

void sweepAll() {
  Serial.println();
  Serial.println(F("Full face change on prisms 1 through 12, one at a time."));
  Serial.println(F("Send anything to stop."));
  Serial.println();
  for (uint8_t p = 0; p < NUM_MOTORS; p++) {
    uint8_t c = chanOfPrism[p];
    Serial.print(F("  prism "));
    if (p + 1 < 10) Serial.print(' ');
    Serial.print(p + 1);
    Serial.println(F(" ..."));
    beginOp(c, -STEPS_120, false);
    if (!waitMotorLaunch(c, CW, STEPS_120, false)) { reportStop(); return; }
    offCh = -1;
    if (p + 1 < NUM_MOTORS && pauseStopped(1200)) { stoppedBetween(); return; }
  }
  Serial.println();
  Serial.println(F("Sweep finished."));
  Serial.println();
}

// One full 360 degree turn. The prism ends on the face it started
// on. Returns false if it was stopped part-way (the stop is already reported).
bool fullTurnOne(int ch, uint8_t dir) {
  beginOp(ch, (dir == CCW) ? STEPS_360 : -STEPS_360, false);
  if (!waitMotorLaunch(ch, dir, STEPS_360, PROFILE_FULL)) { reportStop(); return false; }
  offCh = -1;
  return true;
}

void fullTurnAll() {
  Serial.println();
  Serial.println(F("One full turn on prisms 1 through 12, one at a time."));
  Serial.println(F("Each prism ends on"));
  Serial.println(F("the face it started on. Send anything to stop."));
  Serial.println();
  for (uint8_t p = 0; p < NUM_MOTORS; p++) {
    uint8_t c = chanOfPrism[p];
    Serial.print(F("  prism "));
    if (p + 1 < 10) Serial.print(' ');
    Serial.print(p + 1);
    Serial.println(F(" ..."));
    if (!fullTurnOne(c, CW)) return;
    if (p + 1 < NUM_MOTORS && pauseStopped(1200)) { stoppedBetween(); return; }
  }
  Serial.println();
  Serial.println(F("Row finished. Anything that stayed still, buzzed, shuddered or"));
  Serial.println(F("turned the other way from the rest is the one to look at."));
  Serial.println();
}

// === THE LOOPING FACE SEQUENCE ===
// seqFace[c] counts which of its three faces channel c turns next (the middle
// one is a step short). seqNext is the prism (0 = leftmost) whose turn it is. seqPendingCh
// is a channel stopped part-way through a sequence move, until f or b settles
// whether it reached its next face.
uint8_t seqFace[NUM_MOTORS];
uint8_t seqNext = 0;
unsigned long seqMoves = 0;
int seqPendingCh = -1;
uint8_t seqDir = CW;

void seqAdvance(int ch) {
  seqFace[ch] = (seqFace[ch] + 1) % 3;
  seqNext = (seqNext + 1) % NUM_MOTORS;
  seqMoves++;
}

// One 120 degree face change. Returns false if it was stopped (the
// stop is already reported).
bool seqTurnOne(int ch) {
  long steps = (seqFace[ch] == 1) ? STEPS_120_SHORT : STEPS_120;
  beginOp(ch, (seqDir == CCW) ? steps : -steps, false);
  if (!waitMotorLaunch(ch, seqDir, steps, PROFILE_SEQ)) {
    if (offSteps == offDest) seqAdvance(ch);       // the ease-off carried it onto its face
    else if (offSteps != 0) seqPendingCh = ch;     // part-way: f or b settles it
    reportStop();
    return false;
  }
  offCh = -1;
  seqAdvance(ch);
  return true;
}

void seqLoop() {
  Serial.println();
  Serial.println(F("Face sequence, looping. One prism after another turns one"));
  Serial.println(F("face; then it"));
  Serial.println(F("goes round again onto the next face. Send anything to stop."));
  if (seqNext != 0) {
    Serial.print(F("Carrying on from prism "));
    Serial.print(seqNext + 1);
    Serial.println(F("."));
  }
  Serial.println();
  for (;;) {
    uint8_t p = seqNext;
    uint8_t c = chanOfPrism[p];
    if (p == 0) {
      Serial.print(F("Pass "));
      Serial.println(seqMoves / NUM_MOTORS + 1);
    }
    Serial.print(F("  prism "));
    if (p + 1 < 10) Serial.print(' ');
    Serial.print(p + 1);
    Serial.println(F(" ..."));
    if (!seqTurnOne(c)) return;
    if (pauseStopped(1200)) {
      stoppedBetween();
      Serial.println(F("  Type  s  to carry on the sequence."));
      Serial.println();
      return;
    }
  }
}

// === PICKING UP A STOPPED MOVE ===
// f drives the count to offDest (the next face, or zero for a nudge); b drives
// it to zero. Stopping one of these keeps the record, so f or b can follow.
void resumePartial(bool finish) {
  if (offCh < 0) {
    Serial.println(F("  There is no half-finished turn to deal with."));
    Serial.println();
    return;
  }
  int ch = offCh;
  long target = finish ? offDest : 0;
  long delta = target - offSteps;
  uint8_t dir = (delta > 0) ? CCW : CW;
  long steps = (delta > 0) ? delta : -delta;
  Serial.print(finish ? F("  Finishing") : F("  Backing out"));
  Serial.print(F(" prism "));
  Serial.print(prismNo(ch));
  Serial.println(F("..."));
  if (steps > 0 && !waitMotorLaunch(ch, dir, steps, offNudge)) { reportStop(); return; }
  if (offSteps == 0 || offSteps == offDest) {
    offCh = -1;
    Serial.println(F("  That prism is square again."));
    if (seqPendingCh == ch) {
      if (offSteps != 0) seqAdvance(ch);           // it reached its next face
      seqPendingCh = -1;
      Serial.println(F("  Type  s  to carry on the sequence."));
    }
  } else {
    Serial.print(F("  Prism "));
    Serial.print(prismNo(ch));
    Serial.println(F(" did not reach a square position."));
  }
  Serial.println();
}

// === SEVERAL PRISMS TOGETHER ===
// The listed prisms turn one face in step with each other. list holds prism
// numbers separated by spaces or commas, or "all".
void groupTurn(char *list, uint8_t dir) {
  uint16_t mask = 0;                       // bit c set = channel c takes part
  if (strstr(list, "all") != NULL || strstr(list, "ALL") != NULL) mask = 0x0FFF;
  for (char *q = list; *q; ) {
    if (*q < '0' || *q > '9') { q++; continue; }
    int v = (int)strtol(q, &q, 10);
    if (v < 1 || v > NUM_MOTORS) {
      Serial.println(F("  Prism numbers run from 1 to 12. Nothing moved."));
      Serial.println();
      return;
    }
    mask |= (1U << chanOfPrism[v - 1]);
  }
  if (mask == 0) {
    Serial.println(F("  Name the prisms, for example  g 1 2  or  g- 1 2  or  g all."));
    Serial.println();
    return;
  }
  refuseWhileOff();
  Serial.print(F("  Turning prisms"));
  for (uint8_t p = 0; p < NUM_MOTORS; p++) {
    if (mask & (1U << chanOfPrism[p])) { Serial.print(' '); Serial.print(p + 1); }
  }
  Serial.print(F(" one face together, "));
  Serial.println(dir == CW ? F("clockwise (direction wire HIGH).")
                           : F("counterclockwise (direction wire LOW)."));
  Serial.println(F("  Enter on its own stops them."));

  int first = -1;
  for (uint8_t c = 0; c < NUM_MOTORS; c++) {
    if (!(mask & (1U << c))) continue;
    digitalWrite(chDirPin[c], dir);
    if (first < 0) first = c;
  }
  delayMicroseconds(5);
  cli();
  moveRamp = rampUpTable; moveRampSteps = rampSteps; moveCruiseTk = cruiseTk;
  abortReq = false;
  for (uint8_t c = 0; c < NUM_MOTORS; c++) {
    if (!(mask & (1U << c))) continue;
    motor[c].targetSteps = STEPS_120;
    motor[c].currentStep = 0;
    motor[c].ticksToNext = RAMP_START_TK;
    motor[c].tickCounter = RAMP_START_TK;
    motor[c].active = true;
  }
  sei();

  bool stopped = false;
  for (;;) {
    bool any = false;
    for (uint8_t c = 0; c < NUM_MOTORS; c++) if (motor[c].active) any = true;
    if (!any) break;
    if (!stopped && Serial.available()) {
      abortReq = true;
      stopped = true;
      swallowLine(false);
    }
  }
  abortReq = false;
  cli();
  long done = motor[first].currentStep;
  sei();
  if (stopped && done < STEPS_120) {
    Serial.print(F("  STOPPED about "));
    Serial.print((int)((done * 120L) / STEPS_120));
    Serial.println(F(" degrees into the turn. Their angle is not tracked."));
  } else {
    Serial.println(F("  Turn finished."));
  }
  Serial.println();
}

// === WATERFALL ===
// Reads "0.25", ".25" or "5" as hundredths of a second. Returns -1 if it is
// not a number.
long parseHundredths(char *q) {
  while (*q == ' ') q++;
  if (!((*q >= '0' && *q <= '9') || *q == '.')) return -1;
  long h = 0;
  for (; *q >= '0' && *q <= '9'; q++) h = h * 10 + (*q - '0');
  h *= 100;
  if (*q == '.') {
    if (q[1] >= '0' && q[1] <= '9') {
      h += (q[1] - '0') * 10;
      if (q[2] >= '0' && q[2] <= '9') h += (q[2] - '0');
    }
  }
  return h;
}

// args: first prism, last prism, delay in seconds between one start and the next.
void waterfall(char *args, uint8_t dir) {
  char *q = args;
  long a = strtol(q, &q, 10);
  long b = strtol(q, &q, 10);
  long hund = parseHundredths(q);
  if (a < 1 || a > NUM_MOTORS || b < 1 || b > NUM_MOTORS || a == b || hund < 0 || hund > 6000) {
    Serial.println(F("  Waterfall needs first prism, last prism and the delay in seconds,"));
    Serial.println(F("  for example  w 12 1 0.2 . Nothing moved."));
    Serial.println();
    return;
  }
  refuseWhileOff();
  Serial.print(F("  Waterfall from prism "));
  Serial.print(a);
  Serial.print(F(" to prism "));
  Serial.print(b);
  Serial.print(F(", one face each, "));
  Serial.print(dir == CW ? F("clockwise, ") : F("counterclockwise, "));
  Serial.print(hund / 100);
  Serial.print('.');
  if (hund % 100 < 10) Serial.print('0');
  Serial.print(hund % 100);
  Serial.println(F(" seconds apart."));
  Serial.println(F("  Enter on its own stops it."));

  cli();
  moveRamp = rampUpTable; moveRampSteps = rampSteps; moveCruiseTk = cruiseTk;
  abortReq = false;
  sei();
  bool stopped = false;
  int stepDir = (b > a) ? 1 : -1;
  for (int p = (int)a; ; p += stepDir) {
    uint8_t c = chanOfPrism[p - 1];
    digitalWrite(chDirPin[c], dir);
    delayMicroseconds(5);
    cli();
    motor[c].targetSteps = STEPS_120;
    motor[c].currentStep = 0;
    motor[c].ticksToNext = RAMP_START_TK;
    motor[c].tickCounter = RAMP_START_TK;
    motor[c].active = true;
    sei();
    if (p == (int)b) break;
    unsigned long t0 = millis();
    while (millis() - t0 < (unsigned long)hund * 10UL) {
      if (Serial.available()) { abortReq = true; stopped = true; swallowLine(false); break; }
    }
    if (stopped) break;
  }
  for (;;) {
    bool any = false;
    for (uint8_t c = 0; c < NUM_MOTORS; c++) if (motor[c].active) any = true;
    if (!any) break;
    if (Serial.available()) {
      abortReq = true;
      stopped = true;
      swallowLine(false);
    }
  }
  abortReq = false;
  if (stopped) Serial.println(F("  STOPPED. Prisms may be sitting at angles; they are not tracked."));
  else Serial.println(F("  Waterfall finished."));
  Serial.println();
}

// === THE TOTAL SHOW (v23) ===
// Plays show_table.h in a loop. Each prism has its own list of moves; a move
// starts when its time comes and its prism has been still for a tenth of a
// second. A move is stored as where the prism ends, in degrees from where it
// began the show, and turned into whole microsteps here, so nothing creeps.
#define SHOW_TK 63          // fastest cruise in the show: 375 / 63 = 5.95 RPM, under Joel's 6
#define SHOW_RAMP_TENTHS 10 // eased run-up of 1.0 second at most
#define SHOW_RAMP_MAX 300
#define SHOW_GAP_MS 100UL
#define SHOW_ROUND_PAUSE_MS 5000UL
unsigned int showRamp[SHOW_RAMP_MAX];
long showRampN = 2;

// Degrees to microsteps, rounded to the nearest: 3200 per 360, so 80 per 9.
long degToSteps(long d) {
  return (d >= 0) ? (d * 80L + 4L) / 9L : -((-d * 80L + 4L) / 9L);
}

bool anyActive() {
  for (uint8_t c = 0; c < NUM_MOTORS; c++) if (motor[c].active) return true;
  return false;
}

// Starts channel c turning steps microsteps (signed, positive = clockwise) at
// cruise tick count tk on the show's ramp.
void showLaunch(uint8_t c, long steps, unsigned int tk) {
  if (tk < SHOW_TK) tk = SHOW_TK;
  digitalWrite(chDirPin[c], steps > 0 ? CW : CCW);
  delayMicroseconds(5);
  cli();
  motor[c].cruise = tk;
  motor[c].targetSteps = (steps > 0) ? steps : -steps;
  motor[c].currentStep = 0;
  motor[c].ticksToNext = RAMP_START_TK;
  motor[c].tickCounter = RAMP_START_TK;
  motor[c].active = true;
  sei();
}

// Waits for every prism to stop. Anything sent meanwhile eases them all to a
// halt at once. Returns false if that happened.
bool showWaitAll() {
  bool halted = false;
  while (anyActive()) {
    if (!halted && Serial.available()) {
      abortReq = true;
      halted = true;
      Serial.println(F("  Easing every prism to a halt now. They will sit at angles."));
      swallowLine(false);
    }
  }
  abortReq = false;
  return !halted;
}

void runShow() {
  if (refuseWhileOff()) return;
  showRampN = buildEase(showRamp, SHOW_TK, SHOW_RAMP_TENTHS, SHOW_RAMP_MAX);
  cli();
  moveRamp = showRamp; moveRampSteps = showRampN; abortReq = false;
  sei();
  Serial.println(F("  THE TOTAL SHOW: the twelve Blender sections, looping, no faster than 5.95 RPM."));
  Serial.println(F("  Every prism is taken to be square on a face now."));
  Serial.println(F("  Send anything to stop: moves under way finish, then each prism turns on to"));
  Serial.println(F("  its next face. Send again to halt everything at once."));
  Serial.println();

  long pos[NUM_MOTORS];        // microsteps from the start of the show, kept within one turn
  long base[NUM_MOTORS];       // degrees at the start of this round
  for (uint8_t p = 0; p < NUM_MOTORS; p++) { pos[p] = 0; base[p] = 0; }
  bool stopReq = false;
  unsigned long showRound = 0;

  while (!stopReq) {
    showRound++;
    Serial.print(F("  Round "));
    Serial.print(showRound);
    Serial.println(F(" begins."));
    uint16_t idx[NUM_MOTORS];
    unsigned long stillSince[NUM_MOTORS];
    unsigned long t0 = millis();
    for (uint8_t p = 0; p < NUM_MOTORS; p++) { idx[p] = SHOW_FIRST[p]; stillSince[p] = t0; }
    uint8_t nextSection = 0;
    for (;;) {
      if (Serial.available()) {
        stopReq = true;
        Serial.println(F("  Stopping: letting the moves under way finish."));
        swallowLine(false);
        break;
      }
      unsigned long now = millis();
      unsigned long cs = (now - t0) / 10UL;
      if (nextSection < 12 && cs >= SECTION_CS[nextSection]) {
        char name[32];
        strcpy_P(name, SECTION_NAMES[nextSection]);
        Serial.print(F("    Section "));
        Serial.print(nextSection + 1);
        Serial.print(F(": "));
        Serial.println(name);
        nextSection++;
      }
      bool left = false;
      for (uint8_t p = 0; p < NUM_MOTORS; p++) {
        uint8_t c = chanOfPrism[p];
        if (motor[c].active) { stillSince[p] = now; left = true; continue; }
        if (idx[p] >= SHOW_FIRST[p + 1]) continue;
        left = true;
        if (now - stillSince[p] < SHOW_GAP_MS) continue;
        uint16_t st = pgm_read_word(&SHOW[idx[p]].startCs);
        if (cs < st) continue;
        long deg = (int16_t)pgm_read_word(&SHOW[idx[p]].deg);
        unsigned int tk = pgm_read_word(&SHOW[idx[p]].tk);
        long target = degToSteps(base[p] + deg);
        long steps = target - pos[p];
        pos[p] = target;
        idx[p]++;
        if (steps != 0) showLaunch(c, steps, tk);
      }
      if (!left) break;
    }
    if (stopReq) break;
    // Round over: every prism ends on a face. Carry the angle into the next
    // round and keep the numbers within one turn.
    for (uint8_t p = 0; p < NUM_MOTORS; p++) {
      long last = (int16_t)pgm_read_word(&SHOW[SHOW_FIRST[p + 1] - 1].deg);
      base[p] += last;
      while (base[p] >= 360) { base[p] -= 360; pos[p] -= 3200L; }
      while (base[p] < 0)    { base[p] += 360; pos[p] += 3200L; }
    }
    Serial.print(F("  Round "));
    Serial.print(showRound);
    Serial.println(F(" finished. Next round in 5 seconds."));
    unsigned long tp = millis();
    while (millis() - tp < SHOW_ROUND_PAUSE_MS) {
      if (Serial.available()) { stopReq = true; swallowLine(false); break; }
    }
  }

  bool square = showWaitAll();
  if (square) {
    // Each prism turns on clockwise to its next face (faces at 0, 1067 and 2133).
    bool any = false;
    for (uint8_t p = 0; p < NUM_MOTORS; p++) {
      long m = pos[p] % 3200L;
      if (m < 0) m += 3200L;
      long next = (m == 0) ? 0 : (m <= 1067) ? 1067 : (m <= 2133) ? 2133 : 3200;
      long steps = next - m;
      if (steps > 0) { showLaunch(chanOfPrism[p], steps, SHOW_TK); any = true; }
      pos[p] += steps;
    }
    if (any) {
      Serial.println(F("  Turning prisms on to their next faces."));
      square = showWaitAll();
    }
  }
  for (uint8_t c = 0; c < NUM_MOTORS; c++) motor[c].cruise = 0;
  cli();
  moveRamp = rampUpTable; moveRampSteps = rampSteps;
  sei();
  if (square) Serial.println(F("  Show stopped. Every prism is square on a face."));
  else Serial.println(F("  Show halted. Prisms are at angles: square them by hand with 24 V off."));
  Serial.println();
}

// === SERIAL INPUT ===
char inBuf[48];
uint8_t inLen = 0;

// === HALL SENSOR (v25) ===
// One NJK-5002C on prism 7, signal on Arduino pin 8, built-in pull-up on.
// The sensor pulls the pin LOW while the magnet is in front of it.
const uint8_t HALL_PIN = 8;
bool hallMagnet() { return digitalRead(HALL_PIN) == LOW; }

// A change counts only if it is still there 1 ms later (long wire beside motors).
bool hallChanged(bool &last) {
  bool v = hallMagnet();
  if (v == last) return false;
  delayMicroseconds(1000);
  if (hallMagnet() != v) return false;
  last = v;
  return true;
}

// Prints an angle given in microsteps as degrees with one decimal (3200 = 360).
void printDeg(long steps) {
  long tenths = (steps * 9L) / 8L;           // steps x 0.1125 degrees x 10
  Serial.print(tenths / 10);
  Serial.print('.');
  Serial.print(tenths % 10);
  Serial.print(F(" deg"));
}

void hallWatch() {
  Serial.println(F("  Watching the Hall sensor on Arduino pin 8. Enter on its own stops."));
  bool last = hallMagnet();
  Serial.println(last ? F("  Right now: MAGNET in front of the sensor")
                      : F("  Right now: clear, no magnet"));
  unsigned long changes = 0;
  while (true) {
    if (Serial.available()) { swallowLine(false); break; }
    if (hallChanged(last)) {
      changes++;
      Serial.println(last ? F("  MAGNET arrived") : F("  clear"));
    }
  }
  Serial.print(F("  Stopped watching. Changes seen: "));
  Serial.println(changes);
  Serial.println();
}

// Full clockwise turns of one prism, reporting where the magnet arrives and
// leaves, measured from where the prism started.
void hallTurn(int p, int turns) {
  if (refuseWhileOff()) return;
  int ch = chanOfPrism[p - 1];
  Serial.print(F("  Prism "));
  Serial.print(p);
  Serial.print(F(" (driver channel "));
  Serial.print(ch + 1);
  Serial.print(F(") turns "));
  Serial.print(turns);
  Serial.print(turns == 1 ? F(" full turn") : F(" full turns"));
  Serial.print(F(" clockwise at "));
  printRpm();
  Serial.println(F(". Enter on its own stops it."));
  bool last = hallMagnet();
  if (last) Serial.println(F("  The magnet is already in front of the sensor at the start."));
  int hits = 0;
  for (int t = 1; t <= turns; t++) {
    beginOp(ch, -STEPS_360, false);
    launchMotor(ch, CW, STEPS_360, PROFILE_FULL);
    bool stopped = false;
    while (motor[ch].active) {
      if (!stopped && Serial.available()) { abortReq = true; stopped = true; swallowLine(false); }
      if (hallChanged(last)) {
        cli(); long at = motor[ch].currentStep; sei();
        Serial.print(F("  turn "));
        Serial.print(t);
        Serial.print(last ? F(": magnet ARRIVES at ") : F(": magnet leaves at "));
        printDeg(at);
        Serial.println();
        if (last) hits++;
      }
    }
    cli(); long done = motor[ch].currentStep; sei();
    abortReq = false;
    offSteps = -done;
    if (stopped) { reportStop(); return; }
    offCh = -1;
    if (t < turns && pauseStopped(1000)) {
      Serial.println(F("  Stopped between turns. The prism is square."));
      Serial.println();
      return;
    }
  }
  Serial.print(F("  Done. Magnet arrivals counted: "));
  Serial.print(hits);
  Serial.print(F(" in "));
  Serial.print(turns);
  Serial.println(turns == 1 ? F(" turn.") : F(" turns."));
  if (hits == 0) Serial.println(F("  No magnet seen: check the sensor light, the gap, and the magnet's other face."));
  Serial.println();
}

// === CLOSED LOOP (v26) ===
// Which Arduino pin carries each prism's Hall sensor; 0 = no sensor fitted.
// Only pins listed here are touched. Prism 7 (driver channel 8) is on pin 8.
const uint8_t HALL_PIN_OF_PRISM[NUM_MOTORS] = {0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0};
#define HALL_ADDR   32       // EEPROM: 4 bytes per prism, 32..79
#define HALL_VALID  0xA5
#define EDGE_ENTER  0        // magnet zone begins (turning clockwise)
#define EDGE_EXIT   1        // magnet zone ends
#define HALL_WIN    267L     // 30 degrees either side of where the edge is expected

bool calValid[NUM_MOTORS];
uint8_t calEdge[NUM_MOTORS];
long calOff[NUM_MOTORS];     // microsteps clockwise from HOME to the edge
bool autoPending = false;

void loadCal() {
  for (uint8_t p = 0; p < NUM_MOTORS; p++) {
    int a = HALL_ADDR + 4 * p;
    calEdge[p] = EEPROM.read(a + 1);
    calOff[p] = (long)EEPROM.read(a + 2) | ((long)EEPROM.read(a + 3) << 8);
    calValid[p] = HALL_PIN_OF_PRISM[p] != 0 && EEPROM.read(a) == HALL_VALID &&
                  calEdge[p] <= EDGE_EXIT && calOff[p] > 0 && calOff[p] < STEPS_360;
  }
}

void saveCal(uint8_t p) {
  int a = HALL_ADDR + 4 * p;
  EEPROM.update(a, calValid[p] ? HALL_VALID : 0xFF);
  EEPROM.update(a + 1, calEdge[p]);
  EEPROM.update(a + 2, (uint8_t)(calOff[p] & 0xFF));
  EEPROM.update(a + 3, (uint8_t)((calOff[p] >> 8) & 0xFF));
}

bool magnetAt(uint8_t p) { return digitalRead(HALL_PIN_OF_PRISM[p]) == LOW; }

// 1 = magnet arrived, 2 = magnet left, 0 = no change. A change counts only if
// it is still there 1 ms later.
int8_t edgeSeen(uint8_t p, bool &last) {
  bool v = magnetAt(p);
  if (v == last) return 0;
  delayMicroseconds(1000);
  if (magnetAt(p) != v) return 0;
  last = v;
  return v ? 1 : 2;
}

long stepsNow(int ch) { cli(); long s = motor[ch].currentStep; sei(); return s; }

// How far an edge at o sits from both ends of a turn's steady stretch.
long edgeMargin(long o) {
  long a = o, b = STEPS_360 - rampSteps - o;
  return (a < b) ? a : b;
}

void printCal(uint8_t p) {
  Serial.print(F("  Prism "));
  Serial.print(p + 1);
  if (!calValid[p]) { Serial.println(F(": not calibrated")); return; }
  Serial.print(calEdge[p] == EDGE_ENTER ? F(": uses where the magnet ARRIVES, ")
                                        : F(": uses where the magnet LEAVES, "));
  printDeg(calOff[p]);
  Serial.println(F(" clockwise from home"));
}

// One full clockwise turn from HOME (the present position), recording both
// edges, then the better one is saved.
bool calibrate(uint8_t p) {
  if (HALL_PIN_OF_PRISM[p] == 0) {
    Serial.println(F("  That prism has no Hall sensor listed in this program. Nothing moved."));
    Serial.println();
    return false;
  }
  refuseWhileOff();
  int ch = chanOfPrism[p];
  Serial.print(F("  Calibrating prism "));
  Serial.print(p + 1);
  Serial.println(F(". Its position NOW is saved as HOME."));
  Serial.print(F("  One full clockwise turn at "));
  printRpm();
  Serial.println(F(". Enter on its own stops it (nothing is saved)."));
  bool last = magnetAt(p);
  long enterAt = -1, exitAt = -1;
  beginOp(ch, -STEPS_360, false);
  launchMotor(ch, CW, STEPS_360, PROFILE_FULL);
  bool stopped = false;
  while (motor[ch].active) {
    if (!stopped && Serial.available()) { abortReq = true; stopped = true; swallowLine(false); }
    int8_t e = edgeSeen(p, last);
    if (e == 1 && enterAt < 0) enterAt = stepsNow(ch);
    if (e == 2 && exitAt < 0)  exitAt = stepsNow(ch);
  }
  long done = stepsNow(ch);
  abortReq = false;
  offSteps = -done;
  if (stopped) { reportStop(); Serial.println(F("  Calibration NOT saved.")); Serial.println(); return false; }
  offCh = -1;
  if (enterAt > 0) { Serial.print(F("  Magnet arrives at ")); printDeg(enterAt); Serial.println(); }
  if (exitAt > 0)  { Serial.print(F("  Magnet leaves at "));  printDeg(exitAt);  Serial.println(); }
  long best = -1; uint8_t type = EDGE_ENTER;
  if (enterAt > 0) { best = enterAt; type = EDGE_ENTER; }
  if (exitAt > 0 && (best < 0 || edgeMargin(exitAt) > edgeMargin(best))) { best = exitAt; type = EDGE_EXIT; }
  if (best < 0) {
    Serial.println(F("  The sensor saw no magnet in a full turn. Calibration NOT saved."));
    Serial.println(F("  Check the sensor light, the gap, and that 24 V is on."));
    Serial.println();
    return false;
  }
  calValid[p] = true; calEdge[p] = type; calOff[p] = best;
  saveCal(p);
  Serial.println(F("  SAVED permanently:"));
  printCal(p);
  if (edgeMargin(best) < 40) {
    Serial.println(F("  WARNING: that edge sits close to the start or end of the turn, so a"));
    Serial.println(F("  correction may land a turn late. Moving the magnet 20 degrees would help."));
  }
  Serial.println();
  return true;
}

// One clockwise turn of prism p in the closed loop. found: home is known.
// carry: steps to add to this turn to land on home. Returns false if stopped.
bool autoTurn(uint8_t p, bool &found, long &carry, unsigned long &turnNo) {
  int ch = chanOfPrism[p];
  long off = calOff[p];
  int8_t want = (calEdge[p] == EDGE_ENTER) ? 1 : 2;
  long target = found ? (STEPS_360 + carry) : (STEPS_360 + STEPS_360 / 4);
  long expect = off + carry;
  long winLo = found ? expect - HALL_WIN : 1;
  long winHi = found ? expect + HALL_WIN : target;
  bool last = magnetAt(p);
  long edgeAt = -1;
  beginOp(ch, -target, false);
  launchMotor(ch, CW, target, PROFILE_FULL);
  bool stopped = false;
  while (motor[ch].active) {
    if (!stopped && Serial.available()) { abortReq = true; stopped = true; swallowLine(false); }
    if (edgeAt < 0 && !stopped) {
      if (edgeSeen(p, last) == want) {
        long s = stepsNow(ch);
        if (s >= winLo && s <= winHi) {
          edgeAt = s;
          long nt = s + (STEPS_360 - off);
          // Only move the end while the run-down has not begun, so the
          // prism never speeds back up.
          if (target - s > rampSteps && nt - s > rampSteps) {
            cli(); motor[ch].targetSteps = nt; sei();
          }
        }
      }
    }
  }
  long done = stepsNow(ch);
  abortReq = false;
  offSteps = -done;
  offCh = -1;                       // f and b do not apply to a closed-loop turn
  if (stopped) {
    Serial.println();
    Serial.print(F("  STOPPED. Prism "));
    Serial.print(p + 1);
    Serial.println(F(" stopped part-way through its turn."));
    Serial.println(F("  Type  auto  to bring it back to home (it finds its magnet)."));
    Serial.println();
    return false;
  }
  turnNo++;
  Serial.print(F("  Prism "));
  Serial.print(p + 1);
  Serial.print(F(", turn "));
  Serial.print(turnNo);
  Serial.print(F(": "));
  if (edgeAt < 0) {
    carry = 0;
    if (!found) {
      Serial.println(F("no magnet in 1.25 turns. The closed loop has STOPPED."));
      Serial.println(F("  Is 24 V on? Turn it on, then type  auto  or press the reset button."));
      Serial.println();
      return false;
    } else {
      found = false;
      Serial.println(F("magnet NOT where expected. The next turn searches for it."));
    }
    return true;
  }
  long endPos = (off + (done - edgeAt)) % STEPS_360;      // where it stopped, from home
  if (endPos > STEPS_360 / 2) endPos -= STEPS_360;
  carry = -endPos;
  if (!found) {
    found = true;
    Serial.print(F("magnet found, "));
    Serial.println(endPos == 0 ? F("landed on HOME.") : F("stopped short of home; the next turn corrects it."));
    return true;
  }
  long d = edgeAt - expect;                                // + = prism was behind
  if (d == 0) Serial.print(F("on home exactly, no correction"));
  else {
    Serial.print(F("corrected "));
    Serial.print(d > 0 ? d : -d);
    Serial.print(d == 1 || d == -1 ? F(" step (") : F(" steps ("));
    printDeg(d > 0 ? d : -d);
    Serial.print(d > 0 ? F(") the prism was BEHIND") : F(") the prism was AHEAD"));
  }
  if (endPos != 0) Serial.print(F("; landed off home, fixed next turn"));
  Serial.println();
  return true;
}

void autoLoop() {
  int n = 0;
  for (uint8_t p = 0; p < NUM_MOTORS; p++) if (calValid[p]) n++;
  if (n == 0) {
    Serial.println(F("  No prism is calibrated yet. Square the prism on HOME, then  cal 7."));
    Serial.println();
    return;
  }
  refuseWhileOff();
  Serial.println(F("  CLOSED LOOP: each calibrated prism turns once clockwise, rests 2 seconds,"));
  Serial.println(F("  and repeats, correcting itself on its magnet. Send anything to stop."));
  for (uint8_t p = 0; p < NUM_MOTORS; p++) if (calValid[p]) printCal(p);
  bool found[NUM_MOTORS];
  long carry[NUM_MOTORS];
  unsigned long turns[NUM_MOTORS];
  for (uint8_t p = 0; p < NUM_MOTORS; p++) { found[p] = false; carry[p] = 0; turns[p] = 0; }
  while (true) {
    for (uint8_t p = 0; p < NUM_MOTORS; p++) {
      if (!calValid[p]) continue;
      if (!autoTurn(p, found[p], carry[p], turns[p])) return;
      if (pauseStopped(2000)) {
        Serial.println(F("  Closed loop stopped between turns."));
        Serial.println();
        return;
      }
    }
  }
}

// If line s is the word w, alone or followed by a space, returns what
// follows it; otherwise NULL. s is already lower case.
char *cmdWord(char *s, const char *w) {
  size_t n = strlen(w);
  if (strncmp(s, w, n) != 0) return NULL;
  if (s[n] != '\0' && s[n] != ' ') return NULL;
  return s + n;
}

// True if q is digits only, with an optional leading minus sign.
bool numOnly(const char *q) {
  if (*q == '-') q++;
  if (*q < '0' || *q > '9') return false;
  while (*q >= '0' && *q <= '9') q++;
  return *q == '\0';
}

unsigned int pendingTk = 0;          // a faster speed waiting for "yes"

void printSpeed() {
  Serial.print(F("  Cruise speed for every move: "));
  printRpm();
  Serial.print(F("  (tick count "));
  Serial.print(cruiseTk);
  Serial.println(F(")"));
  Serial.print(F("  Run-up and run-down, eased: "));
  printRamp();
  Serial.println();
  Serial.println();
}

// Prism number from text such as " 7"; 0 if missing or out of range.
int prismArg(char *q) {
  while (*q == ' ') q++;
  int v = atoi(q);
  return (v >= 1 && v <= NUM_MOTORS) ? v : 0;
}

void handleLine(char *s) {
  while (*s == ' ') s++;          // trim leading spaces
  if (*s == '\0') return;
  for (char *q = s; *q; q++) if (*q >= 'A' && *q <= 'Z') *q += 32;   // lower case
  for (char *q = s + strlen(s); q > s && q[-1] == ' '; ) *--q = '\0'; // trailing spaces

  // A faster speed waits for "yes" on the next line; anything else cancels it.
  if (pendingTk) {
    unsigned int tk = pendingTk;
    pendingTk = 0;
    if (strcmp(s, "yes") == 0) {
      cruiseTk = tk;
      buildRampTables();
      printSpeed();
      return;
    }
    Serial.println(F("  Speed change cancelled; the speed is unchanged."));
  }

  // A turn is waiting for "which prism was that?": a number is the answer.
  if (askCh >= 0) {
    if (s[0] == 'x' || s[0] == 'X') {
      askCh = -1;
      Serial.println(F("  Left as it was. Nothing changed."));
      Serial.println();
      return;
    }
    if (s[0] >= '0' && s[0] <= '9') {
      if (takeAnswer(s)) printMapping();
      return;
    }
    // f, b, p and ? leave the question waiting; any other command drops it.
    char k = s[0] | 0x20;
    if (k != 'f' && k != 'b' && k != 'p' && s[0] != '?') askCh = -1;
  }

  if (s[0] == '?') { printHelp(); return; }

  // closed loop:  cal 7,  uncal 7,  auto
  if (cmdWord(s, "uncal")) {
    int p = prismArg(s + 5);
    if (!p) { Serial.println(F("  uncal 7 erases prism 7's calibration.")); Serial.println(); return; }
    calValid[p - 1] = false;
    saveCal(p - 1);
    Serial.print(F("  Prism ")); Serial.print(p); Serial.println(F("'s calibration is erased."));
    Serial.println();
    return;
  }
  if (cmdWord(s, "cal")) {
    int p = prismArg(s + 3);
    if (!p) { Serial.println(F("  cal 7 calibrates prism 7. Nothing moved.")); Serial.println(); return; }
    if (calibrate(p - 1)) autoLoop();
    return;
  }
  if (strcmp(s, "auto") == 0) { autoLoop(); return; }

  // Hall sensor:  h  watch it,  h 7  one turn of prism 7,  h 7 3  three turns
  if ((s[0] == 'h' || s[0] == 'H') && (s[1] == '\0' || s[1] == ' ')) {
    char *q = s + 1;
    while (*q == ' ') q++;
    if (*q == '\0') { hallWatch(); return; }
    int p = atoi(q);
    while (*q >= '0' && *q <= '9') q++;
    while (*q == ' ') q++;
    int turns = (*q == '\0') ? 1 : atoi(q);
    if (p < 1 || p > NUM_MOTORS || turns < 1 || turns > 5) {
      Serial.println(F("  h 7 turns prism 7 once; h 7 3 turns it 3 times (1 to 5). Nothing moved."));
      Serial.println();
      return;
    }
    hallTurn(p, turns);
    return;
  }
  if (strcmp(s, "tables") == 0) { printCorrectedTables(); return; }
  if (strcmp(s, "p") == 0) { printMapping(); return; }
  if (strcmp(s, "n") == 0) { if (!refuseWhileOff()) nudgeAll(); return; }
  if (strcmp(s, "a") == 0) { if (!refuseWhileOff()) sweepAll(); return; }
  if (strcmp(s, "f") == 0) { resumePartial(true); return; }
  if (strcmp(s, "b") == 0) { resumePartial(false); return; }

  // "reset" puts the map back to straight 1 to 12 (checked before r, the full turn)
  // waterfall:  w 12 1 0.2  clockwise,  w- 12 1 0.2  counterclockwise
  if (cmdWord(s, "w") || cmdWord(s, "w-")) {
    if (s[1] == '-') waterfall(s + 2, CCW);
    else waterfall(s + 1, CW);
    return;
  }

  // several prisms together:  g 1 2  clockwise,  g- 1 2  counterclockwise
  if (cmdWord(s, "g") || cmdWord(s, "g-")) {
    if (s[1] == '-') groupTurn(s + 2, CCW);
    else groupTurn(s + 1, CW);
    return;
  }

  // run-up time:  ramp  shows it,  ramp 2  or  ramp 1.5  sets it (checked before r)
  if (cmdWord(s, "ramp")) {
    char *q = s + 4;
    while (*q == ' ') q++;
    if (*q != '\0') {
      long tenths = 0;
      bool frac = false, ok = true;
      for (; *q && *q != ' '; q++) {
        if (*q == '.' && !frac) { frac = true; continue; }
        if (*q < '0' || *q > '9') { ok = false; break; }
        if (!frac) tenths = tenths * 10 + (*q - '0') * 10;
        else { tenths += (*q - '0'); break; }
      }
      if (!ok || tenths < 1 || tenths > 600) {
        Serial.println(F("  A run-up time from 0.1 to 60 seconds, please. Nothing changed."));
        Serial.println();
        return;
      }
      rampTenths = (unsigned int)tenths;
      buildRampTables();
    }
    Serial.print(F("  Run-up and run-down, eased: "));
    printRamp();
    Serial.println();
    Serial.println();
    return;
  }

  // cruise speed:  rpm  shows it,  rpm 5  or  rpm 2.5  sets it (checked before r)
  if (cmdWord(s, "rpm")) {
    char *q = s + 3;
    while (*q == ' ') q++;
    if (*q != '\0') {
      long tenths = 0;
      bool frac = false, ok = true;
      for (; *q && *q != ' '; q++) {
        if (*q == '.' && !frac) { frac = true; continue; }
        if (*q < '0' || *q > '9') { ok = false; break; }
        if (!frac) tenths = tenths * 10 + (*q - '0') * 10;
        else { tenths += (*q - '0'); break; }
      }
      // tick count = 375 / RPM, to the nearest tick
      long tk = (ok && tenths > 0) ? (3750L + tenths / 2) / tenths : 0;
      if (tk < 1 || tk >= RAMP_START_TK) {
        Serial.println(F("  That speed is outside what this engine can step. Nothing changed."));
        Serial.println();
        return;
      }
      if (tk < cruiseTk) {
        pendingTk = (unsigned int)tk;
        Serial.print(F("  That is FASTER than now. Speed asked for: "));
        Serial.print(375.0 / tk, 2);
        Serial.println(F(" RPM."));
        Serial.println(F("  Type  yes  to use it. Anything else cancels."));
        Serial.println();
        return;
      }
      cruiseTk = (unsigned int)tk;
      buildRampTables();
    }
    printSpeed();
    return;
  }

  if (strcmp(s, "reset") == 0) {
    Serial.println(F("  The prism map is locked. Nothing changed."));
    Serial.println();
    return;
  }

  // the total show (checked before s, the face sequence)
  if (strcmp(s, "show") == 0) { runShow(); return; }

  // looping face sequence
  if (strcmp(s, "s") == 0 || strcmp(s, "s-") == 0) {
    if (refuseWhileOff()) return;
    uint8_t d = (s[1] == '-') ? CCW : CW;
    if (d != seqDir) {                 // a new direction starts a fresh round
      seqDir = d;
      seqNext = 0;
      for (uint8_t i = 0; i < NUM_MOTORS; i++) seqFace[i] = 0;
    }
    seqLoop();
    return;
  }

  // full 360 degree turn:  r  (every channel in turn),  r3  or  r-3
  if (s[0] == 'r' && (s[1] == '\0' || numOnly(s + 1))) {
    if (refuseWhileOff()) return;
    if (s[1] == '\0') { fullTurnAll(); return; }
    int v = atoi(s + 1);
    uint8_t dir = (v < 0) ? CCW : CW;
    int ch = (v < 0) ? -v : v;
    if (ch < 1 || ch > NUM_MOTORS) {
      Serial.println(F("  Prism numbers run from 1 to 12, so r1 through r12."));
      Serial.println();
      return;
    }
    Serial.print(F("  Turning prism "));
    Serial.print(ch);
    Serial.println(F(" one full turn. Enter on its own stops it."));
    if (fullTurnOne(chanOfPrism[ch - 1], dir)) {
      Serial.println(F("  Done. It is back on the face it started on."));
      Serial.println();
    }
    return;
  }

  // full face change:  t3  or  t-3
  if (s[0] == 't' && numOnly(s + 1)) {
    int v = atoi(s + 1);
    uint8_t dir = (v < 0) ? CCW : CW;
    int ch = (v < 0) ? -v : v;
    if (ch < 1 || ch > NUM_MOTORS) {
      Serial.println(F("  Prism numbers run from 1 to 12, so t1 through t12."));
      Serial.println();
      return;
    }
    if (refuseWhileOff()) return;
    faceTurn(chanOfPrism[ch - 1], dir);
    return;
  }

  // nudge: a bare number, optionally negative
  if (numOnly(s)) {
    int v = atoi(s);
    int ch = (v < 0) ? -v : v;
    if (ch < 1 || ch > NUM_MOTORS) {
      Serial.println(F("  Prism numbers run from 1 to 12."));
      Serial.println();
      return;
    }
    if (refuseWhileOff()) return;
    identifyTurn(ch - 1, (v < 0) ? CCW : CW);   // ch is a prism number here
    return;
  }

  Serial.println(F("  Not a command I know. Type ? for the list."));
  Serial.println();
}

// === SETUP ===
void setup() {
  Serial.begin(115200);
  while (!Serial) { ; }

  DDRC |= (1 << 2) | (1 << 1) | (1 << 0);
  DDRD |= (1 << 7);
  DDRG |= (1 << 2) | (1 << 1) | (1 << 0);
  DDRL |= (1 << 7) | (1 << 6) | (1 << 5) | (1 << 4) | (1 << 3);

  PORTC &= ~((1 << 2) | (1 << 1) | (1 << 0));
  PORTD &= ~(1 << 7);
  PORTG &= ~((1 << 2) | (1 << 1) | (1 << 0));
  PORTL &= ~((1 << 7) | (1 << 6) | (1 << 5) | (1 << 4) | (1 << 3));

  for (int i = 0; i < NUM_MOTORS; i++) {
    pinMode(chDirPin[i], OUTPUT);
    digitalWrite(chDirPin[i], LOW);
    motor[i].active = false;
  }

  pinMode(HALL_PIN, INPUT_PULLUP);   // v25: the one Hall sensor fitted so far

  for (uint8_t p = 0; p < NUM_MOTORS; p++)
    if (HALL_PIN_OF_PRISM[p]) pinMode(HALL_PIN_OF_PRISM[p], INPUT_PULLUP);
  loadCal();

  bool mapFound = loadMap();

  buildRampTables();

  cli();
  TCCR1A = 0;
  TCCR1B = (1 << WGM12) | (1 << CS11);
  OCR1A = 99;
  TIMSK1 = (1 << OCIE1A);
  sei();

  Serial.println();
  Serial.println(F("============================================================"));
  Serial.println(F("  TrivisionHWTest v28 — PRISM MAP LOCKED"));
  Serial.println(F("  Every number is a prism counted from the left. The map"));
  Serial.println(F("  is fixed in the program and no command can change it."));
  Serial.println(F("============================================================"));
  Serial.print(F("  Every move cruises at "));
  printRpm();
  Serial.println(F(" (the rpm command changes it). Only calibrated prisms"));
  Serial.println(F("  move without a command. Enter on its own stops a move."));
  Serial.println(mapFound ? F("  The board's permanent memory holds the same locked map.")
                          : F("  The board's permanent memory differed and was rewritten to the locked map."));
  Serial.println();
  Serial.println(F("  BEFORE YOU START — set the current dials."));
  Serial.println(F("  Unplug that motor, put 24V on, and measure DC volts"));
  Serial.println(F("  between a ground terminal and the dial's SINGLE leg, the"));
  Serial.println(F("  one pointing toward the green screw terminal. Aim for"));
  Serial.println(F("  1.00 volt, which is about 1.3 amps per phase."));
  Serial.println(F("  The dial's plastic body and slot are connected to nothing,"));
  Serial.println(F("  so touching those reads zero however right everything else"));
  Serial.println(F("  is. The little coloured lights are fed from the Arduino,"));
  Serial.println(F("  not from 24V, so they do NOT prove the motor supply is on."));
  printHelp();
  for (uint8_t p = 0; p < NUM_MOTORS; p++) if (calValid[p]) autoPending = true;
}

// === MAIN LOOP — waits for you; only calibrated prisms start on their own ===
void loop() {
  if (autoPending) {
    autoPending = false;
    Serial.println(F("  A prism is calibrated: the closed loop starts in 5 seconds."));
    Serial.println(F("  Send anything to cancel."));
    if (pauseStopped(5000)) {
      Serial.println(F("  Cancelled. Nothing moved. Type  auto  to start it."));
      Serial.println();
    } else {
      autoLoop();
    }
  }
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      // "Both NL & CR" sends a newline straight after the carriage return.
      // Take it now, with its command; left waiting, it would stop the move
      // the command starts. A later newline is still a stop request.
      if (c == '\r') {
        delay(2);
        if (Serial.peek() == '\n') Serial.read();
      }
      if (inLen > 0) {
        inBuf[inLen] = '\0';
        handleLine(inBuf);
        inLen = 0;
      }
    } else if (inLen < sizeof(inBuf) - 1) {
      inBuf[inLen++] = c;
    }
  }
}
