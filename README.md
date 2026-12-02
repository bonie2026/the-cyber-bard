# The Cyber-Bard

**An interactive installation in which a visitor's approach gathers scattered points of light into a short poem written in the visual language of code.**

Peiwei Li · PC1 (Physical Computing) Midterm Project · 2026

▶️ **Video documentation:** https://www.youtube.com/watch?v=QXXJXS7oSsI

![The Cyber-Bard demo: points of light gather into a code poem as a hand approaches, then scatter](docs/media/demo.gif)

---

## About

From a distance, a 64 × 32 LED matrix shows dim, drifting points of light that resemble stars. As someone approaches, the points gather into text and the lines of a short code poem appear one after another. When the visitor leaves, the words disperse again.

The project began with the street poets near Tate Modern, who type a poem on the spot for any passer-by who stops. The Cyber-Bard imagines a machine-poet that answers in its *own* language: fragments that look like code (`if near:`, `let d = ~`, `*`, `>`). They suggest conditions, movement and transformation without being executable programs. The poems are written in advance; their machine-like quality comes from syntax and from the rules that govern how they appear, not from AI-generated text.

The work asks what it might mean to meet a machine as a poet when its response is shaped by rules, distance and the physical behaviour of a display.

Full write-up: [`docs/PC1_Midterm_Report.pdf`](docs/PC1_Midterm_Report.pdf)

## How it works

```
 ┌─────────────────────┐        Wi-Fi hotspot (UDP :4210)        ┌──────────────────────────┐
 │  ESP32 #1           │  ───────────────────────────────────▶   │  ESP32 #2                │
 │  sensor_node        │    "closeness" value 0.0 – 1.0          │  display_node            │
 │  HC-SR04 ultrasonic │                                         │  HUB75 64×32 LED matrix  │
 └─────────────────────┘                                         └──────────────────────────┘
```

1. **Sensor node.** An ultrasonic sensor measures how far away the visitor is. The distance is mapped to a value between 0 (far, ≥ 90 cm) and 1 (near, ≤ 15 cm), smoothed, and sent by UDP to the display board.
2. **Display node.** Each poem line is rendered onto an Adafruit GFX canvas. Every lit pixel becomes a particle that stores its place in the text, a drifting position and a per-line colour.
   - Nobody close: particles wander slowly at low brightness, like stars.
   - As the value rises: particles travel toward their places in the poem, and the lines are revealed one at a time.
   - After the visitor has left for about 1.5 s: the next poem is queued for the next encounter.
3. Two boards let the sensor and the screen be placed independently in the space.

### The poems

```
// echo        ~ dust ~       ~ * + >        let d = ~
if near >      if near:       + > ~ *        if close:
  * pulse        + form       * ~ > +          d -> * ;
                 [poem]       > + * ~
```

## Hardware

| Part | Notes |
|---|---|
| 2 × ESP32 dev boards | one for sensing, one for the display |
| HC-SR04 ultrasonic sensor | TRIG → GPIO 25, ECHO → GPIO 26 |
| 64 × 32 HUB75 RGB LED matrix | pin map below |
| 5 V supply for the matrix | a matrix at full white draws several amps |
| Phone 2.4 GHz hotspot | both boards join the same network |

**HUB75 pin map (display_node):**
R1 18 · G1 13 · B1 19 · R2 21 · G2 23 · B2 27 · A 26 · B 14 · C 25 · D 4 · LAT 2 · OE 32 · CLK 33

## Running it

1. Install the Arduino IDE with the **ESP32** board package.
2. Install the libraries:
   - [ESP32-HUB75-MatrixPanel-DMA](https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA)
   - [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
3. In **both** sketches, replace `YOUR_HOTSPOT_SSID` / `YOUR_HOTSPOT_PASSWORD` with your 2.4 GHz hotspot details.
4. Flash [`firmware/sensor_node/sensor_node.ino`](firmware/sensor_node/sensor_node.ino) to ESP32 #1 and [`firmware/display_node/display_node.ino`](firmware/display_node/display_node.ino) to ESP32 #2.
5. Power both boards, open the Serial Monitor at 115200 to check they joined the hotspot, then walk toward the sensor.

## Repository structure

```
firmware/
  sensor_node/        final: ultrasonic distance → UDP
  display_node/       final: particle poem renderer on the HUB75 matrix
experiments/
  01_max7219_arduino/ drafts 1–9: Arduino + 4-in-1 MAX7219 8×8 matrix,
                      sound sensor (1–3) → touch sensor (4–6) → touch + buzzer (7–9)
  02_p5js_prototypes/ browser prototypes of the dot-matrix poem with microphone input
  03_hub75_first_version/ first HUB75 display sketch before the particle system
docs/
  PC1_Midterm_Report.pdf      final report
  Midterm_Proposal.pdf        original proposal
  artist_statement_early.md   early concept, "Terminal Monologue"
  flipdot_BD20-14_rev0.md     notes on re-driving the Bright Tech flip-dot panel (in Chinese)
  images/
    research/   reference research
    sketches/   concept sketches
    process/    development screenshots and notes
    build/      photos of the build and installation
  media/        demo GIF and cover frame
```

To try a p5.js prototype, open its `index.html` in a browser (or paste `sketch.js` into the [p5.js editor](https://editor.p5js.org/)) and allow microphone access.

## Development

- **Early concept.** *Terminal Monologue*: voice energy reduced to system states, hex codes and errors on a flip-dot aesthetic. See [`docs/artist_statement_early.md`](docs/artist_statement_early.md).
- **Arduino + MAX7219.** First physical tests: sound, then touch, then touch with a buzzer, drawing Python-like symbols (`def`, `for`, `if`, `=`, `:`, `()`) on 8×8 matrices.
- **p5.js.** Screen prototypes of a 5×5 dot font, code-poem libraries and microphone-driven reveals.
- **Flip-dot.** A reclaimed Bright Tech BD20/14 panel was powered but could not be reliably controlled through its original board in time. See [`docs/flipdot_BD20-14_rev0.md`](docs/flipdot_BD20-14_rev0.md).
- **HUB75 + two ESP32s.** The current version, using distance instead of sound and particles instead of static glyphs.

## Future work

The flip-dot display remains the goal. Its turning discs make each change audible and deliberate, echoing the street poet's typewriter. A future Cyber-Bard would bring the two forms of writing together: code poetry appearing through the sound and movement of turning discs.

## References

- Adafruit (n.d.) *Adafruit GFX Library: GFXcanvas16 Class Reference.* https://adafruit.github.io/Adafruit-GFX-Library/html/class_g_f_xcanvas16.html
- mrcodetastic (n.d.) *ESP32-HUB75-MatrixPanel-DMA.* GitHub. https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA
- robjen (n.d.) *Bright-Tech-Flip-Dot.* GitHub. https://github.com/robjen/Bright-Tech-Flip-Dot
- Wright, T. (2022) 'Strangers, poetry and Luke Davis', *Medium*, 5 May. https://medium.com/@tash.wright/poetic-moments-with-luke-davis-c5a56dbe52b7
