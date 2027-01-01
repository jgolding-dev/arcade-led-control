# Arcade LED Controller — Codex Project Guide

## Purpose and source of truth

This repository contains firmware for a custom two-player home arcade cabinet. A dedicated Raspberry Pi Pico handles addressable LED zones, player-input telemetry received over UART, a rotary encoder, a 0.96-inch SPI OLED, and USB HID consumer controls for PC volume.

Treat this file as a project map, not a replacement for inspecting source. The checked-in implementation, schematics, PCB, and component datasheets are authoritative. If this file conflicts with them, report the discrepancy rather than silently choosing one.

## Working rules

- Inspect relevant implementations and callers before changing code; follow data across files.
- For substantial work, first summarize current behavior, proposed changes, affected files, and hardware implications.
- Prefer small, reviewable changes. Preserve behavior unless the task explicitly requests otherwise.
- Do not change pin assignments, packet layout, LED indexes/counts, color order, timing, or hardware-facing behavior without explaining compatibility consequences. Ask before changes that could conflict with fabricated hardware or the two GP2040-CE sender boards.
- Never invent pin mappings, LED counts, protocol details, or electrical characteristics. Verify them in source, schematics/PCB, or authoritative datasheets.
- Do not claim a build/test passed unless you actually ran it and observed success.
- Do not discard user changes, run destructive Git commands, amend commits, or overwrite unrelated files without permission.
- Never put secrets or credentials in source files or this document.

## Build and test

- This is an Arduino-framework / PlatformIO project for Raspberry Pi Pico hardware. The project has previously used the `earlephilhower` Arduino-Pico core.
- Inspect `platformio.ini` before selecting an environment. Do not assume an environment name.
- Baseline build is normally `pio run` from the project root; report the exact environment and result.
- If PlatformIO/toolchain is unavailable, say so and provide reproducible commands. Do not claim a build succeeded.
- Compilation cannot validate physical behavior. For GPIO, UART, FastLED, HID, SPI, and timing changes, describe a bench test and required wiring.
- Preserve a known-good Git commit/build before hardware-facing changes.

## Architecture

- Two separate Raspberry Pi Pico gamepad boards run GP2040-CE and present USB HID gamepads to the PC (Player 1 and Player 2).
- A third Pico is the dedicated LED/controller board.
- The controller receives player-state packets over two UART RX connections.
- FastLED drives the addressable LED zones.
- A rotary encoder with pushbutton provides control/volume interaction.
- A 0.96-inch 128x64 monochrome SPI OLED is part of the control-panel interface.
- The controller also provides USB HID consumer controls for Windows volume. The desired longer-term behavior is to reflect actual Windows master-volume/mute state, not merely locally requested encoder changes. Verify whether this synchronization is implemented before relying on it.

## GPIO assignments (`pins.h`)

Treat `pins.h` as the current source of truth. These assignments were read from the supplied file:

| Function | GPIO |
|---|---:|
| Accent LED data | GP18 |
| Options button LEDs data | GP17 |
| Volume ring data | GP16 |
| Player 1 button LEDs data | GP28 |
| Player 1 joystick LEDs data | GP27 |
| Player 1 LS / DP / RS indicators | GP21 / GP19 / GP20 |
| Player 2 button LEDs data | GP26 |
| Player 2 joystick LEDs data | GP22 |
| Record button LED | GP6 |
| Player 2 LS / DP / RS indicators | GP8 / GP9 / GP10 |
| Player 1 UART RX | GP1 |
| Player 2 UART RX | GP5 |
| OLED SPI SCK / MOSI | GP2 / GP3 |
| OLED CS / DC / reset | GP0 / GP4 / GP6 |
| Rotary switch / DT / CLK | GP12 / GP13 / GP14 |
| Power LED signal input | GP15 |


`Pins::initPins()` configures LED outputs, OLED SPI pins, rotary inputs with pull-ups, and `PWR_LED_SIGNAL` with `INPUT_PULLUP`. Inspect initialization order and library pin configuration before changing it.

## UART packet contract (`input_protocol.h`)

The supplied header defines a packed 8-byte `InputPacket`:

| Offset | Field | Meaning |
|---:|---|---|
| 0 | `header` | `0xAA` |
| 1 | `header2` | `0x55` |
| 2 | `length` | Payload length; comment says 4 |
| 3 | `buttons_l` | Low eight button bits |
| 4 | `buttons_h` | High button bits |
| 5 | `joystick` | Four direction bits |
| 6 | `joystick_mode` | D-pad / left-stick / right-stick mode bits |
| 7 | `checksum` | Checksum byte |

Other definitions: `INPUT_HEADER1=0xAA`, `INPUT_HEADER2=0x55`, `MAX_PAYLOAD=16`, `INPUT_PACKET_SIZE=8`. Button, joystick, and joystick-mode flags are defined by `ButtonBit`, `JoystickBit`, and `JoystickModeBit`.

This header does not establish the checksum algorithm, UART baud rate, sender implementation, packet timeout, or exact length convention. Inspect both receiver and transmitter before changing the protocol. Maintain compatibility with both GP2040-CE sender firmwares.

## LED zones and animation model (`zone.h`)

Declared zone classes:
- `Options`
- `Player1`
- `Player2`
- `Accent`
- `Full` (composite of Player1, Player2, Options, Accent)
- `ControlPanel` (composite of Player1, Player2, Options)

