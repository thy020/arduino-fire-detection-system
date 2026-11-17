#ifndef FIRE_DETECTION_CONFIG_H
#define FIRE_DETECTION_CONFIG_H

#include <Arduino.h>

// Push buttons
#define PB1 2 // Up
#define PB2 3 // Down
#define PB3 4 // Select / acknowledge alert
#define PB4 5 // Back

// Outputs
#define BUZZER 50
#define TIMER_LED 9 

// 1-Wire bus (DS28E07 EEPROM — stores the SDI-12 address)
#define ONEWIRE_PIN 8

// TFT ST7735 
#define TFT_CS 10
#define TFT_RST 6
#define TFT_DC 7
#define TFT_SCLK 13
#define TFT_MOSI 11

// SD card
#define SD_CS_PIN A3
#define SOFT_MISO_PIN 12
#define SOFT_MOSI_PIN 11
#define SOFT_SCK_PIN 13

// SDI-12 interface
#define DIRO 7

// KNOWN ISSURE: DIRO and TFT_DC are both on D7. 
// Move DIRO to a free pin (e.g. D22) on the hardware, update the define above, and this warning disappears.
#if DIRO == TFT_DC
#warning "DIRO and TFT_DC share the same pin - SDI-12 and the display will interfere. See config.h."
#endif

// I2C ADDRESSES
#define BME680_I2C_ADDR 0x76
#define BH1750_I2C_ADDR 0x23

// DS28E07 1-WIRE EEPROM
#define DS28E07_ROM {0x2D, 0xDA, 0xC9, 0x67, 0x40, 0x00, 0x00, 0x2A}

// EEPROM row used to store the SDI-12 address 
#define EEPROM_SDI12_ROW 0x00

// FIRE ALERT THRESHOLDS
// Set ALERT_TEST_MODE to 1 to use thresholds that trip immediately at room conditions (handy for demonstrating the alarm).
#define ALERT_TEST_MODE 0

#if ALERT_TEST_MODE
#define TEMP_HIGH_C 10.0  // °C   — above this is a fire indicator
#define HUMIDITY_LOW_PCT 100.0 // %RH  — below this is a fire indicator
#define GAS_LOW_KOHM 1000.0 // kΩ   — below this is a fire indicator
#else
#define TEMP_HIGH_C 50.0
#define HUMIDITY_LOW_PCT 20.0
  // BME680 gas resistance FALLS when smoke / VOCs are present; Clean indoor air is typically 50–300 kΩ
#define GAS_LOW_KOHM 10.0
#endif

// TIMING
#define LED_BLINK_PERIOD_US 1000000UL // Timer0: heartbeat LED
#define SCREEN_REFRESH_PERIOD_US 6900000UL // Timer1: live screen refresh
#define ALERT_CHECK_PERIOD_US 2000000UL // Timer2: sample sensors + check thresholds

// Software timings
#define DEBOUNCE_MS 200UL
#define ALERT_FLASH_MS 1000UL
#define ALERT_SNOOZE_MS 300000UL
#define BUZZER_ON_MS 200UL
#define BUZZER_OFF_MS 800UL
#define AUTOSAVE_INTERVAL_MS 10000UL 
#define SDI12_CONTINUOUS_MS 1000UL

// Default auto-save window (can be changed from the SAVE PERIOD menu)
#define AUTOSAVE_START_H 14
#define AUTOSAVE_START_M 50
#define AUTOSAVE_START_S 0
#define AUTOSAVE_END_H 14
#define AUTOSAVE_END_M 55
#define AUTOSAVE_END_S 0

// INTERRUPT PRIORITIES (LOWER number = HIGHER priority)
#define ISR_ALERT_PRIORITY 0 // Timer2 — alert check (highest)
#define ISR_BUTTON_PRIORITY 1 // PIO — push buttons
#define ISR_LED_PRIORITY 2  // Timer0 — heartbeat LED
#define ISR_SCREEN_PRIORITY 3 // Timer1 — screen refresh (lowest)

// WATCHDOG
#define WDT_TIMEOUT_S 4 // Interrupt fires if loop() stalls this long

// SDI-12
#define DEFAULT_SDI12_ADDRESS '0'
#define SDI12_BAUD 1200
// aI! response after the address: ll cccccccc mmmmmm vvv xxx
// 14 = SDI-12 v1.4, ENG20009 = vendor, 123456 = model, 789 = version
#define SDI12_IDENTIFICATION "14ENG20009123456789"
#define SDI12_VALUE_COUNT 5 // temp, humidity, pressure, gas, light

// RTC
// 0 = only set the RTC to the compile time if it lost power (recommended)
// 1 = always set it to the compile time on every boot (old behaviour)
#define RTC_SET_ON_EVERY_BOOT 0

// DISPLAY / LOGGING
#define GRAPH_POINTS 40 // Points kept for each sensor graph
#define SERIAL_BAUD 9600
#define LOG_MEASUREMENTS 1 // 1 = print each measurement to Serial

#endif 