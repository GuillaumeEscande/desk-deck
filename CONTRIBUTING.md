# Contributing

## Prerequisites

- PlatformIO CLI or PlatformIO IDE extension
- SparkFun Pro Micro (or compatible ATmega32U4 board) for hardware testing

## Workflow

1. Fork the repo
2. Create a branch: `git checkout -b feat/my-change`
3. Make changes in `src/main.cpp`
4. Build: `pio run`
5. Flash and test on hardware
6. Commit and open a pull request

## Guidelines

- Keep `MacroButton` and `RotaryEncoder` classes self-contained — no global state inside them
- New shortcuts go in the appropriate row section (Build & Debug / Navigation / Editor)
- Debounce values (`debounceTime`, encoder timeout) are tuned for hardware — don't change without testing
- No external dependencies beyond HID-Project unless strictly necessary

## Pull Request Checklist

- [ ] Builds with `pio run` (no warnings added)
- [ ] Tested on real hardware (or clearly marked as untested)
- [ ] PR description explains what changed and why
