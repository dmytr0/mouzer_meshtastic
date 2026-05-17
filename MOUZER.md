# MOUZER — DIY Meshtastic Node

ESP32-S3 Zero + Ebyte E22-400M30S (SX1268) + SH1107 128×128 OLED + KY-040 rotary encoder.

## Hardware

| Component | Model |
|---|---|
| MCU | Waveshare ESP32-S3 Zero (4 MB Flash, 2 MB PSRAM) |
| Radio | Ebyte E22-400M30S (SX1268, 30 dBm, 433 MHz) |
| Display | SH1107 128×128 I2C OLED |
| Input | KY-040 Rotary Encoder |

## Pinout

### Ebyte E22-400M30S (SPI)

| E22 Signal | ESP32-S3 GPIO | Wire color |
|---|---|---|
| RXEN | 17 | Violet |
| TXEN | 18 | Orange |
| NSS (CS) | 13 | Yellow |
| SCK | 12 | Red |
| MOSI | 11 | Blue |
| MISO | 10 | Green |
| NRST | 9 | Yellow |
| BUSY | 8 | Red |
| DIO1 | 7 | Blue |

### KY-040 Rotary Encoder

| Signal | ESP32-S3 GPIO | Wire color |
|---|---|---|
| SW (button) | 6 | Green |
| DT | 5 | Yellow |
| CLK | 4 | Blue |

### SH1107 OLED (I2C)

| Signal | ESP32-S3 GPIO | Wire color |
|---|---|---|
| SDA | 3 | Green |
| SCL | 2 | Yellow |

## Firmware Variant

**PlatformIO env:** `my-esp32s3-diy-oled`

Custom files in this repo (relative to firmware root):

```
variants/esp32s3/diy/my_esp32s3_diy_oled/
  variant.h         — pin definitions, radio type, display type
  pins_arduino.h    — Arduino SPI/I2C aliases
  platformio.ini    — build environment
boards/
  my-esp32s3-diy-oled.json   — board definition (4MB flash, 2MB QSPI PSRAM)
src/mesh/RadioInterface.cpp  — EU_433/UA_433 power limit raised to 30 dBm
userPrefs.jsonc              — device name MOUZER
```

### Key config notes

- Radio chip is **SX1268** (not SX1262) — E22-400M30S 400 MHz band uses SX1268
- `TCXO_OPTIONAL` required for SX1268 TCXO initialization path
- Board has 2 MB **QSPI** PSRAM (`memory_type: qio_qspi`), not OPI
- SX1262 register `0x0320` VERSION_STRING returns `"SX1268 V2F 2F02."` — verified in testing
- `SX126X_MAX_POWER 22` → SX1268 outputs 22 dBm → E22 PA outputs ~30 dBm

## Build

```bash
git clone git@github.com:dmytr0/mouzer_meshtastic.git
cd mouzer_meshtastic
git checkout mouzer-esp32s3-diy
git submodule update --init
pio run -e my-esp32s3-diy-oled
pio run -e my-esp32s3-diy-oled -t upload
```

## Post-flash Setup (Meshtastic app)

### 1. Radio

- **Region** → EU_433 or UA_433
- **Tx Power** → 30 dBm

### 2. Language

**Config** → **Display** → **Display language** → Ukrainian

### 3. Rotary Encoder (Canned Messages module)

The encoder is used for navigating the OLED menu. Configure via:

**Config** → **Module config** → **Canned messages**

| Setting | Value |
|---|---|
| Canned messages enabled | ✓ |
| Input broker Pin A (CLK) | 4 |
| Input broker Pin B (DT) | 5 |
| Input broker Pin Press (SW) | 6 |
| Input event Pin A | `CW` (clockwise) |
| Input event Pin B | `CCW` (counter-clockwise) |
| Input event Pin Press | `SELECT` |
| Rotary encoder enabled | ✓ |

After saving — reboot. The encoder scrolls through frames, press = select/action.

### 4. Button (SW on GPIO 6)

The encoder push button (SW, GPIO 6) also acts as the main hardware button:

| Press | Action |
|---|---|
| Short press | Next screen frame |
| Long press (2 s) | Toggle backlight / send position |
| Double press | Toggle mute |

No additional configuration needed — `BUTTON_PIN 6` is set at compile time.

## Updating from Upstream Meshtastic

```bash
git fetch upstream
git checkout mouzer-esp32s3-diy
git rebase upstream/master
git push origin mouzer-esp32s3-diy --force-with-lease
```
