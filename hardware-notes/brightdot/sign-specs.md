# BrightDot sign: everything known so far

Everything gathered about this sign in one place. Items marked *(to check)* are not yet confirmed on this sign.

> Measured on my own sign. Check yours with a multimeter before connecting anything.

## Background

- Made by **Bright-Tech Developments** for buses, coaches and stations. The company closed around 2010; remaining units are serviced by Candella ([robjen wiki](https://github.com/robjen/Bright-Tech-Flip-Dot/wiki)).
- Bright-Tech made LED, flip-dot and hybrid **BrightDot** signs (a flip-dot with an LED under each dot).
- Not related to Velleman's *BrightDot* clock kit (see [README](README.md#prior-work-the-footsteps-this-builds-on)).

## This sign

| Item | Value |
|---|---|
| Model | BD20/14 |
| Controller | 2716PAC (with small onboard display) |
| Driver boards | 2719PAB |
| Dot matrix | *(to check: columns × rows)* |
| Number of panels | *(to check)* |
| LED backlight under dots | *(to check)* |
| Source | Reclaimed, bought on eBay |

## Power

| Item | Value |
|---|---|
| Supply | **24 V DC**, separate from the logic board. Do not exceed. |
| Current draw | *(to check: idle / while flipping)* |
| Lower voltages | robjen reports running a display at 19 V; 12 V untested |

## Communication

| Item | Value |
|---|---|
| Interface | RS485 (A, B + common GND) into the 2716PAC controller |
| Baud rate | 9600 |
| Address | Set by DIP switch; this sign = `1` (switch 1 ON) |
| DIP switch | 6 bits: bits 0–3 = address (0 not valid), bits 4–5 = power-up test modes ([robjen](https://github.com/robjen/Bright-Tech-Flip-Dot/wiki)) |
| Message format | *(to add: start bytes, address, font code, text, checksum — see robjen's "Bright Tech Protocol" page)* |

### 4-pin data plug (as measured)

| Pin | Wire | Signal |
|---|---|---|
| 1 | black | RS485 **B** |
| 2 | bare | shield (not used) |
| 3 | white | **GND**: needed |
| 4 | red | RS485 **A** |

The grey data cable also holds a dark green wire that is not connected at either end. None of the cable's wires carries power (measured: no voltage).

On the 2716PAC controller, the plug sits next to:

- **U26**, an 8-pin chip that is likely the controller's RS485 transceiver *(to check: part marking)*.
- **Philips P80C32UBAA**, the controller's main chip: an 80C32 (8051-family) microcontroller.

How the Pico RS485 board connects to this plug: [README § Pico board wiring](README.md#pico-board-wiring-as-wired).

## Fonts

| Code | Result on this sign |
|---|---|
| `0xA7` | About 5 characters ("HELLO"), top rows only |
| `0xA2` | 2 characters per line; full height, fills the sign top to bottom with no blank rows |
| (others) | (to test) |

## Photos

| | |
|---|---|
| ![](../../journey/images/process/process_11.jpg) | ![](../../journey/images/process/process_13.jpg) |
| Inside: controller and driver boards | Driver board close-up |

<!-- Add: front of sign, label/model plate, DIP switch, 4-pin plug, HELLO photo -->

## See also

- [Three ways to drive the sign](modification-options.md)
- [Debugging log](../../flipdot-voice/research-process.md)
