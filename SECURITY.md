# Security Policy

## Scope

This project is embedded firmware for a USB HID device. The attack surface is limited:

- **USB HID keystroke injection** — the device sends keystrokes to the connected host. A compromised or malicious build could send arbitrary keystrokes.
- **Supply chain** — the HID-Project library is a dependency; pin it via `platformio.ini` version lock.

There is no network stack, no OTA update mechanism, and no persistent storage.

## Reporting a Vulnerability

If you find a security issue (e.g., a build process that could silently modify key mappings, or a supply-chain concern), please report privately:

**Email:** escande.guillaume@gmail.com

Include:
- Description of the issue
- Steps to reproduce or proof of concept
- Potential impact

Response within **7 days**. Please do not open a public issue for security reports.

## Supported Versions

Only the latest commit on `main` is supported.
