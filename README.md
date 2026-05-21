# Deck — USB Macro Keyboard Firmware

Arduino firmware for a custom 12-key macro pad with rotary encoder, built around a **SparkFun Pro Micro** (ATmega32U4). Sends VSCode keyboard shortcuts over USB HID — no software driver needed.

## Hardware

| Component | Details |
|-----------|---------|
| MCU | SparkFun Pro Micro 16 MHz (ATmega32U4) |
| Buttons | 12× tactile switches (3 rows × 4 columns) |
| Encoder | KY-040 rotary encoder with push switch |

### Pinout

| Pin | Action |
|-----|--------|
| 2 | Build (`Ctrl+Shift+B`) |
| 3 | Debug F5 |
| 4 | Step Over F10 |
| 5 | Stop Debug (`Shift+F5`) |
| 6 | Toggle Terminal (Ctrl+\`) |
| 7 | Quick Open (`Ctrl+P`) |
| 8 | Command Palette (`Ctrl+Shift+P`) |
| 9 | Search in Files (`Ctrl+Shift+F`) |
| 10 | Toggle Comment (`Ctrl+/`) |
| 16 | Format Document (`Shift+Alt+F`) |
| 14 | Undo (`Ctrl+Z`) |
| 15 | Redo (`Ctrl+Shift+Z`) |
| A0 | Encoder CLK |
| A1 | Encoder DT |
| A2 | Encoder SW (toggle sidebar `Ctrl+B`) |

Encoder rotation: zoom in/out (`Ctrl+=` / `Ctrl+-`).

## Dependencies

- [PlatformIO](https://platformio.org/) — build system
- [HID-Project](https://github.com/NicoHood/HID) v2.8.4 — USB HID library

## Build & Flash

```bash
# Clone
git clone https://github.com/<your-username>/deck.git
cd deck

# Flash (connect Pro Micro via USB first)
pio run --target upload
```

## Customizing Shortcuts

Edit `src/main.cpp`. Each button maps to a callback:

```cpp
void actBuild() { combo(KEY_LEFT_CTRL, KEY_LEFT_SHIFT, KEY_B); }
```

`combo()` accepts up to 3 keycodes from the `KeyboardKeycode` enum (HID-Project).

## License

MIT — see [LICENSE](LICENSE).
