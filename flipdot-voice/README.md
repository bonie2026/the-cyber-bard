# Flip-dot voice *(in progress)*

The visitor says a word. The machine builds a short code poem around it and writes it, chunk by chunk, on a Bright-Tech BrightDot flip-dot sign. Every change is heard as well as seen: the discs click over like typewriter keys, closer to the street poet who started the project.

## The flip-dot pathway

The flip-dot work is spread across a few folders, each with one job. To follow it from start to finish, read in this order:

| | Where | What it is |
|---|---|---|
| 1 | [journey §04](../journey/#04--first-flip-dot-attempt--nov-2026) | Why a flip-dot sign, and the first attempt that failed (Nov 2026) |
| 2 | [journey §07–§08](../journey/#07--back-to-flip-dot-with-the-hatchlab--late-nov-2026) | Back to the sign with the HatchLab, and the weekend that made it work (2 Dec 2026) |
| 3 | [research-process.md](research-process.md) | The full debugging log: each phase, the fault, a checklist for the same sign |
| 4 | [hardware-notes/brightdot/](../hardware-notes/brightdot/) | Reference for anyone with the same sign: working settings, pinout, prior work |
| 5 | [sign-specs.md](../hardware-notes/brightdot/sign-specs.md) | Everything known about the sign: boards, power, RS485, DIP switch, fonts |
| 6 | [modification-options.md](../hardware-notes/brightdot/modification-options.md) | Three ways to drive it, from RS485 (used here) to a custom driver board |
| 7 | This page | The artwork: a visitor's word becomes a code poem on the sign |

## Why this version

- The HUB75 version responded only to distance. The visitor had no way to *give* the machine anything, which the street poet's exchange depends on.
- Poems made only of code symbols risk being unreadable to an audience. Building the poem around the visitor's own word gives them a way in.
- The flip-dot sign, abandoned in November, now works (see [hardware-notes/brightdot](../hardware-notes/brightdot/) and the [debugging log](research-process.md)).

## How it works

```
Phone web page            Laptop                          Pico RS485 board        Flip-dot sign
(keyboard dictation) ──▶  receive word                ──▶ (USB serial)       ──▶  BrightDot
                          rule-based poem generator        RS485, 9600 baud        address 1
                          split poem into display chunks
```

- **Input:** a web page on a phone, using the keyboard's dictation, so no microphone hardware is needed.
- **Poem generation:** rule-based (templates and a fixed code-like grammar), not an AI model. The machine's voice comes from its rules.
- **Output:** the sign fits about 5 characters per line in font `0xA7`, so poems are shown in short chunks.

## Files *(to add)*

```
research-process.md   how the sign was made to work: debugging log (Nov – 2 Dec 2026)
web/             phone page that sends the word
relay/           laptop script: word → poem → serial commands
firmware/pico/   Pico sketch: USB serial → RS485 → sign
images/          photos and video of the sign
```

## Status

- [x] Sign displays text from the Pico board (2 Dec 2026)
- [ ] Phone → laptop word input
- [ ] Rule-based poem generator
- [ ] Chunked display and timing on the sign
- [ ] Visitor test
