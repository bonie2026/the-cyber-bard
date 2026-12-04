# p5.js showcase

The first full showcase of the idea, made in Oct 2026 before the midterm report, built in p5.js and run in the browser, with no Arduino IDE and no microcontroller. A laptop's microphone and webcam stand in for the machine's senses, and the screen (or a projector) stands in for a flip-dot board.

![Projected showcase](../journey/images/process/process_10.jpg)

## How it works

1. **Listening and watching.** The microphone measures the energy of the visitor's voice; the webcam measures how much they move between frames.
2. **Reading a mood.** The machine sorts the visitor into one of three states: `CALM`, `EXCITED` or `MELANCHOLY`.
3. **Writing.** Pressing the spacebar picks a two-line code poem from that mood's pool and writes it letter by letter on a grid of dots in a 5×5 font, with a synthesised flip-dot click for each change.

Examples from the poem pools (latest sketch):

| CALM | EXCITED | MELANCHOLY |
|---|---|---|
| `for i:` / `{pass;}` | `for !:` / `{*run*}` | `for _:` / `{sleep}` |
| `while:` / `{wait;}` | `if true:` / `{jump}` | `if 0:` / `{fade}` |
| `def fn:` / `{return}` | `exec()` / `{!do!}` | `void` / `{drop}` |

## Running it

GitHub shows the code but does not run it. To see a sketch working, download the repository (or the sketch folder) and open its `index.html` in a browser, or open a sketch's `index.html` in a browser (or paste `sketch.js` into the [p5.js editor](https://editor.p5js.org/)). Click once to start audio, and allow microphone and camera access. In `sketch_5`, press the spacebar to write a poem.

p5.js 1.9.4 and p5.sound load from a CDN, so an internet connection is needed.

![The Cyber-Bard p5.js sketch running](demo.gif)

## Files

| Folder | Iteration |
|---|---|
| [`sketch_3/`](sketch_3/) | Microphone energy decides the mood; the webcam image of the visitor is drawn in dots on the same grid as the text |
| [`sketch_4/`](sketch_4/) | Adds webcam movement and staged machine "cognition" states; centred lines and smoothly flowing symbols |
| [`sketch_5/`](sketch_5/) | Latest: larger mood-based poem pools, spacebar to write, synthesised flip-dot click |

The process behind this stage is in [journey §03](../journey/).
