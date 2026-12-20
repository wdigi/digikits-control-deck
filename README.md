# DiGiKits Control Deck

Build a USB control deck with a Raspberry Pi Pico 2 and share your own firmware. The host computer runs the application. The microcontroller reads the controls and sends keyboard input. Start with four switches, then contribute a new layout or a hardware port.

**Prototype 0.1 · Pico 2 · MIT**
Both reference builds compile. Physical USB, switches and CAD integration are unverified. No complete PCB design is included.

## Firmware catalog

| Build | GP2 | GP3 | GP4 | GP5 | Use |
| --- | --- | --- | --- | --- | --- |
| [key-test](firmware/key-test/profile.h) | 1 | 2 | 3 | 4 | Check wiring in an empty text editor |
| [cad](firmware/cad/profile.h) | l | c | rect | di | Line, circle, rectangle and distance in a CAD command prompt |

The CAD profile assumes English shortcuts and a US keyboard layout. In LibreCAD, map `di` to `infodistance` before use. The factory shortcut can activate Divide. Verify every mapping in an empty drawing. Press Enter yourself to confirm the command. The deck sends text to the focused window and cannot identify the application.

**[Share a firmware variant](CONTRIBUTING.md)** · [Propose a module or report a problem](https://github.com/wdigi/digikits-control-deck/issues/new) · [Open a pull request](https://github.com/wdigi/digikits-control-deck/compare)

## Wire the four-button module

Use a Raspberry Pi Pico 2 with four normally open momentary switches. With USB unplugged, connect one side of each switch to its GPIO and the other side to common GND. Use GP2, GP3, GP4 and GP5 in order. The firmware enables internal pull-ups. No external voltage is needed on the switches. Use the board's USB connector and a data cable.

## Build and try it

Use PlatformIO Core with the platform revision pinned in [platformio.ini](platformio.ini). Install Git and a C++17 compiler for the host tests. First build downloads the toolchain.

```sh
git clone https://github.com/wdigi/digikits-control-deck.git
cd digikits-control-deck
sh tests/run.sh
pio run -e key-test
pio run -e cad
```

1. Review the source before flashing any keyboard firmware. Start with `.pio/build/key-test/firmware.uf2`.
2. Hold BOOTSEL while plugging the Pico 2 into USB. Release the button when the boot drive appears. Copy one UF2 for that board to the drive. The device reboots.
3. Focus a blank text file. Press and release the switches one at a time. Expect `1234`. Hold one key for two seconds and check for a single character. Reconnect with a button held and verify silence until released and pressed again.
4. Repeat with `.pio/build/cad/firmware.uf2`. Confirm `lcrectdi` in a blank editor before trying a CAD command prompt. If input is unexpected, unplug the deck. Reconnect using BOOTSEL to load a known build.

## Firmware flow

```mermaid
flowchart TD
    A[Start USB keyboard] --> B[Release keys and wait for idle]
    B --> C[Read four GPIO inputs]
    C --> D{Stable for 20 ms?}
    D -->|No| C
    D -->|Yes| E{Switch state}
    E -->|Released| F[Arm one press]
    F --> C
    E -->|Chord or unarmed| B
    E -->|Single armed press| G[Read profile text]
    G --> H[Type once and release keys]
    H --> B
```

[Deck.h](include/Deck.h) takes a pressed-bit mask and a wrapping millisecond clock. It returns an index from 0 to 3 or −1 for no event. A chord before a stable single press cancels input until all keys are up. A later second key cannot retract a previously typed command. [main.cpp](src/main.cpp) owns GPIO and USB. Profiles contain only the strings. Rotary, touch and navigation modules are future hardware ports.

## Verification

Host checks cover boot hold, bounce, press and release, chord suppression, clock rollover and profile character limits. Both environments built locally for `rpipico2` with PlatformIO Core 6.2.0 and Arduino-Pico commit `50815827e7a552ef29cc84f25ae8abed4553ffcf`. No board or production machine was connected for these tests.

[MIT license](LICENSE) for this project's source. Dependencies retain their own licenses.
