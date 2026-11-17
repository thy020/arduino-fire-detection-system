#include <Wire.h>
#include <SPI.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include <BH1750.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SdFat.h>
#include <RTClib.h>
#include <OneWire.h>
#include <DueTimer.h>

#include "config.h"
#include "prototypes.h"

#if SPI_DRIVER_SELECT != 2
#error "Software SPI is required: set '#define SPI_DRIVER_SELECT 2' in libraries/SdFat/src/SdFatConfig.h"
#endif

// HARDWARE OBJECTS
Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);
Adafruit_BME680 bme;
BH1750 lightMeter(BH1750_I2C_ADDR);
RTC_DS3231 rtc;
OneWire ds(ONEWIRE_PIN);

SoftSpiDriver<SOFT_MISO_PIN, SOFT_MOSI_PIN, SOFT_SCK_PIN> softSpi;
#define SD_CONFIG SdSpiConfig(SD_CS_PIN, SHARED_SPI, SD_SCK_MHZ(0), &softSpi)
SdFs sd;
FsFile dataFile;
FsFile alertFile;
bool sdReady = false;

byte eepromRom[8] = DS28E07_ROM;

// SENSOR DATA
float temperature = 0, humidity = 0, pressure = 0, gasResistance = 0, lightIntensity = 0;
float tempHistory[GRAPH_POINTS] = {0};
float humidityHistory[GRAPH_POINTS] = {0};
float pressureHistory[GRAPH_POINTS] = {0};
float gasHistory[GRAPH_POINTS] = {0};
float lightHistory[GRAPH_POINTS] = {0};
int historyIndex = 0;

// SDI-12 STATE
String command;
char sensorAddress = DEFAULT_SDI12_ADDRESS;
bool measurementRequested = false;
bool measurementComplete = false;
unsigned long measurementTime = 0;
bool continuousMeasurement = false;
int continuousMeasurementType = -1;
unsigned long lastContinuousMeasurementTime = 0;

// MENU STATE
enum MenuState
{
  MAIN_MENU,
  SENSORS_MENU,
  TEMPERATURE_MENU,
  HUMIDITY_MENU,
  PRESSURE_MENU,
  GAS_MENU,
  LIGHT_MENU,
  ALL_DATA_MENU,
  RTC_MENU,
  SAVE_DATA_MENU,
  HELP_MENU,
  SAVE_PERIOD_MENU
};

MenuState currentMenu = MAIN_MENU;
int selectedOption = 0;
int mainMenuSelection = 0;
int sensorsMenuSelection = 0;

const MenuState SENSOR_MENUS[] = {
    TEMPERATURE_MENU, HUMIDITY_MENU, PRESSURE_MENU, GAS_MENU, LIGHT_MENU, ALL_DATA_MENU};

// BUTTON STATE
enu ButtonIndex{BTN_UP = 0, BTN_DOWN = 1, BTN_SELECT = 2, BTN_BACK = 3};
volatile bool buttonFlags[4] = {false, false, false, false};
volatile unsigned long lastInterruptTimes[4] = {0, 0, 0, 0};

// TIMER-DRIVEN FLAGS
inttimerLedState = LOW;
volatile bool ledBlinkPending = false;
volatile bool screenRefreshPending = false;
volatile bool alertCheckPending = false;
bool isRefreshing = false;

// ALERT STATE
strct AlertThresholds
{
  float tempHigh; // °C
  float humidityLow; // %RH
  float gasLow; // kΩ — smoke/VOCs lower the BME680 gas resistance
};
AlertThresholds thresholds = {TEMP_HIGH_C, HUMIDITY_LOW_PCT, GAS_LOW_KOHM};

bool criticalAlertActive = false;
int alertLevel = 0; // 0 = none, 1 = warning (1-2 indicators), 2 = critical (3)
bool alertFlashState = false;
unsigned long lastAlertFlash = 0;
bool alertSystemEnabled = true;
unsigned long alertDisableTime = 0;

