# Making the BrightDot sign talk: research and debugging log

How a reclaimed Bright-Tech Developments BD20/14 flip-dot sign went from "powers up, does nothing" to showing `HELLO` on 2 Dec 2026, and what came after: learning what the sign can draw. This is the process, including the dead ends. The final settings and pinout are summarised in [hardware-notes/brightdot](../hardware-notes/brightdot/).

> Measured on my own sign. Check yours with a multimeter before connecting anything.

---

## Phase 1 — Alone with the sign (≈ Nov 2026)

**Why a flip-dot sign.** I had been reading about people rescuing old flip-dot signs and making them run again, and around reading week I became fascinated by the sound: hundreds of small discs turning over, each letter an audible event, like the typewriter of the street poet who started this project. I bought a reclaimed BD20/14 on eBay.

**What I tried.**

- Powered the sign from a bench supply. It powered up, but power is not control.
- Connected a microcontroller board over USB. The computer recognised a USB device, but the Arduino IDE showed no usable serial port. A different cable and the Earle Philhower RP2040 board package did not fix it.
- Looked inside the sign: the 2716PAC controller with its small display, the 2719PAB driver boards, the DIP-switch address, and the RS485 interface. Tried an automatic address-scanning test.

**Result.** More than a week without a working method and without a single root cause. With the course deadline close, I switched to a HUB75 LED panel as plan B ([journey §05](../journey/)).

| | |
|---|---|
| ![](../journey/images/process/process_11.jpg) | ![](../journey/images/process/process_13.jpg) |
| Inside the BD20/14: controller and driver boards | Driver board close-up |

## Phase 2 — With the HatchLab (≈ late Nov 2026)

Robert and Ewan at the Goldsmiths Computational Arts HatchLab gave the research real physical support. They lent me a **Raspberry Pi Pico-based RS485 board** (*Workplace Anxiety V0-Eth-LED-DMX*), and we combined what we knew with what others had published, above all [robjen's Bright-Tech-Flip-Dot wiki](https://github.com/robjen/Bright-Tech-Flip-Dot/wiki) and [Matt's Code](https://mattscode.com/category/flip-dot/).

**What we learned about the sign.**

- It is driven at **24 V**.
- It is controlled over **RS485** through its original controller: the controller listens for messages addressed to its **DIP-switch address**, and ignores everything else.

**Still stuck.** Understanding the sign did not mean controlling it: the Pico board still could not make the sign react.

## Phase 3 — Trace every line (weekend → 2 Dec 2026)

After another weekend of reading, I changed strategy: stop guessing at software settings and **verify the hardware path, contact by contact**.

1. **Get the schematic.** I asked the Pico board's designer for the board's design files, so I could see which Pico pin feeds the RS485 transceiver and which transceiver output goes to which pad.
2. **Map the sign's side.** On the sign's 4-pin data plug and on the controller board behind the panel, I worked out which conductor actually carries the data to the controller and which is ground or shield.
3. **Continuity-test everything.** With a multimeter in continuity mode, I checked each link end to end: Pico pad → transceiver → board connector → cable → sign plug → controller. With an AI assistant I worked through what each reading meant and what to check next.
4. **Re-solder, test, repeat.** Whenever a link was wrong or doubtful, I desoldered it, re-soldered it and tested again. This went round many times: about **5–6 hours** with the soldering iron and multimeter.

**The fault.** The B wire on the RS485 side was mis-soldered. Once it was fixed, the rest fell into place.

### The 4-pin data plug, as measured

| Pin | Wire | Signal |
|---|---|---|
| 1 | black | RS485 **B** |
| 2 | bare | shield (not used) |
| 3 | white | **GND**: needed, the sign won't respond without a common ground |
| 4 | red | RS485 **A** |

### The first text (2 Dec 2026)

| Setting | Value |
|---|---|
| Sign address | `1` (DIP switch 1 ON) |
| Baud rate | 9600 |
| Font | `0xA7`: about 5 characters ("HELLO"), on the top rows only |

<!-- Photo / video of HELLO on the sign: add as images/hello_2dec.jpg -->

## Phase 4 — Learning what the sign can draw (after 2 Dec 2026)

Once text appeared, the question changed from *does it respond* to *what can it show*. I wrote a test sketch, [`brightdot_scatter`](firmware/pico/brightdot_scatter/), that takes one-line commands from the Serial Monitor and runs each test on the sign.

- **Fonts.** Every font code from `0xA0` to `0xAF` was swept twice: once drawing a diagonal of dots (can this font be placed on any row?) and once showing `HELLO WORLD` (how wide is it?). `0xA7` stayed the most readable, at about five characters across.
- **Section modes.** The modes `0xE4`–`0xEF` were swept the same way, to see whether any of them scroll text on their own or place it differently.
- **Character heights.** A row of `' \` - ~ . , _ :` showed where each small character sits within the 8-dot-tall font line. These became the "dots" of the scatter test.
- **Scatter.** A band of small characters, more of them the closer a visitor stood (the sensor's distance forwarded from the laptop). It worked, but only in steps and within one band, because the controller draws characters, not single discs. One message holds about 24 such dots before it is too long.
- **Code poems on five characters.** A [web page plan](web-plan/) sent a code poem to the sign in five-character chunks. Most of the code had to be broken up or left out.
- **Morse and binary.** Morse flipped only four or five discs per letter on a mostly dark panel. Five-character binary codes (`01011`) filled the width, which led to the Baconian cipher written in `>` and `"`.

The result of these tests is the final form: a three-line poem from the visitor's word, every letter as a five-symbol Baconian code, one letter per screen. See [Process development](README.md#process-development-how-the-poem-is-shown).

---

## Checklist for anyone with the same sign

1. Power the sign from a suitable **24 V** supply, separately from the logic board.
2. Note the controller's **DIP-switch address** and send to that address.
3. Connect **A, B and GND**. Without ground it will not answer.
4. Get the **schematic** of your RS485 board and continuity-test every link from the microcontroller pin to the sign's controller.
5. Suspect your own **solder joints** before suspecting the protocol.
6. Start with something tiny: one short word at 9600 baud.

## Thanks

To Robert and Ewan at the Goldsmiths Computational Arts HatchLab, to the Pico board's designer for sharing the schematic, and to [robjen](https://github.com/robjen/Bright-Tech-Flip-Dot) and [Matt](https://mattscode.com/category/flip-dot/), whose published notes are most of what anyone knows about these signs.
