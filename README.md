# Fire Detection Station (Arduino Due)

An environmental monitoring and fire-alert station built on the Arduino Due.
It reads temperature, humidity, pressure and gas resistance (BME680) plus
light level (BH1750), shows live values and history graphs on a 1.8" ST7735
TFT, raises a two-level fire alarm with a buzzer, logs data to an SD card, and
works as an **SDI-12 sensor** on a data-logger bus.

## Features

- **Menu UI** on a 160×128 TFT driven by four push buttons
- **Live graphs** of the last 40 readings for each sensor
- **Fire alerts**: three indicators (heat, dry air, smoke/VOCs)
  - 1–2 exceeded → **WARNING** (flashing yellow screen + buzzer)
  - all 3 exceeded → **CRITICAL** (flashing red screen + buzzer)
  - SELECT silences the alarm and snoozes alerts for 5 minutes
- **SD logging**: manual save (`SENSOR.CSV`), timed auto-save window, and an
  alert log (`ALERTS.CSV`)
- **Real-time clock** (DS3231) with an analogue clock screen
- **SDI-12 sensor** interface; its address is stored in a DS28E07 1-Wire EEPROM
- **Hardware timers** (DueTimer) with set interrupt priorities, and a watchdog

## Hardware

| Part | Purpose |
|---|---|
| Arduino Due | Microcontroller (3.3 V logic) |
| BME680 | Temperature, humidity, pressure, gas resistance (I²C, 0x76) |
| BH1750 | Light intensity (I²C, 0x23) |
| DS3231 RTC | Real-time clock (I²C) |
| ST7735 1.8" TFT | Display (SPI) |
| microSD module | Data logging (SPI) |
| DS28E07 | 1-Wire EEPROM for the SDI-12 address |
| SDI-12 transceiver | Half-duplex SDI-12 bus interface |
| 4 × push buttons | Up / Down / Select / Back |
| Active buzzer | Alarm |
| LED + resistor | Heartbeat |

## Wiring

| Function | Due pin |
|---|---|
| PB1 Up | D2 |
| PB2 Down | D3 |
| PB3 Select | D4 |
| PB4 Back | D5 |
| Buzzer | D50 |
| Timer LED | D9 |
| OneWire (DS28E07) | D8 |
| TFT CS | D10 |
| TFT RST | D6 |
| TFT DC | D7 |
| TFT SCLK | D13 |
| TFT MOSI | D11 |
| SD CS | A3 |
| SD MISO | D12 |
| SD MOSI | D11 |
| SD SCK | D13 |
| SDI-12 DIRO (direction) | D7 |
| SDI-12 UART | Serial1 (TX1 D18 / RX1 D19), 1200 baud 7E1 |
| I²C (BME680, BH1750, DS3231) | SDA D20 / SCL D21 |

Buttons use the internal pull-ups and go to GND when pressed.
The TFT and SD card share MOSI and SCK on bit-banged SPI, with separate chip-select lines.

> **Known issue:** `DIRO` and `TFT_DC` are both on **D7**. Display updates
> flip the SDI-12 transceiver direction, and SDI-12 transmissions drive the
> TFT's DC line. The sketch compiles with a warning until they are separated.
> Move DIRO to a free pin (for example D22) and change `DIRO` in `config.h`.

See [`docs/wiring.md`](docs/wiring.md) for more detail.

## Software setup

1. Install the **Arduino SAM Boards (32-bit ARM Cortex-M3)** core from the Boards Manager.
2. **Install the bundled libraries.** All ten libraries are in [`libraries/`](libraries/) at
   the versions this project is tested with. SdFat in there is already set up for
   software SPI.
   - **Arduino IDE:** copy every folder in `libraries/` into your sketchbook's
     `libraries` folder (`Documents/Arduino/libraries`), then restart the IDE.
     Remove any copies of the same libraries you already have, especially SdFat.
   - **arduino-cli:** nothing to copy, just pass `--libraries ./libraries` (see below).

   See [`libraries/README.md`](libraries/README.md) for versions, licences and the SdFat change.
3. Open `fire_detection/fire_detection.ino`. All the tabs open together.
4. In `config.h`, set **`DS28E07_ROM`** to your chip's 1-Wire ROM ID (every chip is different).
5. Choose **Tools → Board → Arduino Due (Programming Port)** and upload.

