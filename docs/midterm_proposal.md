# Midterm proposal (Physical Computing)

*Transcribed from my notes for the midterm proposal stage (≈ Oct 2026). The submitted proposal PDF may differ.*

## Key interests

HCI, the relationship between computers and humans, installation, physical computing.

## Ideas explored

1. **Mirror.** Visitors see themselves in a mirror, but their reflection slowly twists into something strange and oddly shaped.
2. **Machine-poet box.** A small white box stands in the centre of the gallery. Visitors walk up and tell it a few words. The box listens, thinks, and writes them a poem, but in machine language. The poem is shown on a CRT screen or a large flip-dot board. **← chosen direction**
3. **Bottle.** A stainless water bottle stands in the middle of the gallery. Visitors who look inside find an eye looking back at them.
4. **Sound circle.** Visitors dip a toe into a circle marked on the gallery floor, which triggers music or sound effects.

## Project concept

The inspiration comes from the street poets who often set up stalls outside the Tate Modern during the summer. If you give them a few coins and a few words, they will improvise and type out a poem for you on the spot using a typewriter. Imagine if a machine could perform this function — becoming the creator itself, using its own machine language.

The installation: the audience speaks a sentence to it; the machine listens, then creates using machine language (code), which is then output. The presentation could be on a flip-dot board or a CRT screen. These older technologies evoke a sense of "handcraftedness", much like the street poets themselves, who feel out of sync with an era in which poets are rarely needed and their work lacks the practical use of professions such as doctors or lawyers. Using outdated technologies reflects the same non-functional, synaesthetic quality: technology that has been phased out yet still carries meaning in an age of smart devices.

**Case study:** Wright, T. (2022) 'Strangers, poetry and Luke Davis', *Medium*. https://medium.com/@tash.wright/poetic-moments-with-luke-davis-c5a56dbe52b7

**References for idea exploring:** https://flipdots.cargo.site/ · https://flipdisc.io/ · https://robhallart.github.io/PhysCompIdeaDice/ · Hackaday (2026) 'Enormous fluid simulation on flip-dots is also enormous amount of work', 27 September.

## Prototype hardware

| Input | Output | Constraint |
|---|---|---|
| Touch sensor | Passive buzzer, dot-matrix display | Gallery |

1. **Core microcontroller:** Arduino Uno R3.
2. **Power distribution (breadboard):** Arduino 5V → red rail (+); Arduino GND → blue rail (−).
3. **Output: 4-in-1 LED dot-matrix display (MAX7219):** VCC → 5V rail · GND → GND rail · DIN (MOSI) → D11 · CS (LOAD) → D10 · CLK (SCK) → D13.
4. **Input: touch sensor module:** VCC → 5V rail · GND → GND rail · SIG/OUT → D2.
5. **Output: buzzer:** VCC → 5V rail · GND → GND rail · I/O → D8.

![Prototype circuit](../journey/images/process/process_01.jpg)

## Code tests

Two versions were tested; both are in [`journey/01_max7219_arduino/`](../journey/01_max7219_arduino/).

- **Version 1:** on touch, each of the four 8×8 matrices shows a random Python-like symbol (`def`, `for`, `if`, `=`, `:`, `()`), with a short 2 kHz buzzer tick. When not touched, a single waiting line is shown.
- **Version 2:** the same symbols, but in a rule-based sequence (`(poeticStep + d) % 6`), so each touch advances a shifting "machine syntax" across the four displays. The buzzer simulates a crisp mechanical key.
