# Background research

Reading, artworks, news and technical sources behind The Cyber-Bard, gathered from my reading notes (Sep–Dec 2026). Each section says why it matters to the project.

## Research at a glance

| Strand | Question it answers for the project | Where it shows up |
|---|---|---|
| [Street poet](#1-starting-point-the-street-poet) | What kind of encounter is the work? | The visitor offers something; the machine writes in front of them |
| [Machine and code poetry](#21-machine-generated-and-code-poetry) | What does a machine's own poem look like? | Code-like fragments (`if near:`, `{sleep}`) built by rules |
| [Text as a machine](#22-the-text-as-a-machine-reader-author-system) | How much can the visitor shape the poem? | Distance (HUB75) vs. a spoken word (flip-dot) |
| [Materiality](#23-materiality-the-platform-shapes-the-work) | Why does the display matter so much? | Flip-dot → HUB75 → flip-dot: sound became light, then sound again |
| [Obsolete display aesthetics](#6-visual-research) | What should the machine look and sound like? | Dot-matrix grids, CRT and public-information signs |
| [Flip-dot technical sources](#5-technical-references) | How do you make an old sign run again? | [hardware-notes/brightdot](../hardware-notes/brightdot/) |

Entries marked *(check)* were taken from my notes without a full citation and need verifying before they go into a report.

---

## 1. Starting point: the street poet

- Wright, T. (2022) 'Strangers, poetry and Luke Davis', *Medium*, 5 May. https://medium.com/@tash.wright/poetic-moments-with-luke-davis-c5a56dbe52b7
  Case study of a typewriter street poet. The model for the encounter the installation borrows: a stranger offers a subject, the poet writes in front of them.

---

## 2. Academic sources

### 2.1 Machine-generated and code poetry

The lineage the Cyber-Bard's "poems in machine language" belong to: writing produced by rules, chance and computation rather than by a single author's hand.

- Lutz, T. (1959) 'Stochastische Texte', *augenblick*, 4(1), pp. 3–9.
  One of the first computer-generated poems: vocabulary from Kafka's *The Castle* recombined by probabilistic rules on a Zuse Z22. The direct ancestor of the flip-dot version's rule-based poem around a visitor's word.
- Gysin, B. *Statement on the Cut-Up Method and Permutated Poems.* *(check: source and year)*
  Cut-up and permutation as a method: text cut apart and recombined to release new meaning. Gysin's claim that "writing is fifty years behind painting".
- Queneau, R. (1961) *Cent mille milliards de poèmes.* Paris: Gallimard.
  Ten sonnets whose lines recombine into 10¹⁴ poems. All possible poems still come from material the author designed.
- Oulipo (1960s–). Constraint-based writing (lipograms, N+7).
  The rule is part of the work, not a tool behind it. Relevant to the fixed vocabulary and grammar of the code poems.
- Parrish, A. (2018) *A Gutenberg Poetry Corpus.* https://github.com/aparrish/gutenberg-poetry-corpus *(check)*
  A contemporary poet-programmer building poems from large public-domain text corpora.

<img src="images/research_02.jpg" width="360" alt="Typewriter concrete poem about the Turing machine">

*A typewriter/concrete poem on the Turing machine, ending "Machines are slaves". Two things I took from it: the page as a grid of characters (exactly the logic of a dot-matrix display), and a poem that talks* about *machines in the voice of a machine manual. The Cyber-Bard flips this: the machine is the one writing.*

### 2.2 The text as a machine: reader, author, system

How much a visitor can shape a poem when the system decides what is possible. This frames the versions: in the HUB75 version the visitor's body controls timing; in the flip-dot version the visitor supplies a word, but the rules decide what can be said around it.

- Aarseth, E.J. (1997) *Cybertext: Perspectives on Ergodic Literature.* Baltimore: Johns Hopkins University Press.
  A text can be a machine that the reader must operate for reading to happen.
- Eco, U. (1989) *The Open Work.* Translated by A. Cancogni. Cambridge, MA: Harvard University Press. (First published 1962.)
  "Works in movement": a structure designed to allow many realisations.
- Barthes, R. (1967) 'The Death of the Author', *Aspen*, 5–6.
  Meaning moves from author to reader. In my notes: the author may lose control over meaning while keeping control over the system.
- Landow, G.P. (1992) *Hypertext: The Convergence of Contemporary Critical Theory and Technology.* Baltimore: Johns Hopkins University Press.
  Navigation is not the same as control: the reader chooses paths, but someone decided which links exist.

### 2.3 Materiality: the platform shapes the work

Why the display matters so much in this project. Moving from flip-dot to HUB75 changed the work's character (sound became light), and moving back to flip-dot changes it again.

- Bogost, I. and Montfort, N. (2009) 'Platform Studies: Frequently Questioned Answers', *Digital Arts and Culture 2009*, UC Irvine.
  Study how the hardware and software system enables and constrains what can be made, not only the output.
- Montfort, N. and Bogost, I. (2009) *Racing the Beam: The Atari Video Computer System.* Cambridge, MA: MIT Press.
  Shows how the material limits of a platform become active elements of expression. Guiding question for this project: *how can the material constraints of computational platforms become active elements of artistic expression?*
- Chun, W.H.K. (2011) *Programmed Visions: Software and Memory.* Cambridge, MA: MIT Press.
  Source code does not explain the whole system; the more legible an interface, the more it hides. Relevant to showing code-like text that is not executable.
- McLuhan, M. (1964) *Understanding Media: The Extensions of Man.* New York: McGraw-Hill.
  "The medium is the message": a medium changes experience regardless of content.
- Simondon, G. (1958) *Du mode d'existence des objets techniques.* Paris: Aubier.
  Technical objects as part of their environment, not neutral tools.

<img src="images/research_03.jpg" width="320" alt="Hypermedia Systems book cover made of code keywords">

*The* Hypermedia Systems *cover: code keywords (`HX-GET`, `200 OK`, `404`) used as pure visual texture. Code can be read as an image before it is read as instructions, which is how most gallery visitors will meet the Cyber-Bard's poems.*

---

## 3. Artworks and artists

- Stan VanDerBeek, *Poem Field No. 1* (1967), computer-animated poem film made with Ken Knowlton. https://film-makerscoop.com/catalogue/stan-vanderbeek-poem-field-no-1
  Early text-as-pixels animation: words built from a grid, close to the dot-matrix language of this project.
- Casey Reas on the history of generative art, part 1. https://www.lerandom.art/editorial/reas-history-1
- Sam Winston, *Dog Ear* (2011, Ugly Duckling Presse) and *7 Days*.
  Found and visual poetry; language as material.
- Liu Cixin, 《诗云》*Cloud of Poems* (short story, 1997) *(check year)*
  A machine that writes every possible poem but cannot recognise a good one. A useful counterpoint to the idea of a machine-poet.
- Olia Lialina, *My Boyfriend Came Back from the War* (1996) and JODI (https://wwwwwwwww.jodi.org/). Net art in which the browser's own structure becomes the poem.
- Electronic poetry forms noted for reference: kinetic/visual poetry, hypertext poetry, generative/code poetry, VR/AR poetry. Shared traits: multimedia, kinetic and temporal text, interaction and generation, and *untranslatability to print* (the work stops existing if printed).

---

## 4. News and online articles

- Hackaday (2026) 'Enormous fluid simulation on flip-dots is also enormous amount of work', 27 September. https://hackaday.com/2026/09/27/enormous-fluid-simulation-on-flip-dots-is-also-enormous-amount-of-work/
- Hackster.io News, 'Bringing flip-dot displays into the 21st century'. https://www.hackster.io/news/bringing-flip-dot-displays-into-the-21st-century-4cbc186d6f35 *(check date)*
- Damow.net, 'Fun with flip-dot displays'. https://damow.net/fun-with-flip-dot-displays/
- 'Flipdot Bad Apple' (2026), Codeberg. https://codeberg.org/generallyokay/pages/src/branch/main/flipdot-bad-apple-2026.md
- Flip-dot studios and products: https://flipdots.cargo.site/ · https://flipdisc.io/

---

## 5. Technical references

### Flip-dot
- robjen, *Bright-Tech-Flip-Dot* (GitHub) and wiki. https://github.com/robjen/Bright-Tech-Flip-Dot — the main public source on Bright-Tech panels. See also https://www.mattscode.com/
- RobsyRocket, *Lawo-28x16-Flip-Dot-Matrix-with-LED* and *Flip-The-Dot*. https://github.com/RobsyRocket/Lawo-28x16-Flip-Dot-Matrix-with-LED · https://github.com/RobsyRocket/Flip-The-Dot
- mcer12, *Flippity210*. https://github.com/mcer12/Flippity210
- Kiesgen, flip-dot display project. https://me.kiesgen.eu/flip_dot_display/
- Community threads: [r/arduino flipdot display](https://www.reddit.com/r/arduino/comments/1rcs8dc/flipdot_display/) · [r/esp8266 "them flippin dots"](https://www.reddit.com/r/esp8266/comments/12xtzmv/them_flippin_dots_what_a_project_this_was_d/) · [r/esp8266 public transport flipdot](https://www.reddit.com/r/esp8266/comments/112utjm/public_transport_flipdot_display_with_esp8266/)
- Videos: [flip-dot demo 1](https://www.youtube.com/watch?v=S49xp0_x2yE) · [flip-dot demo 2](https://www.youtube.com/watch?v=LdOJ1DQzEUg) · [Tetris on a flip-dot display](https://www.youtube.com/watch?v=HEyXIuE9vfc)

| | |
|---|---|
| ![](images/research_09.jpg) | ![](images/research_10.jpg) |
| Search board of flip-dot and dot-matrix displays I collected while looking for a panel | A flip-disc module beside an LED matrix: the same grid, two completely different materials (moving discs vs. light) |

This comparison became the central question of the hardware journey: the HUB75 LED panel could show the same grid of letters, but not the sound and physical movement of the discs (see [journey §05](../journey/)).

### HUB75 / graphics
- mrcodetastic, *ESP32-HUB75-MatrixPanel-DMA*. https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA
- Adafruit, *Adafruit GFX Library: GFXcanvas16 Class Reference*. https://adafruit.github.io/Adafruit-GFX-Library/html/class_g_f_xcanvas16.html

---

## 6. Visual research

A mood board for what the machine should look and sound like. The common thread is **displays and devices that have fallen out of step with the present**: once the height of "cool technology", now slow, mechanical or obsolete. That is the same feeling as the street poet with a typewriter, and it is why the project keeps returning to an old flip-dot sign rather than a modern screen.

| | |
|---|---|
| ![](images/research_05.jpg) | ![](images/research_06.jpg) |
| **CRT monitors and retro screens.** A CRT was the other candidate display in the midterm idea; the curved glass and scanlines make the screen itself visible as an object. | **Obsolete personal electronics** (Walkman, calculators, pagers). Each had one job and a very physical interface: buttons, clicks, small segmented displays. |
| ![](images/research_07.jpg) | ![](images/research_08.jpg) |
| **Casio calculator watch vs. Apple Watch.** What counts as "cool tech" keeps changing; the older object now reads as charming precisely because it is limited. | **Transparent and neon objects.** Retro-tech that shows its insides, like a flip-dot sign that shows each disc turning. |

**What this meant for the design**

- Prefer a display whose *mechanism* is visible or audible.
- Keep the type blocky and grid-based (5×5 font in p5.js, `0xA7` font on the flip-dot), not smooth modern typography.
- Let limitation be part of the character: few characters per line, slow reveal, audible clicks.

Images are collected references from the web for study only; rights belong to their owners.
