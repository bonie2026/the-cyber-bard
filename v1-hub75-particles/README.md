# v1 — HUB75 particles

The finished midterm version (PC1, Nov 2026). A visitor's approach gathers drifting points of light into a short code poem on a 64 × 32 LED matrix; when they leave, the words disperse.

▶️ Video: https://www.youtube.com/watch?v=QXXJXS7oSsI

![](images/installation_hero.jpg)

## How it works

```
┌─────────────────────┐   Wi-Fi hotspot (UDP :4210)   ┌──────────────────────────┐
│ ESP32 #1            │ ────────────────────────────▶ │ ESP32 #2                 │
│ sensor_node         │  "closeness" value 0.0 – 1.0  │ display_node             │
│ HC-SR04 ultrasonic  │                               │ HUB75 64×32 LED matrix   │
└─────────────────────┘                               └──────────────────────────┘
```

**Sensor node.** The ultrasonic sensor measures the visitor's distance. It is mapped to 0 (far, ≥ 90 cm) to 1 (near, ≤ 15 cm), smoothed, and sent by UDP to the display board.

**Display node.** Each poem line is rendered onto an Adafruit GFX canvas. Every lit pixel becomes a particle that stores its place in the text, a drifting position and a per-line colour.

- Nobody close: particles wander slowly at low brightness, like stars.
- As the value rises: particles travel to their places and the lines are revealed one at a time.
- About 1.5 s after the visitor leaves: the next poem is queued.

Two boards let the sensor and the screen be placed independently in the space.

## The poems

Four poems, shown in turn (one per encounter):

```
// echo        ~ dust ~       ~ * + >        let d = ~
if near >      if near:       + > ~ *        if close:
  * pulse        + form       * ~ > +          d -> * ;
                 [poem]       > + * ~
```

The poems are written in advance. Their machine-like quality comes from syntax and from the rules that govern how they appear, not from AI-generated text.

## Hardware

| Part | Notes |
|---|---|
| 2 × ESP32 dev boards | one for sensing, one for the display |
| HC-SR04 ultrasonic sensor | TRIG → GPIO 25, ECHO → GPIO 26 (via a resistor divider: ECHO is 5 V, ESP32 inputs are 3.3 V) |
| 64 × 32 HUB75 RGB LED matrix | pin map below |
| 5 V supply for the matrix | a matrix at full white draws several amps |
| Phone 2.4 GHz hotspot | both boards join the same network |

HUB75 pin map (`display_node`): R1 18 · G1 13 · B1 19 · R2 21 · G2 23 · B2 27 · A 26 · B 14 · C 25 · D 4 · LAT 2 · OE 32 · CLK 33

## Running it

1. Install the Arduino IDE with the ESP32 board package.
2. Install the libraries **ESP32-HUB75-MatrixPanel-DMA** and **Adafruit GFX Library**.
3. In both sketches, replace `YOUR_HOTSPOT_SSID` / `YOUR_HOTSPOT_PASSWORD` with your 2.4 GHz hotspot details.
4. Flash `firmware/sensor_node/sensor_node.ino` to ESP32 #1 and `firmware/display_node/display_node.ino` to ESP32 #2.
5. Power both boards, open the Serial Monitor at 115200 to check they joined the hotspot, then walk toward the sensor.

## Files

```
firmware/sensor_node/    ultrasonic distance → UDP
firmware/display_node/   particle poem renderer on the HUB75 matrix
images/                  build and installation photos
```

## References

- mrcodetastic (n.d.) *ESP32-HUB75-MatrixPanel-DMA*. https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA
- Adafruit (n.d.) *Adafruit GFX Library: GFXcanvas16 Class Reference*. https://adafruit.github.io/Adafruit-GFX-Library/html/class_g_f_xcanvas16.html
