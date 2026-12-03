# Pico firmware

Sketches for the Raspberry Pi Pico on the HatchLab's *Workplace Anxiety* RS485 board, which drives the Bright-Tech BrightDot sign through its original controller.

| | |
|---|---|
| Board package | Arduino Mbed OS RP2040 |
| Pico → RS485 | `GP1` → MAX3485 `DI`, `GP2` → `DE`/`RE` |
| Sign | address `'1'`, 9600 baud 8N1, 20 × 14 dots |
| Message | `0x00 0x00 0x02`, address, length, command, data, two checksum bytes. Poll `0xE1`, text `0xE5`, show `0xE8` |

## [`brightdot_scatter/`](brightdot_scatter/)

The test and particle-attempt sketch. Commands arrive over USB serial, one per line:

| Command | What it does |
|---|---|
| `THELLO\|HI` | Show text (`\|` splits two lines) |
| `S0.42` | Scatter level 0.00–1.00 → a band of small dots (the particle attempt) |
| `W` / `X` | Sweep every font / section mode, drawing a diagonal to see which ones can be placed by row |
| `Z` / `Y` | Show `HELLO WORLD` in every font / mode, to find the narrowest font and any scrolling mode |
| `H` | Height test: `' \` - ~ . , _ :` in a row, to see where each character sits |
| `FA3`, `ME5`, `L7`, `B3` | Change the dot font, dot mode, second-line row and scatter band row |

For the particle attempt, `scatter_bridge.py` on the laptop forwarded the ultrasonic sensor's UDP readings as `S` commands. The controller only draws characters, so "dots" are small characters (`'`, `-`, `.`) placed at different heights in one band of the sign. A message can only hold so many sections, which caps the scatter at 24 dots.

The [web page plan](../../web-plan/) also uses this sketch, through the `T` command.
