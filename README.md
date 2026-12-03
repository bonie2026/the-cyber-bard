# The Cyber-Bard

A machine-poet that writes short poems in the visual language of code, in response to the person standing in front of it.

▶️ Video documentation (v1, HUB75): https://www.youtube.com/watch?v=QXXJXS7oSsI

## Concept

The project began with the street poets near Tate Modern, who type a poem on the spot for any passer-by who stops and offers a subject. The Cyber-Bard imagines a machine that takes over the poet's role and answers in its own language: fragments that look like code (`if near:`, `let d = ~`, `*`, `>`). They suggest conditions, movement and transformation without being executable programs.

The work asks what it might mean to meet a machine as a poet when its response is shaped by rules, distance and the physical behaviour of a display.

## Two directions

The project has been built in two forms. They share the concept but differ in input, display, hardware and code, so each lives in its own folder and can be run on its own.

| | [v1 — HUB75 particles](v1-hub75-particles/) | [v2 — Flip-dot voice](v2-flipdot-voice/) |
|---|---|---|
| Status | Complete (PC1 midterm, Nov 2026) | In progress (Dec 2026) |
| Input | Visitor's distance (ultrasonic sensor) | A word the visitor speaks into a phone |
| Poem | Four pre-written code poems | Rule-based code poem built around the visitor's word |
| Display | 64 × 32 HUB75 RGB LED matrix | Bright-Tech BrightDot flip-dot sign |
| Hardware | 2 × ESP32, HC-SR04, Wi-Fi/UDP | Phone web page → laptop → Raspberry Pi Pico board → RS485 → sign |
| Character | Light, drifting particles that gather into text | Audible, mechanical flipping, closer to the street poet's typewriter |

## Repository map

```
research/              background research: academic sources, news, artworks, technical references
journey/               process journey: timeline, early experiments, sketches and process photos
v1-hub75-particles/    finished HUB75 version: firmware, wiring, build photos
v2-flipdot-voice/      flip-dot version (in progress)
hardware-notes/        notes on re-driving the Bright-Tech BrightDot sign, for anyone with the same panel
docs/                  reports and proposal (PDF)
```

- **Start with [journey/](journey/)** to see how the project moved from a street-poet encounter, through touch-sensor and p5.js prototypes and a first failed flip-dot attempt, to the HUB75 version and back to flip-dot.
- **[research/](research/)** collects the reading behind the work: electronic and code poetry, constraint-based writing, and the materiality of computing platforms.

## Credits and references

The flip-dot work stands on people who documented these old signs before me, above all [robjen's Bright-Tech-Flip-Dot](https://github.com/robjen/Bright-Tech-Flip-Dot) and [Matt's Code](https://mattscode.com/category/flip-dot/). See [prior work](hardware-notes/brightdot/#prior-work-the-footsteps-this-builds-on) for the full list.

Full reference lists are in [research/README.md](research/README.md). Hardware libraries used are credited in each version's README.
