# Web page plan: phone input *(not used in the final version)*

The plan before the Baconian cipher version: a visitor says one word into their phone, the laptop writes a short code poem around it, and the flip-dot sign shows the poem's readable words one by one. It was set aside because the five-character sign could not show the code poem itself (see [Process development](../#process-development-how-the-poem-is-shown)). It is kept here as the basis for phone input in a later version.

```
Phone (web page + keyboard dictation) ── hotspot Wi-Fi ── Laptop (poem_server.py) ── USB ── Pico ── flip-dot sign
```

## What `poem_server.py` does

- **Serves a phone page.** The visitor taps the box and uses the keyboard's 🎤 dictation to say one English word, so no microphone hardware is needed.
- **Writes a rule-based code poem.** Ten code "skeletons" (`while`, `if/else`, `try/catch`, `for (me in …)` …) are filled with the visitor's word plus a random verb, noun and value from small word lists. Each skeleton has a plain-English translation.
- **Chooses what the sign shows.** In `"words"` mode (the default) the sign shows only the readable words of the poem: the visitor's word, the verbs and the nouns, each at most 5 characters. The full code appears on the phone, highlighted as each word flips.
- **Sends each chunk to the Pico** as `T<text>` over USB serial, with timings for each chunk, the visitor's word and the end of the poem.

Example for **rain**:

```
try {
  leave(rain);
} catch (light) {
  break();
}
```
*I try to leave rain; when the light gets in the way, I break.*  
Sign: `leave` → `rain` → `light` → `break`

## Running it

1. Upload [`brightdot_scatter.ino`](../firmware/pico/brightdot_scatter/) to the Pico (it understands the `T` command).
2. Close the Arduino IDE Serial Monitor so the port is free.
3. Connect the laptop to the phone's hotspot.
4. `pip3 install pyserial`, then `python3 poem_server.py` (or `python3 poem_server.py --test` without the Pico, printing to the terminal).
5. Open the address shown in the terminal on the phone, e.g. `http://172.20.10.3:8000`.
