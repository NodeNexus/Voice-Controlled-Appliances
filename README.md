# Voice controlled appliances

Say "turn on the light" to your phone and a relay clicks. It listens to sentences, not only to keywords.

**[Try it in your browser](https://nodenexus.github.io/Voice-Controlled-Appliances/)**

[![Voice controlled appliances, shown in its browser demo](https://nodenexus.github.io/Voice-Controlled-Appliances/preview.png)](https://nodenexus.github.io/Voice-Controlled-Appliances/)

## What it does

- Switches four relays by phrases such as "fan off" or "turn everything on".
- Listens to whole words only, so ordinary talk does not switch anything.
- Works with voice apps, terminal apps and single-letter buttons.
- Answers over Bluetooth, and suggests a phrase when it did not understand.

## Parts

- Arduino Uno
- HC-05 Bluetooth module
- 1 kΩ and 2 kΩ resistor
- 4-channel relay board

## Wiring

| Part | Pin | Board | Note |
|---|---|---|---|
| HC-05 | TXD | D2 |  |
| HC-05 | RXD | D3 | through a 1 kΩ / 2 kΩ divider, the module takes 3.3 V signals |
| Relay 1 | IN1 | D4 | light |
| Relay 2 | IN2 | D5 | fan |
| Relay 3 | IN3 | D6 | TV |
| Relay 4 | IN4 | D7 | socket |

HC-05 and relay board to 5 V, all grounds together.

## Build it

1. Open `VoiceControl.ino` in the Arduino IDE, choose the board **Arduino Uno** and upload.
2. Pair your phone with the HC-05 (the PIN is usually 1234 or 0000) and connect with a Bluetooth voice app.

It needs no extra libraries.

## Commands

| Send | What happens |
|---|---|
| `light`, `lamp`, `one` | Relay 1 |
| `fan`, `two` | Relay 2 |
| `tv`, `television`, `three` | Relay 3 |
| `socket`, `plug`, `four` | Relay 4 |
| `all`, `everything` | All four |
| `A to D`, `a to d` | Buttons: capital switches on, small switches off |

## Settings

At the top of `VoiceControl.ino`:

| Setting | Default | What it does |
|---|---|---|
| `DEVICE_WORDS` | see `voice_parser.h` | Change the words to match what is plugged in. |
| `RELAY_ON` | LOW | Use `HIGH` for relay boards that switch on a high signal. |

## Tested

The sketch compiles for the **Arduino Uno** (arduino:avr 1.8.8), and GitHub compiles it again on every push. The phrase rules live in `voice_parser.h` without any Arduino code. `tests/test_voice_parser.cpp` checks them on a computer. The code was rewritten in December 2026 and has not run on a real board since. Check the wiring and try it without a load first.

```bash
g++ -std=c++17 tests/test_voice_parser.cpp -o test_voice && ./test_voice
```

## Good to know

- Relays that switch mains voltage need an enclosure, a fuse and someone who knows mains wiring.
- The phone turns speech into text, so recognition is as good as the app you use.

## Licence

[MIT](LICENSE)
