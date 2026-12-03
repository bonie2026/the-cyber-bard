# The Cyber-Bard

A machine-poet that writes short poems in the visual language of code, in response to the person standing in front of it.

▶️ Video documentation (HUB75 version): https://www.youtube.com/watch?v=QXXJXS7oSsI

![The Cyber-Bard in three forms: p5.js showcase, HUB75 particles, flip-dot](images/3in1%202.jpg)

*Left to right: the p5.js showcase projected in a gallery, the HUB75 particle version with its ultrasonic sensor, and the Bright-Tech flip-dot sign.*

## Concept

The project began with the street poets near Tate Modern, who type a poem on the spot for any passer-by who stops and offers a subject. The Cyber-Bard imagines a machine that takes over the poet's role and answers in its own language: fragments that look like code (`if near:`, `let d = ~`, `*`, `>`). They suggest conditions, movement and transformation without being executable programs.

The work asks what it might mean to meet a machine as a poet when its response is shaped by rules, distance and the physical behaviour of a display.

## Three directions

The project has been built in three forms. They share the concept but differ in input, display, tools and code, so each lives in its own folder and can be run on its own.

| | [1 · p5.js showcase](p5js-showcase/) | [2 · HUB75 particles](hub75-particles/) | [3 · Flip-dot voice](flipdot-voice/) |
|---|---|---|---|
| Status | Idea showcase (Oct 2026) | Complete (PC1 midterm, Nov 2026) | Working (Dec 2026) |
| Built with | p5.js in the browser, no Arduino IDE | Arduino IDE | Arduino IDE (Raspberry Pi Pico) |
| Input | Microphone energy and camera movement | Visitor's distance (ultrasonic sensor) | A word the visitor types into the Serial Monitor |
| Poem | Two-line code poem picked from the visitor's detected mood | Four pre-written code poems | Three-line rule-based poem opening with the visitor's word, encoded in a Baconian cipher of `>` and `"` |
| Display | Simulated dot-matrix grid on screen or projection | 64 × 32 HUB75 RGB LED matrix | Bright-Tech BrightDot flip-dot sign |
| Hardware | Laptop, webcam, microphone | 2 × ESP32, HC-SR04, Wi-Fi/UDP | Laptop → Raspberry Pi Pico RS485 board → sign's original controller |
| Character | Screen sketch of the idea, with a synthesised flip-dot click | Light, drifting particles that gather into text | Audible, mechanical flipping, closer to the street poet's typewriter |

## Repository map

| Folder | What's inside |
|---|---|
| [journey/](journey/) | **Start here.** How the project moved from a street-poet encounter, through a touch-sensor prototype, the p5.js showcase and a first failed flip-dot attempt, to the HUB75 version and back to flip-dot. Timeline, sketches, process photos. |
| [research/](research/) | The reading behind the work: electronic and code poetry, constraint-based writing, the materiality of computing platforms. Also news, artworks and technical references. |
| [p5js-showcase/](p5js-showcase/) | Direction 1: the idea showcase that runs in the browser. |
| [hub75-particles/](hub75-particles/) | Direction 2: the finished HUB75 version. Firmware, wiring, build photos. |
| [flipdot-voice/](flipdot-voice/) | Direction 3: the flip-dot version. A visitor's word becomes a cipher poem on the sign. |
| [hardware-notes/](hardware-notes/) | Notes on re-driving the Bright-Tech BrightDot sign, for anyone with the same panel. |
| [docs/](docs/) | Midterm report and early artist statement. |
| [images/](images/) | Cover image. |

## Credits and references

Special thanks to **Robert and Ewan**, lecturer and technician at the **Goldsmiths Computational Arts HatchLab**, for their generous help with the flip-dot hardware research and soldering: lending the Pico RS485 board, working through the sign's documentation with me, and supporting the hands-on debugging that finally made it show text.

The flip-dot work stands on people who documented these old signs before me, above all [robjen's Bright-Tech-Flip-Dot](https://github.com/robjen/Bright-Tech-Flip-Dot) and [Matt's Code](https://mattscode.com/category/flip-dot/). See [prior work](hardware-notes/brightdot/#prior-work-the-footsteps-this-builds-on) for the full list.

Full reference lists are in [research/README.md](research/README.md). Hardware libraries used are credited in each version's README.
