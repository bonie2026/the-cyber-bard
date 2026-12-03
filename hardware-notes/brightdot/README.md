# Re-driving a Bright-Tech BrightDot flip-dot sign

Notes from getting a reclaimed Bright-Tech Developments flip-dot sign (BD20/14, controller 2716PAC, driver 2719PAB) to show text again without its original host system. There is very little about these signs online; I hope this saves someone time.

> Measured on my own sign. Check yours with a multimeter before connecting anything.

## What worked (2 Dec 2026)

| Setting | Value |
|---|---|
| Interface | RS485 into the sign's original controller |
| Driver board | Raspberry Pi Pico-based RS485 board (*Workplace Anxiety V0-Eth-LED-DMX*) |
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
- **USB troubleshooting (Nov 2026):** the computer saw a USB device but the Arduino IDE showed no port; a new cable and the Earle Philhower RP2040 core did not fix it at the time.

## Code *(to add)*

`pico_brightdot_test/`: minimal sketch that sends one line of text to address 1.

## References

- robjen, *Bright-Tech-Flip-Dot* (GitHub) and wiki. https://github.com/robjen/Bright-Tech-Flip-Dot
- Further flip-dot projects: see [research §5](../../research/#5-technical-references).
