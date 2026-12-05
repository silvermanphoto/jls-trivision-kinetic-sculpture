# Prism map (LOCKED)

Recorded by Joel at the sculpture on 2026-12-04 with `TrivisionHWTest_v15`.
Do not change this map without Joel's say-so. A change means a new sketch
version, never an edit to an existing one.

Prisms are counted from the left. The driver channel is the position on the
shield: channel 1 has its step wire on terminal 35, channel 12 on terminal 46.

| Prism (from the left) | Driver channel | Step terminal | Direction terminal | How it was established |
|---|---|---|---|---|
| 1  | 1  | 35 | 18 | watched by Joel |
| 2  | 2  | 36 | 19 | watched by Joel |
| 3  | 3  | 37 | 20 | watched by Joel |
| 4  | 4  | 38 | 21 | watched by Joel |
| 5  | 6  | 40 | 23 | by elimination, not watched |
| 6  | 5  | 39 | 22 | watched by Joel |
| 7  | 8  | 42 | 25 | by elimination, not watched |
| 8  | 7  | 41 | 24 | watched by Joel |
| 9  | 9  | 43 | 26 | watched by Joel |
| 10 | 10 | 44 | 27 | watched by Joel |
| 11 | 11 | 45 | 28 | watched by Joel |
| 12 | 12 | 46 | 29 | watched by Joel |

No prism was marked as turning the other way.

Where the map lives:

- `LOCKED_MAP` in `TrivisionHWTest_v16` and later. No serial command changes it.
- The Mega's EEPROM, bytes 0 to 19, rewritten from `LOCKED_MAP` at every start
  if it ever differs.
- This file.

Pin tables for a choreography sketch, in prism order:

```
volatile uint8_t *stepPort[NUM_MOTORS] = {
    &PORTC, &PORTC, &PORTC, &PORTD, &PORTG, &PORTG,
    &PORTL, &PORTG, &PORTL, &PORTL, &PORTL, &PORTL
};
const uint8_t stepBit[NUM_MOTORS] = {2, 1, 0, 7, 1, 2, 7, 0, 6, 5, 4, 3};
const uint8_t dirPin[NUM_MOTORS] = {18, 19, 20, 21, 23, 22, 25, 24, 26, 27, 28, 29};
const uint8_t dirCCW[NUM_MOTORS] = {LOW, LOW, LOW, LOW, LOW, LOW, LOW, LOW, LOW, LOW, LOW, LOW};
```

The choreography sketches up to v7.16 still carry the straight tables.
