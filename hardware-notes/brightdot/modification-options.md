# Three ways to drive a BrightDot sign

A reclaimed Bright-Tech sign can be brought back to life at three depths. This project uses **Option A**; B and C are documented as possible next steps, not as tested methods.

> Options B and C mean opening the sign and working on its electronics. They are *not tested* on this sign. Check every connection with a multimeter, and never go above the sign's rated **24 V**.

## At a glance

| | **A. Keep the original controller (RS485)** | **B. Remove the controller, drive the 2719PAB driver boards directly** | **C. Replace everything with a custom driver board** |
|---|---|---|---|
| Status in this project | ✅ Working (2 Dec 2026) | Not tried | Not tried |
| What you talk to | The 2716PAC controller, over RS485 | The original 2719PAB driver boards | Your own coil-driver circuit |
| What you send | Text + font code, to the DIP-switch address | Dot-level signals (which dot, which way) | Dot-level signals |
| Control over each dot | ❌ Limited to the controller's fonts and layout | ✅ Every dot | ✅ Every dot |
| Animation / graphics | ❌ Text only (as far as tested) | ✅ Possible | ✅ Possible |
| Speed of flips | Set by the controller | Set by you | Set by you |
| Risk to the sign | Low: nothing is opened or rewired | Medium: you must work out the driver boards' inputs and coil timing | High: the original electronics are bypassed |
| Hardware needed | Microcontroller + RS485 transceiver + common GND | Microcontroller + level shifting / buffering (to be confirmed) | Microcontroller + coil drivers (e.g. H-bridges or dedicated flip-dot driver chips) + PCB |
| Effort | Hours to days | Days to weeks: reverse-engineering | Weeks: design, build, debug |
| Reversible? | Yes | Yes, if the controller is kept | Hard |

## Option A — Keep the original controller, talk RS485 *(current method)*

The sign keeps all its original electronics. A Pico-based RS485 board sends messages to the controller, which draws the text.

- **Pros:** lowest risk; well documented by [robjen](https://github.com/robjen/Bright-Tech-Flip-Dot/wiki) and [Matt's Code](https://mattscode.com/category/flip-dot/); fast to get text on the sign.
- **Cons:** you only get what the controller offers: its fonts, its layout. On this sign font `0xA7` fits about 5 characters, on the top rows only.
- **Good for:** text, short words, poems shown in chunks (this project).
- **How:** see [README](README.md) and the [debugging log](../../flipdot-voice/research-process.md).

## Option B — Remove the controller, drive the 2719PAB driver boards directly

The 2716PAC controller is bypassed. A microcontroller sends signals straight to the 2719PAB driver boards, which already contain the circuitry that pulses each dot's coil.

- **Pros:** full control of every dot (graphics, animation, custom fonts, flip timing) while keeping the sign's own driver electronics.
- **Cons:** the driver boards' input signals are not documented here; they must be traced (ribbon cable pinout, logic levels, addressing scheme, pulse length).
- **To find out:**
  - [ ] Pinout of the ribbon/connector between controller and driver boards
  - [ ] Logic voltage of those signals
  - [ ] How rows/columns are selected, and set vs. reset direction
  - [ ] Safe coil pulse length (too long can overheat coils)
- **Good for:** animation and pixel-level work while keeping the original hardware.

## Option C — Replace everything with a custom driver board

All original electronics are removed except the dot panels. A new board drives each coil directly.

- **Pros:** complete freedom; independent of any undocumented Bright-Tech part.
- **Cons:** most work and highest risk; requires designing coil drivers and a PCB.
- **Reference projects:** [Matt's Code](https://mattscode.com/category/flip-dot/) (custom driver electronics for a Bright-Tech sign), [mcer12 / Flippity210](https://github.com/mcer12/Flippity210), [RobsyRocket / Flip-The-Dot](https://github.com/RobsyRocket/Flip-The-Dot), [Lawo 28×16 with FP2800A drivers](https://github.com/RobsyRocket/Lawo-28x16-Flip-Dot-Matrix-with-LED).
- **Good for:** a long-term, fully custom instrument.

## Choosing

- Want words on the sign this week → **A**.
- Want pictures and motion, and willing to reverse-engineer → **B**.
- Want to own the whole design → **C**.
