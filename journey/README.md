# Process journey

How The Cyber-Bard developed, from a street-poet encounter to two working versions. Each stage records what was tried, what went wrong and why the direction changed.

**About the dates.** Some dates come from dated notes or commits; others are reconstructed. Approximate dates are marked *≈*. Where a date only records when something was discussed, not when it was physically tested, that is noted.

---

## Timeline at a glance

| When | Stage | Outcome | Folder / evidence |
|---|---|---|---|
| ≈ Summer 2026 | Street poet near Tate Modern | Initial inspiration | [research](../research/#1-starting-point-the-street-poet) |
| ≈ Oct 2026 | Concept: *Terminal Monologue* → machine-poet | Idea: visitor speaks, machine writes in code | sketches below |
| Oct 2026 | Arduino + MAX7219 dot matrix | 9 drafts: sound → touch → touch + buzzer; midterm report submitted 23 Oct | [01_max7219_arduino](01_max7219_arduino/) · [report](../docs/PC1_Midterm_Report.pdf) |
| ≈ Oct–Nov 2026 | p5.js screen prototypes | 5×5 dot font, microphone-driven poem reveal | [02_p5js_prototypes](02_p5js_prototypes/) |
| 24–25 Nov 2026 | First flip-dot attempt (Bright-Tech panel) | Panel powered, but no reliable control | [03_flipdot_first_attempt](#03--first-flip-dot-attempt-24-25-nov-2026) |
| 24–25 Nov 2026 | Switch to HUB75 + ESP32 | First display test, "hello" misaligned | [04_hub75_first_version](04_hub75_first_version/) |
| 25–30 Nov 2026 | Ultrasonic sensor, two-ESP32 UDP system, particles | **v1 finished** (PC1 midterm) | [v1-hub75-particles](../v1-hub75-particles/) |
| 2 Dec 2026 | Flip-dot again, via a Pico RS485 board | **Sign shows text** ("HELLO") | [hardware-notes/brightdot](../hardware-notes/brightdot/) |
| Dec 2026 → | Voice word → rule-based poem → flip-dot | **v2 in progress** | [v2-flipdot-voice](../v2-flipdot-voice/) |

---

## 00 — Starting point: the street poet (≈ summer 2026)

Near Tate Modern, a street poet asked passers-by for a subject and typed a poem for them on a typewriter. What mattered was not only the finished poem but the encounter around it:

- **Presence as trigger**: the work responds to someone being there.
- **Writing as performance**: the text forms in front of the audience.
- **Material expression**: the writing machine (its sound, its movement) is part of the atmosphere.
- **A temporary encounter**: the exchange begins and ends; the poem does not stay on as a permanent message.

Initial research questions:

1. Can a machine behave poetically without pretending to be a human poet?
2. Can physical distance (or a spoken word) become a form of communication?
3. How can the mechanism that displays text become part of the artwork?
4. What is lost or gained when a mechanical display is replaced by a digital one?

## 01 — Concept: from *Terminal Monologue* to the machine-poet (≈ Oct 2026)

Early concept *Terminal Monologue*: voice energy reduced to system states, hex codes and errors, with a flip-dot aesthetic. In the midterm idea exploration it became: *a small white box in the gallery; visitors tell it a few words; it listens, thinks and writes a poem in machine language, shown on a CRT screen or a large flip-dot board.* Old display technologies were chosen because, like the street poets, they feel out of step with the present: handmade, non-functional, quietly obsolete.

| | |
|---|---|
| ![](images/sketches/sketch_03.jpg) | ![](images/sketches/sketch_04.jpg) |
| Version 1 sketch: a white box with a sensor and a display | How it works: touch / sound / visual sensor → programming (analysis → words) → output |
| ![](images/sketches/sketch_02.jpg) | ![](images/sketches/sketch_05.jpg) |
| Hardware map: p5.js, Wi-Fi, port, sensors | Version 2 sketch: wall-mounted display with sensor |

## 02 — Arduino + MAX7219 (Oct 2026) → [`01_max7219_arduino/`](01_max7219_arduino/)

Documented in the [midterm project report](../docs/PC1_Midterm_Report.pdf) (23 Oct 2026), which framed the work as *machine-native poetry*: rule-bound Python syntax fragments rather than imitated human language. Its stated risk was static or grounding causing false touches, with a mechanical arcade button as the backup.

First physical tests on an Arduino Uno with a 4-in-1 MAX7219 8×8 LED matrix, drawing Python-like symbols (`def`, `for`, `if`, `=`, `:`, `()`).

- Drafts 1–3: sound sensor input.
- Drafts 4–6: touch sensor.
- Drafts 7–9: touch + passive buzzer. The 2 kHz, 35 ms tick imitates a typewriter key. Symbols move from random choice to a rule-based sequence (`(poeticStep + d) % 6`), the first "machine grammar".

Wiring: MAX7219 DIN → D11, CS → D10, CLK → D13; touch SIG → D2; buzzer → D8.

| | |
|---|---|
| ![](images/process/process_01.jpg) | ![](images/process/process_05.jpg) |
| Circuit: Arduino, MAX7219 matrix, touch sensor, buzzer | Draft code with the 8×8 symbol font |

## 03 — p5.js prototypes (≈ Oct–Nov 2026) → [`02_p5js_prototypes/`](02_p5js_prototypes/)

Screen sketches to test the poem itself before committing to hardware: a 5×5 dot font, small libraries of code-poem fragments, and microphone energy controlling when lines appear. A projected mock-up tested the scale of the text in a dark room.

| | |
|---|---|
| ![](images/process/p5js_voice_prototype_screenshot.jpg) | ![](images/process/process_10.jpg) |
| Prototype UI: "click or spacebar to record voice & flip matrix" | Projected mock-up of the dot-matrix poem at gallery scale |

## 03 — First flip-dot attempt (24–25 Nov 2026)

A reclaimed **Bright-Tech Developments BD20/14** flip-dot sign (controller 2716PAC, driver 2719PAB) was chosen for its mechanical movement and sound: each change of a letter becomes an audible action, like a typewriter key.

What happened (dates are when the troubleshooting was recorded):

- The panel could be **powered**, but power is not control. The original controller could not be driven reliably from the development setup.
- The computer recognised a USB device but the Arduino IDE showed no usable serial port; a different cable and the Earle Philhower RP2040 board package did not fix it.
- The controller, its small display, the DIP-switch address and an automatic address-scanning test were examined, along with the RS485 interface.

No single root cause was established in time. To keep the interaction moving, the project switched to HUB75, keeping flip-dot as the direction to return to.

| | |
|---|---|
| ![](images/process/process_11.jpg) | ![](images/process/process_13.jpg) |
| Inside the BD20/14: controller and driver boards | Driver board close-up |
| ![](images/process/process3.jpg) | ![](images/process/process_12.jpg) |
| Bench setup with the sign and the bench power supply | Controller board |

## 04 — HUB75 + ESP32, first version (24–25 Nov 2026) → [`04_hub75_first_version/`](04_hub75_first_version/)

A 64 × 32 HUB75 RGB matrix driven by an ESP32 with the ESP32-HUB75-MatrixPanel-DMA library. The first "hello" test rendered with the two lines misaligned, which led to checking panel dimensions, pin mapping and text coordinates.

Artistically this was not a one-to-one replacement:

| Flip-dot | HUB75 |
|---|---|
| Mechanical movement and clicks | Illuminated pixels |
| Text appears by physical flipping | Text appears by programmed animation |
| Public-information-board aesthetic | Dark-space, star-like aesthetic |
| Sound is part of the display | Light, timing and particle movement dominate |

| | |
|---|---|
| ![](images/process/process_07.jpg) | ![](images/process/process_08.jpg) |
| HUB75 panel and cables | ESP32 on the HUB75 adapter |
| ![](images/process/process2.jpg) | ![](images/process/process_14.jpg) |
| Early bench tests | Panel unboxed with power and data cables |

## 05 — Sensing, two boards and particles (25–30 Nov 2026) → [`v1-hub75-particles/`](../v1-hub75-particles/)

- **Presence instead of a button.** An HC-SR04 ultrasonic sensor measures the visitor's distance; the number is never shown, it is an invisible control signal. A resistor divider protects the ESP32 from the 5 V ECHO line.
- **Two ESP32s over Wi-Fi/UDP (port 4210).** Sensing and display could be tested separately and placed independently in the space.
- **Particles.** Each lit pixel of a poem becomes a particle. Far away: drifting stars. Approaching: particles gather and lines appear one by one. Leaving: after ≈1.5 s the next poem is queued. *The poem should feel as if it is becoming present, rather than simply being switched on.*

This became the finished midterm version (video in the main README).

## 06 — Back to flip-dot (2 Dec 2026) → [`hardware-notes/brightdot/`](../hardware-notes/brightdot/)

With a Raspberry Pi Pico-based RS485 board made by a board designer I know, the sign finally displayed text: address `1` (DIP switch 1 on), 9600 baud, font `0xA7`, "HELLO" across the top rows. The last fault was a mis-soldered B wire on the RS485 side.

## 07 — v2: a word from the visitor (Dec 2026 →) → [`v2-flipdot-voice/`](../v2-flipdot-voice/)

My worry: audiences may not understand a poem written purely in code symbols, and distance alone gives them little to say. v2 brings back the street poet's exchange:

> The visitor says a word → a code poem is built around that word → it appears chunk by chunk on the flip-dot sign.

Input is a phone web page (keyboard dictation) → laptop → Pico over USB. Poem generation is rule-based for now, not an AI model, so the machine's voice comes from its rules.

---

## What I learned

1. **Separate the artistic intention from the first implementation.** The idea survived when a particular display did not work.
2. **Break the system into testable parts.** Sensor, display and network were each tested alone before being combined.
3. **Use observable tests.** Power, USB recognition, serial output, alignment and received values each say something different about what works.
4. **Hardware is not neutral.** Switching from flip-dot to HUB75 changed the work from sound to light; returning to flip-dot changes it again (see [research §2.3](../research/#23-materiality-the-platform-shapes-the-work)).
5. **Keep unresolved experiments visible.** The failed first flip-dot attempt is the reason v2 exists.

## Still to document

- [ ] Photo or field note from the street-poet encounter
- [ ] Exact dates for MAX7219 and p5.js stages (file dates, photo metadata)
- [ ] Screenshot of the missing serial port; photo of the corrected HUB75 "hello"
- [ ] Serial logs of UDP sending and receiving
- [ ] Photos and video of the flip-dot sign showing text (2 Dec)
- [ ] Visitor tests: do people understand that distance or their word shapes the poem?
