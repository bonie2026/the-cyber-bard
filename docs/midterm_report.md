# The Cyber-Bard — Midterm project report

**Exploring posthumanism and machine-native poetry through interactive hardware**
Physical Computing · submitted 23 October 2026 · stage: Arduino + MAX7219 prototype

📄 Submitted version (PDF): [PC1_Midterm_Report.pdf](PC1_Midterm_Report.pdf)

---

## The idea and target audience

The Cyber-Bard is an interactive installation exploring posthumanism and distributed cognition by translating human presence into a machine-native poetic language. Inspired by street poets, the system perceives users through audio-visual cues (with future iterations incorporating computer vision and sound sensors) and translates these inputs into structured, rule-bound Python syntax fragments (`def`, `for`, `if`, `=`, `:`, `()`). Rather than mimicking human semantics, it constructs a logical, machine-driven form of poetry. Built for gallery audiences, it investigates alternative human-machine relationships and media archaeology.

### Where the idea came from

The street poets who set up stalls outside Tate Modern in summer improvise a poem on a typewriter for anyone who gives them a few coins and a few words. The Cyber-Bard imagines a machine taking on this role and becoming the creator itself, in its own machine language. Output on a flip-dot board or CRT screen was considered because these older technologies evoke a sense of handcraft, like the street poets themselves, who feel out of step with an era that has little practical use for poets. Outdated technology carries the same non-functional, synaesthetic quality.

Case study: Wright, T. (2022) 'Strangers, poetry and Luke Davis', *Medium*. https://medium.com/@tash.wright/poetic-moments-with-luke-davis-c5a56dbe52b7

### Ideas explored before choosing

1. **Mirror:** visitors' reflections slowly twist into strange, odd shapes.
2. **Machine-poet box:** a small white box in the gallery; visitors tell it a few words; it listens, thinks and writes a poem in machine language on a CRT screen or flip-dot board. **← chosen**
3. **Bottle:** visitors look into a stainless bottle and find an eye looking back.
4. **Sound circle:** stepping into a circle on the floor triggers music or sound.

## How it works

When a user interacts with the system, the machine bypasses traditional translation. In the current prototype, input comes from a touch sensor; future versions will integrate cameras and acoustic sensors. A buzzer gives a crisp, mechanical typewriter-like click, while a 4-in-1 LED dot-matrix display (to be upgraded to an embedded OLED screen) flashes and outputs structured code poetry in real time.

![Figure 1: Conceptual evolution and interaction loops](../journey/images/sketches/sketch_01.jpg)
*Figure 1: Conceptual evolution and interaction loops of The Cyber-Bard.*

### Code tests

Both versions are in [`journey/01_max7219_arduino/`](../journey/01_max7219_arduino/).

- **Version 1:** on touch, each of the four 8×8 matrices shows a random Python-like symbol, with a 2 kHz, 35 ms buzzer tick. Untouched, a single waiting line is shown.
- **Version 2:** the same symbols in a rule-based sequence (`(poeticStep + d) % 6`), so each touch advances a shifting "machine syntax" across the four displays.

## Components

| Input | Output | Constraint |
|---|---|---|
| Touch sensor (or camera / sound sensor) | 4-in-1 LED dot-matrix display MAX7219 (or OLED screen), passive buzzer | Gallery |

- **Microcontroller:** Arduino Uno R3
- **Materials:** breadboard, jumper wires, custom housing (acrylic or laser-cut wood)

### Wiring

| Part | Connection |
|---|---|
| Power | Arduino 5V → breadboard red rail (+); GND → blue rail (−) |
| MAX7219 display | VCC → 5V · GND → GND · DIN (MOSI) → D11 · CS (LOAD) → D10 · CLK (SCK) → D13 |
| Touch sensor | VCC → 5V · GND → GND · SIG/OUT → D2 |
| Buzzer | VCC → 5V · GND → GND · I/O → D8 |

![Figure 2: Arduino simulation](../journey/images/process/process_01.jpg)
*Figure 2: Arduino simulation.*

## Weekly plan

- **Week 1:** set up hardware wiring; test individual components (LedControl library and touch input).
- **Week 2:** develop the core software logic: structured Python-syntax generation, with the buzzer synchronised for zero-latency audio-visual feedback.
- **Week 3:** design and build the physical enclosure, neatly integrating all electronics.
- **Week 4:** final testing, documentation and presentation refinement.

## Biggest risk and backup plan

Static or grounding issues in public spaces might cause false triggers on the touch sensor. **Backup:** switch to a mechanical arcade button or metal push-switch for reliable, crisp tactile response.

---

*What happened next (flip-dot attempt, HUB75 version, return to flip-dot) is in [journey/](../journey/).*
