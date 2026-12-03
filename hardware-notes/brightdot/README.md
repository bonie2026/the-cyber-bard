# Re-driving a Bright-Tech BrightDot flip-dot sign

Notes from getting a reclaimed Bright-Tech Developments flip-dot sign (BD20/14, controller 2716PAC, driver 2719PAB) to show text again without its original host system. There is very little about these signs online; I hope this adds one more footprint to the [prior work](#prior-work-the-footsteps-this-builds-on) below.

> Measured on my own sign. Check yours with a multimeter before connecting anything.

## In this folder

| File | What's in it |
|---|---|
| [sign-specs.md](sign-specs.md) | Everything known about the sign: model, boards, power, RS485, DIP switch, fonts, photos |
| [modification-options.md](modification-options.md) | Three ways to drive it: keep the controller (RS485), drive the 2719PAB boards directly, or build a custom driver |
| `pico_brightdot_test/` *(to add)* | Minimal test sketch |

## What worked (2 Dec 2026)

| Setting | Value |
|---|---|
| Sign power | 24 V |
| Interface | RS485 into the sign's original controller |
| Driver board | Raspberry Pi Pico-based RS485 board (*Workplace Anxiety V0-Eth-LED-DMX*), lent by the HatchLab |
| Sign address | `1` (DIP switch 1 ON) |
| Baud rate | 9600 |
| Font | `0xA7`: about 5 characters fit ("HELLO"), on the top rows only |

## 4-pin data plug (as measured)

| Pin | Wire | Signal |
|---|---|---|
| 1 | black | RS485 **B** |
| 2 | bare | shield (not used) |
| 3 | white | **GND**: needed, the sign won't respond without a common ground |
| 4 | red | RS485 **A** |

## Lessons

- **Power is not control.** The sign powered up long before it could be controlled.
- **Check the address first.** The controller only answers to its DIP-switch address.
- **Check every solder joint on the RS485 side.** The last fault was a mis-soldered B wire.
- **Get the schematic and trace every line.** Asking the board's designer for the schematic, then checking each pad-to-pin connection with a multimeter, is what finally found the fault. The full process: [flipdot-voice/research-process.md](../../flipdot-voice/research-process.md).
- **USB troubleshooting (Nov 2026):** the computer saw a USB device but the Arduino IDE showed no port; a new cable and the Earle Philhower RP2040 core did not fix it at the time.

## Code *(to add)*

`pico_brightdot_test/`: minimal sketch that sends one line of text to address 1.

## Prior work: the footsteps this builds on

Very few people have documented these signs. These are the projects that made this one possible; please visit and credit them.

### Bright-Tech signs specifically

- **[robjen / Bright-Tech-Flip-Dot](https://github.com/robjen/Bright-Tech-Flip-Dot)** · [wiki](https://github.com/robjen/Bright-Tech-Flip-Dot/wiki)
  Reverse-engineers the protocol of old Bright-Tech flip-dot displays by trial and error, from a pair bought on eBay and later an original controller. **The main public source for these signs, and where to start.**
- **[Matt's Code: flip-dot posts](https://mattscode.com/category/flip-dot/)**
  The starting point robjen credits: the first posts look at the messages sent to the sign; later ones build custom driver electronics and run Tetris on the dots ([FlipDotTetris](https://github.com/MattsGitCode/FlipDotTetris)).

### Other flip-dot displays

- **[mcer12 / Flippity210](https://github.com/mcer12/Flippity210)**: open control board and Adafruit-GFX library for BUSE BS210/BS110 bus displays, controlled over I2C like an OLED.
- **[RobsyRocket / Flip-The-Dot](https://github.com/RobsyRocket/Flip-The-Dot)**: wiring and code for driving a 1995 Lawo 28×13 bus display from a microcontroller.
- **[RobsyRocket / Lawo-28x16-Flip-Dot-Matrix-with-LED](https://github.com/RobsyRocket/Lawo-28x16-Flip-Dot-Matrix-with-LED)**: wiring diagram and documentation for a Lawo 28×16 matrix with LED backlighting (FP2800A drivers).
- **[Flipdot Bad Apple (2026)](https://codeberg.org/generallyokay/pages/src/branch/main/flipdot-bad-apple-2026.md)** and **[Damow.net: Fun with flip-dot displays](https://damow.net/fun-with-flip-dot-displays/)**: write-ups of driving flip-dots for animation.

> **Name clash:** [Velleman / K2400-BrightDot-Clock](https://github.com/Velleman/K2400-BrightDot-Clock) is firmware for Velleman's *BrightDot* clock kit, a different product from Bright-Tech Developments' signs.

More flip-dot projects, articles and videos: [research §5](../../research/#5-technical-references).