**arduino-cli:**

```bash
arduino-cli core install arduino:sam
arduino-cli compile --libraries ./libraries -b arduino:sam:arduino_due_x fire_detection
arduino-cli upload  -p <port> -b arduino:sam:arduino_due_x fire_detection
```

> **Using Library Manager versions instead?** They work too, but you must edit
> `SdFat/src/SdFatConfig.h` and change `#define SPI_DRIVER_SELECT 0` to `2`.
> If you forget, the sketch stops compiling with an error that points here.

## Configuration

Every setting is in [`fire_detection/config.h`](fire_detection/config.h):

| Setting | Default | Meaning |
|---|---|---|
| `TEMP_HIGH_C` | 50.0 °C | Temperature above this counts as a fire indicator |
| `HUMIDITY_LOW_PCT` | 20.0 % | Humidity below this counts as a fire indicator |
| `GAS_LOW_KOHM` | 10.0 kΩ | Gas resistance below this counts as a fire indicator (smoke lowers it) |
| `ALERT_TEST_MODE` | 0 | Set to 1 for thresholds that trip at room conditions (for demos) |
| `ALERT_CHECK_PERIOD_US` | 2 s | How often sensors are sampled and checked |
| `ALERT_SNOOZE_MS` | 5 min | How long alerts stay silenced after SELECT |
| `AUTOSAVE_INTERVAL_MS` | 10 s | Save interval inside the auto-save window |
| `RTC_SET_ON_EVERY_BOOT` | 0 | 1 = set the RTC to the compile time on every reset |
| `WDT_TIMEOUT_S` | 4 s | Watchdog timeout |

> Gas resistance depends heavily on the individual sensor and on how long it
> has warmed up. Watch `G=` on the Serial Monitor in clean air for a while,
> then set `GAS_LOW_KOHM` well below that.

## Using it

| Button | Main menu / lists | Sensor screens | SAVE PERIOD menu | During an alert |
|---|---|---|---|---|
| PB1 Up | Previous item | Previous sensor | Decrease field | — |
| PB2 Down | Next item | Next sensor | Increase field | — |
| PB3 Select | Open | *All data*: save to SD | Toggle auto-save | **Silence + snooze 5 min** |
| PB4 Back | Back | Back to list | Next field / exit | — |

**Main menu:** All sensors · RTC · Save to SD (auto-save window) · Help

## Data files

**`SENSOR.CSV`**
```
Date,Time,Temperature(C),Humidity(%),Pressure(hPa),Gas(kOhms),Light(lx)
2026/11/17,14:50:10,24.31,45.20,1012.84,85.12,320.00
```

**`ALERTS.CSV`**
```
Date,Time,ExceededCount,AlertLevel,Temperature(C),Humidity(%),Gas(kOhms),Details
2026/11/17,15:02:44,3,CRITICAL,62.4,14.8,6.2,HIGH TEMP (62.4C) LOW HUMIDITY (14.8%) SMOKE/VOC (6.2kOhm)
```

## SDI-12

Default address `0`; change it with `aAb!` (saved to EEPROM).
See [`docs/sdi12-commands.md`](docs/sdi12-commands.md).

| Command | Response |
|---|---|
| `?!` | `a` |
| `aI!` | `a14ENG20009123456789` |
| `aM!` | `a0035` (5 values ready in 3 s) |
| `aD5!` | `a+temp+hum+press+gas+light` |

## Project structure

```
libraries/               bundled third-party libraries (see libraries/README.md)
docs/                    wiring and SDI-12 reference
fire_detection/
├── fire_detection.ino   globals, setup(), loop()
├── config.h             pins, thresholds, timings  ← edit this
├── prototypes.h         function declarations
├── alerts.ino           fire alert logic, buzzer, ALERTS.CSV
├── display.ino          screens, menus, graphs
├── icons.ino            main-menu pixel icons
├── menu.ino             button ISRs and navigation
├── onewire_eeprom.ino   DS28E07 read/write
├── sdi12.ino            SDI-12 commands
├── sensors.ino          sensor init and measurement
├── storage.ino          SD logging and auto-save
└── watchdog.ino         watchdog timer
```

## License

MIT. See [LICENSE](LICENSE).
