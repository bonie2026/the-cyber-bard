# Process journey

How The Cyber-Bard developed, from a street-poet encounter to two working versions. Each stage records what was tried, what went wrong and why the direction changed.

**About the dates.** Some dates come from dated notes or commits; others are reconstructed. Approximate dates are marked *≈*. Where a date only records when something was discussed, not when it was physically tested, that is noted.

---

## Timeline at a glance

| When | Stage | Outcome | Folder / evidence |
|---|---|---|---|
| ≈ Summer 2026 | Street poet near Tate Modern | Initial inspiration | [research](../research/#1-starting-point-the-street-poet) |
| ≈ Oct 2026 | Concept: *Terminal Monologue* → the machine-poet | Idea: visitor speaks, machine writes in code | [midterm report](../docs/midterm_report.md), sketches below |
| Oct 2026 | Arduino + MAX7219 dot matrix | 9 drafts: sound → touch → touch + buzzer; midterm report submitted 23 Oct | [max7219_arduino](max7219_arduino/) · [report](../docs/midterm_report.md) |
| Oct 2026 (before the report) | p5.js showcase | Mic and camera read the visitor's mood; code poem on a dot grid | [p5js-showcase](../p5js-showcase/) |
| ≈ Nov 2026 (from reading week) | First flip-dot attempt (Bright-Tech panel bought on eBay) | Over a week of trying: panel powered, but no reliable control | [§04](#04--first-flip-dot-attempt--nov-2026) |
| 24–25 Nov 2026 | HUB75 + ESP32 as plan B | First display test, "hello" misaligned | [hub75_first_version](hub75_first_version/) |
| 25–30 Nov 2026 | Ultrasonic sensor, two-ESP32 UDP system, particles | **HUB75 version finished** (PC1 midterm) | [hub75-particles](../hub75-particles/) |
| ≈ late Nov 2026 | Flip-dot again, with HatchLab support and a Pico RS485 board | Sign understood better (24 V, RS485), still no control | [§07](#07--back-to-flip-dot-with-the-hatchlab--late-nov-2026) |
| 2 Dec 2026 | A weekend of tracing every connection | **Sign shows text** ("HELLO") | [debugging log](../flipdot-voice/research-process.md) · [hardware-notes/brightdot](../hardware-notes/brightdot/) |
| Dec 2026 → | Voice word → rule-based poem → flip-dot | **Flip-dot version in progress** | [flipdot-voice](../flipdot-voice/) |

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

The very first artist statement, [*Terminal Monologue: A Poetics of Non-Human Language*](../docs/artist_statement_early.md), imagined a machine that refuses to "understand" human feeling: a visitor confides in it, and it reduces their voice energy to system states, memory addresses, hex codes and hardware errors (`SEGFAULT`, `*EOF*`), shown with a cool, industrial flip-dot aesthetic and the magnetic click of each flipping dot. The p5.js showcase still carries traces of this (`DATA: 0XFACE JOY`, `0XDEAD SLEEP`).

In the midterm idea exploration ([midterm report](../docs/midterm_report.md)), the chosen idea was: *a small white box in the gallery; visitors tell it a few words; it listens, thinks and writes a poem in machine language, shown on a CRT screen or a large flip-dot board.* Old display technologies were chosen because, like the street poets, they feel out of step with the present: handmade, non-functional, quietly obsolete.

| | |
|---|---|
| ![](images/sketches/sketch_03.jpg) | ![](images/sketches/sketch_04.jpg) |
| Version 1 sketch: a white box with a sensor and a display | How it works: touch / sound / visual sensor → programming (analysis → words) → output |
| ![](images/sketches/sketch_02.jpg) | ![](images/sketches/sketch_05.jpg) |
| Hardware map: p5.js, Wi-Fi, port, sensors | Version 2 sketch: wall-mounted display with sensor |

## 02 — Arduino + MAX7219 (Oct 2026) → [`max7219_arduino/`](max7219_arduino/)

Documented in the [midterm project report](../docs/midterm_report.md) (23 Oct 2026), which framed the work as *machine-native poetry*: rule-bound Python syntax fragments rather than imitated human language. Its stated risk was static or grounding causing false touches, with a mechanical arcade button as the backup.

First physical tests on an Arduino Uno with a 4-in-1 MAX7219 8×8 LED matrix, drawing Python-like symbols (`def`, `for`, `if`, `=`, `:`, `()`).

- Drafts 1–3: sound sensor input.
- Drafts 4–6: touch sensor.
- Drafts 7–9: touch + passive buzzer. The 2 kHz, 35 ms tick imitates a typewriter key. Symbols move from random choice to a rule-based sequence (`(poeticStep + d) % 6`), the first "machine grammar".

Wiring: MAX7219 DIN → D11, CS → D10, CLK → D13; touch SIG → D2; buzzer → D8.

| | |
|---|---|
| ![](images/process/process_01.jpg) | ![](images/process/process_05.jpg) |
| Circuit: Arduino, MAX7219 matrix, touch sensor, buzzer | Draft code with the 8×8 symbol font |

## 03 — p5.js showcase (Oct 2026, before the midterm report) → [`p5js-showcase/`](../p5js-showcase/)

The first full showcase of the idea, built in p5.js and run in the browser, without the Arduino IDE. The microphone and webcam read the visitor's energy and movement and classify a mood (calm, excited, melancholy); pressing the spacebar writes a two-line code poem from that mood's pool, letter by letter on a 5×5 dot grid, with a synthesised flip-dot click. A projected version tested the scale of the text in a dark room. These sketches were made before the midterm report was submitted, as a quick way to try the whole idea without hardware.

How the sketches changed:

| Sketch | What the machine "says" | What changed and why |
|---|---|---|
| [`sketch_3`](../p5js-showcase/sketch_3/) | A three-line status report in capitals: `HUMAN STATE: EXCITED` / `ENERGY SPIKE DETECTED` / `DATA: 0XFACE JOY` | First complete loop: mic energy and webcam motion set a mood, and the visitor's webcam silhouette is drawn in grey dots on the same grid as the text. Readable, but it reads like a diagnostic screen, not a poem. |
| [`sketch_4`](../p5js-showcase/sketch_4/) | Fragments of Python-like syntax and bare symbols: `if -- > :` / `...` / `== / \` | Moves away from describing the visitor towards the machine "thinking" in its own language. Energy builds up over time and drives a staged cycle, `OBSERVING → ANALYZING → SYNTHESIZING`; lines are centred on the grid; audio switches from p5.sound to the browser's own Web Audio analyser. |
| [`sketch_5`](../p5js-showcase/sketch_5/) | Short two-line code poems per mood: `for _:` / `{sleep}`, `if true:` / `{jump}` | Poems are kept to 6–8 characters per line so they always fit the grid (a constraint that later matched the flip-dot sign); the visitor presses the spacebar to ask for a poem; letters appear one by one like a typewriter, each with a synthesised flip-dot click (filtered white noise, ≈45 ms). |

Across the three sketches the poem moves from *a report about the human* to *the machine's own short code-language*, and the display moves from a silent screen towards the sound of a mechanical sign: both directions the hardware versions then followed.

![Projected mock-up of the dot-matrix poem at gallery scale](images/process/process_10.jpg)

*Projected mock-up of the dot-matrix poem at gallery scale.*

## 04 — First flip-dot attempt (≈ Nov 2026)

While researching I kept finding people online who had rescued old flip-dot signs and made them run again (see [prior work](../hardware-notes/brightdot/#prior-work-the-footsteps-this-builds-on)). Around the midterm reading week I became a little obsessed with the sound of these displays: the clatter of hundreds of small discs turning over at once. So I bought a reclaimed **Bright-Tech Developments BD20/14** sign (controller 2716PAC, driver 2719PAB) on eBay and set out to convert it. Its appeal was exactly that mechanical movement and sound: each change of a letter becomes an audible action, like a typewriter key.

What happened (the troubleshooting notes were written up on 24–25 Nov):

- The panel could be **powered**, but power is not control. The original controller could not be driven reliably from the development setup.
- The computer recognised a USB device but the Arduino IDE showed no usable serial port; a different cable and the Earle Philhower RP2040 board package did not fix it.
- The controller, its small display, the DIP-switch address and an automatic address-scanning test were examined, along with the RS485 interface.

I had underestimated how hard re-driving a mechanical sign would be: after more than a week I still had no method that worked, and no single root cause.

| | |
|---|---|
| ![](images/process/process_11.jpg) | ![](images/process/process_13.jpg) |
| Inside the BD20/14: controller and driver boards | Driver board close-up |
| ![](images/process/process3.jpg) | ![](images/process/process_12.jpg) |
| Bench setup with the sign and the bench power supply | Controller board |

## 05 — HUB75 + ESP32 as plan B (24–25 Nov 2026) → [`hub75_first_version/`](hub75_first_version/)

With the course deadline approaching, I could not wait for the flip-dot sign. I needed another way to present the work, so I bought a HUB75 LED panel as plan B, keeping flip-dot as the direction to return to.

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
| ![](images/process/process2.jpg) | ![](images/process/process_14.jpg) |
| Early bench tests | HUB75 panel unboxed with power and data cables |

## 06 — Sensing, two boards and particles (25–30 Nov 2026) → [`hub75-particles/`](../hub75-particles/)

![The finished HUB75 installation](../hub75-particles/images/installation_hero.jpg)

- **Presence instead of a button.** An HC-SR04 ultrasonic sensor measures the visitor's distance; the number is never shown, it is an invisible control signal. A resistor divider protects the ESP32 from the 5 V ECHO line.
- **Two ESP32s over Wi-Fi/UDP (port 4210).** Sensing and display could be tested separately and placed independently in the space.
- **Particles.** Each lit pixel of a poem becomes a particle. Far away: drifting stars. Approaching: particles gather and lines appear one by one. Leaving: after ≈1.5 s the next poem is queued. *The poem should feel as if it is becoming present, rather than simply being switched on.*

This became the finished midterm version (video in the main README).

## 07 — Back to flip-dot with the HatchLab (≈ late Nov 2026)

The flip-dot research got real physical support from the HatchLab. Robert and Ewan lent me a Raspberry Pi Pico-based RS485 board, and together, by combining their knowledge with what others had published online, we learned much more about the BrightDot sign: for example that it is driven at **24 V**, and how its RS485 interface and DIP-switch address work. [robjen's Bright-Tech-Flip-Dot wiki](https://github.com/robjen/Bright-Tech-Flip-Dot/wiki) was the key reference here.

The hard part remained: however much I understood about the sign, I still could not get the Pico board to control it.

## 08 — A weekend with the soldering iron (→ 2 Dec 2026) → [`hardware-notes/brightdot/`](../hardware-notes/brightdot/)

After another weekend of reading, I asked the Pico board's designer for its schematic and, with help from an AI assistant, decided to stop guessing and check every contact point: on the Pico board, on the cable, and on the controller board inside the sign. Which line really reaches the driver? Which pad on the board connects to which pin? Answering that meant soldering, desoldering and re-soldering the connections many times, with about 5–6 hours on the soldering iron and multimeter.

On 2 Dec the sign finally displayed text: address `1` (DIP switch 1 on), 9600 baud, font `0xA7`, "HELLO" across the top rows. The last fault was a mis-soldered B wire on the RS485 side.

The full debugging process is written up in [flipdot-voice/research-process.md](../flipdot-voice/research-process.md); the settings and pinout are in [hardware-notes/brightdot](../hardware-notes/brightdot/).

## 09 — Flip-dot voice: a word from the visitor (Dec 2026 →) → [`flipdot-voice/`](../flipdot-voice/)

My worry: audiences may not understand a poem written purely in code symbols, and distance alone gives them little to say. This version brings back the street poet's exchange:

> The visitor says a word → a code poem is built around that word → it appears chunk by chunk on the flip-dot sign.

Input is a phone web page (keyboard dictation) → laptop → Pico over USB. Poem generation is rule-based for now, not an AI model, so the machine's voice comes from its rules.

---

## What I learned

1. **Separate the artistic intention from the first implementation.** The idea survived when a particular display did not work.
2. **Break the system into testable parts.** Sensor, display and network were each tested alone before being combined.
3. **Use observable tests.** Power, USB recognition, serial output, alignment and received values each say something different about what works.
4. **Hardware is not neutral.** Switching from flip-dot to HUB75 changed the work from sound to light; returning to flip-dot changes it again (see [research §2.3](../research/#23-materiality-the-platform-shapes-the-work)).
5. **Keep unresolved experiments visible.** The failed first flip-dot attempt is the reason the flip-dot version exists.

---

## Earlier write-up (PDF)

[Process_Journey.pdf](Process_Journey.pdf) is a longer working draft of this journey (3 Dec 2026), with a chronological log, a technical appendix and a date-confidence register. It covers the project up to the finished HUB75 version and was written before the flip-dot sign worked, so its flip-dot sections describe the unresolved first attempt. For what happened next, see §07–§09 above.
