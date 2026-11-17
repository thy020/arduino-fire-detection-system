# Wiring

All parts run at **3.3 V**. The Arduino Due's pins are **not 5 V tolerant**.

## Pin map

| Group | Signal | Due pin | Notes |
|---|---|---|---|
| Buttons | PB1 Up | D2 | INPUT_PULLUP, press connects to GND (PIOB interrupt) |
| | PB2 Down | D3 | PIOC interrupt |
| | PB3 Select | D4 | PIOC interrupt |
| | PB4 Back | D5 | PIOC interrupt |
| Outputs | Buzzer | D50 | Active buzzer, HIGH = on (use a transistor if it draws > 9 mA) |
| | Timer LED | D9 | Through a 330 Ω resistor |
| 1-Wire | DS28E07 data | D8 | 4.7 kΩ pull-up to 3.3 V |
| TFT ST7735 | CS | D10 | |
| | RST | D6 | |
| | DC (A0) | D7 | shared with DIRO |
| | SCLK | D13 | Shared with SD SCK |
| | MOSI (SDA) | D11 | Shared with SD MOSI |
| SD card | CS | A3 | |
| | MISO | D12 | |
| | MOSI | D11 | Shared with TFT |
| | SCK | D13 | Shared with TFT |
| I²C | SDA | D20 | BME680 (0x76), BH1750 (0x23), DS3231 (0x68) |
| | SCL | D21 | |
| SDI-12 | TX | D18 (TX1) | Serial1, 1200 baud, 7E1 |
| | RX | D19 (RX1) | |
| | DIRO | D7 | HIGH = receive, LOW = transmit |

## D7 conflict

`TFT_DC` and `DIRO` are both on D7:

- every TFT command/data write toggles D7, which flips the SDI-12 transceiver between transmit and receive;
- every SDI-12 reply drives D7 LOW then HIGH, which changes the TFT's DC line.

**Fix:** move the transceiver's direction pin to a free pin (D22–D53 are all free apart from D50), then change `#define DIRO` in `config.h`.

## Shared SPI bus

The TFT (Adafruit software SPI) and the SD card (SdFat `SoftSpiDriver`) both
bit-bang MOSI D11 and SCK D13. This is safe because each device has its own CS
line and only one is driven at a time.