The base `Zone` class owns shared animation state and operations such as animation type, brightness, idle/wake, zone-switch animation, and processing. Animation types include `CUSTOM`, `STATIC`, `COLOR_SHIFT`, `RAINBOW`, `FADE`, `OFF`, and `IDLE`. Custom modes include `RED_VS_BLUE` and `SF_TURBO`.

Actual LED counts, physical ordering/index maps, chipset types, color order, and FastLED registrations are not defined in `zone.h`. Find them in `led_layout.h`, `fastled_config.h`, zone implementation files, and setup code before changing mappings.

## Animation controller (`animation_controller.h`)

`AnimationController` owns the zone instances and a `VolumeIndicator`. It exposes setup, idle-state handling, zone/animation/brightness/modifier selection, animation processing, and LED-pin brightness control.

When changing rendering:
- Identify who owns each LED buffer.
- Avoid adding unnecessary `FastLED.show()` calls in individual subsystems if rendering is already centralized.
- `FastLED.setBrightness()` is global across registered controllers; do not change it casually or assume it affects only one zone.
- Ensure volume-ring rendering does not unintentionally affect other LED zones.

## Hardware details

- In the installed cabinet, addressable LEDs are powered from the PC PSU; 5V and 12V distribution and common ground are used. The 5V distribution has an inline fuse. Do not assume the Pico GPIO or USB connection should power LED loads.
- The controller PCB uses SN74AHCT125 buffers to translate 3.3V Pico data to 5V LED data. OE is active-low. Standard SOIC-14 pinout:
    - 1OE=1, 1A=2, 1Y=3
    - 2OE=4, 2A=5, 2Y=6
    - GND=7
    - 3Y=8, 3A=9, 3OE=10
    - 4Y=11, 4A=12, 4OE=13
    - VCC=14
- The volume-ring data line uses a 330-ohm series resistor near ring DIN and a 0-ohm link on the controller PCB output path.
- The volume ring is a 12-pixel Adafruit RGBW NeoPixel / SK6812-family ring with a separate data connection. Verify exact LED type, RGBW mode, color order, FastLED version, and driver configuration before changing it.
- Rotary encoder uses Mathertel RotaryEncoder. `FOUR3` latch mode was found reliable; `TW03` previously produced extra steps. Do not change without a reason and hardware test.
- OLED is an Adafruit 0.96-inch 128x64 monochrome SPI display. Verify library and actual reset wiring before changing initialization.

## Durable project goals (verify implementation)

- Keep gamepad input latency low; avoid unnecessary blocking in UART/input paths.
- Preserve stable Player 1 / Player 2 Windows device identity where possible; avoid unnecessary USB enumeration changes.
- LED controller should observe player button activity so idle behavior can respond.
- Idle timeout has historically been 15 minutes; inspect current constants before relying on this.
- Provide a GUI via the OLED display controlled by rotary input for LED settings rather than relying on increasingly complex button-combination macros.
- Intended encoder interaction:
    - Volume control mode (default)
        - rotate clockwise to increase volume
        - rotate counter-clockwise to decrease volume
        - short press to toggle mute
        - long press to enter LED control mode
    - LED control mode
        - rotate to navigate/adjust
        - short press to select
        - long press to exit a menu (go back)
        - extra long press to exit LED control mode and return to Volume control mode
        - automatically returns to volume control mode after some idle timeout
- Volume mode should remain convenient and ideally reflect actual Windows master-volume/mute state.
- Keep input acquisition, state/model logic, animation generation, and hardware output responsibilities clear.
- Reactive LED volume indicator which monitors Windows-side volume level and adjusts rotary LEDs in response to volume changes.
    - May implement additional rotary animations down the line

## Coding guidance

- Follow naming, formatting, and C++ conventions in nearby files.
- Prefer small classes and clear interfaces over broad rewrites.
- Avoid blocking delays in normal runtime paths, especially UART receive, input handling, encoder processing, and animation scheduling. Delays are acceptable in isolated diagnostic tests.
- Use rollover-safe unsigned elapsed-time comparisons with `millis()`.
- Keep ISR/callback work short; defer complex work to the main loop.
- Validate packet lengths and array indexes before accessing data.
- Avoid heap allocation in time-critical or long-running embedded paths unless existing design requires it.
- Keep FastLED buffer ownership and `show()` scheduling explicit.
- Comment non-obvious hardware assumptions and protocol/timing behavior; avoid comments that merely restate code.

## Bug-investigation approach

1. Reproduce or isolate the issue with the smallest useful test.
2. Identify the relevant GPIO, PCB net, IC pin, connector, and firmware path.
3. Separate software, PCB routing, soldering/crimping, power, and signal-integrity hypotheses.
4. Consult the datasheet for the exact fitted component and package.
5. Remember that a multimeter averages fast logic signals; use an oscilloscope or logic analyzer when waveform shape matters.
6. Do not declare a component defective from one static voltage measurement.
7. Record test conditions and results so later comparisons are meaningful.

## Documentation to add as the project grows

Prefer focused documents over turning this file into an encyclopedia:
- `docs/hardware/pinout.md` — verified pin and connector mappings.
- `docs/protocol/input-packet.md` — sender/receiver contract and checksum.
- `docs/led-layout.md` — LED counts, order, indexes, chipset, color order, and power zones.
- `docs/architecture.md` — modules, ownership, runtime flow, and rendering.
- `docs/testing.md` — build environments and repeatable hardware tests.

Update this file when durable decisions change. Remove stale guidance rather than accumulating contradictions.