bool buzzerActive = false;
bool buzzerState = false;
unsigned long lastBuzzerToggle = 0;

// AUTO-SAVE STATE
boo autoSaveEnabled = false;
int startHour = AUTOSAVE_START_H, startMinute = AUTOSAVE_START_M, startSecond = AUTOSAVE_START_S;
int endHour = AUTOSAVE_END_H, endMinute = AUTOSAVE_END_M, endSecond = AUTOSAVE_END_S;
int selectedTimeField = 0; // 0-2 start H:M:S, 3-5 end H:M:S, 6 on/off
unsigned long lastAutoSaveTime = 0;

// TIMER ISRs
voi timerBlink() { ledBlinkPending = true; }
void screenRefresh() { screenRefreshPending = true; }
void alertTimerISR() { alertCheckPending = true; }

// SETUP
voi setup()
{
  Serial.begin(SERIAL_BAUD);
  setupWatchdog();

  pinMode(TIMER_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  pinMode(PB1, INPUT_PULLUP);
  pinMode(PB2, INPUT_PULLUP);
  pinMode(PB3, INPUT_PULLUP);
  pinMode(PB4, INPUT_PULLUP);

  // Display first, so the other init steps can report status on screen
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(3);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(0, 5);
  tft.println("Initializing...");

  Wire.begin();

  initSD();
  resetWatchdog();
  initRTC();
  resetWatchdog();
  initBME680();
  resetWatchdog();
  initBH1750();
  resetWatchdog();
  initSDI12();
  resetWatchdog();
  loadSDI12Address();
  resetWatchdog();

  // Buttons
  attachInterrupt(digitalPinToInterrupt(PB1), isr_up, FALLING);
  attachInterrupt(digitalPinToInterrupt(PB2), isr_down, FALLING);
  attachInterrupt(digitalPinToInterrupt(PB3), isr_select, FALLING);
  attachInterrupt(digitalPinToInterrupt(PB4), isr_back, FALLING);

  // Hardware timers
  Timer0.attachInterrupt(timerBlink).start(LED_BLINK_PERIOD_US);
  Timer1.attachInterrupt(screenRefresh).start(SCREEN_REFRESH_PERIOD_US);
  Timer2.attachInterrupt(alertTimerISR).start(ALERT_CHECK_PERIOD_US);

  // Priorities are set AFTER attachInterrupt(): the Due core resets the PIO interrupt priorities to 0 the first time attachInterrupt() is called.
  // D2 is on PIOB; D3, D4, D5 are on PIOC.
  NVIC_SetPriority(PIOB_IRQn, ISR_BUTTON_PRIORITY);
  NVIC_SetPriority(PIOC_IRQn, ISR_BUTTON_PRIORITY);
  NVIC_SetPriority(TC0_IRQn, ISR_LED_PRIORITY); // Timer0
  NVIC_SetPriority(TC1_IRQn, ISR_SCREEN_PRIORITY); // Timer1
  NVIC_SetPriority(TC2_IRQn, ISR_ALERT_PRIORITY); // Timer2

  takeMeasurement(); // So the first screens show real values
  displayMainMenu();
}

// LOOP
voi loop()
{
  resetWatchdog();

  handleSDI12Measurements();
  checkAutoSave();
  processButtonFlags();
  processPendingInterrupts();
  processSDI12Input();
}

// Handle work flagged by the timer ISRs, highest priority first.
void processPendingInterrupts()
{
  // 1. Alert system (also samples the sensors every ALERT_CHECK_PERIOD_US)
  processAlertSystem();

  // 2. Heartbeat LED
  if (ledBlinkPending)
  {
    ledBlinkPending = false;
    timerLedState = !timerLedState;
    digitalWrite(TIMER_LED, timerLedState);
  }

  // 3. Screen refresh (skipped while the alert screen is showing)
  if (screenRefreshPending && !isRefreshing && !criticalAlertActive)
  {
    screenRefreshPending = false;
    isRefreshing = true;
    refreshCurrentScreen();
    isRefreshing = false;
  }
}
