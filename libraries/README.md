# Bundled libraries

These are the exact library versions the sketch is built and tested with.
They're included so the project compiles the same way on any machine. In
particular, **SdFat is pre-configured for software SPI**.

| Folder | Library | Version | Licence | Upstream |
|---|---|---|---|---|
| `Adafruit_BME680_Library` | Adafruit BME680 Library | 2.0.5 | BSD-3-Clause | https://github.com/adafruit/Adafruit_BME680 |
| `Adafruit_BusIO` | Adafruit BusIO | 1.17.1 | MIT | https://github.com/adafruit/Adafruit_BusIO |
| `Adafruit_GFX_Library` | Adafruit GFX Library | 1.12.1 | BSD | https://github.com/adafruit/Adafruit-GFX-Library |
| `Adafruit_ST7735_and_ST7789_Library` | Adafruit ST7735 and ST7789 Library | 1.11.0 | MIT | https://github.com/adafruit/Adafruit-ST7735-Library |
| `Adafruit_Unified_Sensor` | Adafruit Unified Sensor | 1.1.15 | Apache-2.0 | https://github.com/adafruit/Adafruit_Sensor |
| `BH1750` | BH1750 (Christopher Laws) | 1.3.0 | MIT | https://github.com/claws/BH1750 |
| `DueTimer` | DueTimer | 1.4.7 | MIT | https://github.com/ivanseidel/DueTimer |
| `OneWire` | OneWire | 2.3.8 | MIT-style (see `OneWire.cpp`) | https://github.com/PaulStoffregen/OneWire |
| `RTClib` | RTClib (Adafruit) | 2.1.4 | MIT | https://github.com/adafruit/RTClib |
| `SdFat` | SdFat (Bill Greiman) | 2.2.2 **(modified)** | MIT | https://github.com/greiman/SdFat |

Each library keeps its original licence text, either as a LICENSE file in its
folder or in the source file headers.

## Modification

**SdFat** `src/SdFatConfig.h`:

```c
#define SPI_DRIVER_SELECT 2   // was 0 — enables SoftSpiDriver
```

The sketch needs this because the SD card is on bit-banged pins
(MISO D12, MOSI D11, SCK D13). A fresh SdFat from the Library Manager has
`0` and the sketch stops with a compile error that points here.

## How to use them

The Arduino IDE does **not** read a `libraries/` folder inside a project.
Use one of these:

**Arduino IDE.** Copy every folder in here into your sketchbook's `libraries`
folder, then restart the IDE:

| OS | Sketchbook libraries folder |
|---|---|
| Windows | `Documents\Arduino\libraries` |
| macOS | `~/Documents/Arduino/libraries` |
| Linux | `~/Arduino/libraries` |

If you already have any of these libraries installed, remove or rename
those copies first, especially SdFat. Otherwise the IDE may pick the
unmodified version.

**arduino-cli.** No copying needed:

```bash
arduino-cli compile --libraries ./libraries -b arduino:sam:arduino_due_x fire_detection
arduino-cli upload  -p <port> -b arduino:sam:arduino_due_x fire_detection
```
