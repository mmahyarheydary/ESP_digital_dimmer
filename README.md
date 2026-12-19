# ESP_digital_dimmer

AC phase-control smart dimmer firmware for ESP32 featuring hardware zero-crossing detection, opto-isolated TRIAC driving, SoftAP + mDNS control, and a built-in RTL web UI.

## Overview

This repository contains the firmware for an ESP32-based AC dimmer that operates in **Wi-Fi SoftAP mode** (`192.168.4.1`) with **mDNS** (`http://esp-smart-dimmer.local`) for devices that support local hostnames, while keeping the fallback IP accessible for Android clients that do not resolve `.local` addresses. Phase angles are derived from falling-edge zero-crossing interrupts and applied with non-blocking `micros()` timing so the HTTP server remains responsive.

## Hardware Architecture

| Subsystem | Components & Values | ESP32 Pin / Notes |
| :--- | :--- | :--- |
| **Zero-Crossing Detector (ZCD)** | Bridge rectifier + equivalent **16 kΩ (≥ 10 W)** series resistor + **PC817** optocoupler | `GPIO 27` (`INPUT_PULLUP`, `FALLING` ISR) |
| **TRIAC Driver Stage** | **MOC3021** opto-TRIAC, **150 Ω** LED series resistor, **330 Ω** gate resistor, **BT139** TRIAC | `GPIO 26` (50 µs gate pulse) |
| **Network & Control** | Built-in ESP32 Wi-Fi SoftAP + mDNS responder | AP: `ESP_Smart_Dimmer` / `http://esp-smart-dimmer.local` |

> **Mains Safety Notice:** This circuit interfaces directly with AC mains voltage. Perform all wiring, enclosure isolation, fuse protection, and bench testing with extreme caution and proper galvanic separation.

## Firmware & Timing Details

- **49 Power Levels (`0–48`):**
  - `0`: Output forced `LOW` (off).
  - `1–47`: Lookup table `dimmerDelaysUs[47]` mapping delays from `9700 µs` down to `5100 µs` after the falling ZCD edge.
  - `48`: Maximum power mode (`50 µs` delay, `50 µs` gate pulse).
- **Interrupt-Safe State:** `powerMode`, `fallingEdgeDetected`, and `resetTimersRequested` are guarded with `noInterrupts()` / `interrupts()` helpers (`getPowerModeSafe()`, `setPowerModeSafe()`).
- **Safe Daily Maintenance:** Tracks uptime via `millis()` with a `24UL * 60 * 60 * 1000` interval and only calls `ESP.restart()` when `powerMode == 0` and `triacPin` is `LOW`.

## Web Interface & HTTP Endpoints

The embedded HTML page (`indexHtml`) provides a slider (`0–48`), quick **Off (0)** and **Max (48)** buttons, and live delay readouts:

- `GET /` — Serves the web control UI.
- `GET /set?mode=<0..48>` — Updates the active dimming level.
- `GET /state` — Returns the current `powerMode` value.

## Setup & Usage

1. Open the sketch in Arduino IDE with **ESP32** board support installed (`WiFi.h`, `WebServer.h`, `ESPmDNS.h`).
2. Review `ap_ssid`, `ap_password`, `mdnsHost`, `zcdPin` (`27`), and `triacPin` (`26`) before flashing.
3. Flash to the ESP32 and monitor serial output at `115200` baud.
4. Connect to Wi-Fi **`ESP_Smart_Dimmer`** (password: `12345678`) and open **`http://esp-smart-dimmer.local`** or **`http://192.168.4.1`**.

## Repository Structure

- Firmware sketch (`.ino`) containing ZCD ISR, non-blocking phase scheduler, SoftAP/mDNS setup, and web server routes.
- Add schematic/PCB exports, enclosure photos, or a short test video to the repo if you want reviewers to verify layout clearances at a glance.
