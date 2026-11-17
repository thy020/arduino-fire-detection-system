#ifndef FIRE_DETECTION_PROTOTYPES_H
#define FIRE_DETECTION_PROTOTYPES_H

#include <Arduino.h>
#include <RTClib.h>

// fire_detection.ino
void timerBlink();
void screenRefresh();
void alertTimerISR();
void processPendingInterrupts();

// sensors.ino
void initRTC();
void initBME680();
void initBH1750();
void takeMeasurement();
void updateSensorHistory();

// menu.ino
void isr_handler(int buttonIndex);
void isr_up();
void isr_down();
void isr_select();
void isr_back();
void processButtonFlags();
void showSensorScreen(int index);
void navigateSensorMenus(int direction);
void navigateMenu(int direction);
void selectMenuOption();
void goBack();

// alerts.ino
int  countExceededThresholds(String &msg);
void stopBuzzer();
void acknowledgeAlert();
void evaluateAlerts();
void updateBuzzer();
void drawAlertScreen();
void processAlertSystem();
void saveCriticalAlert(int exceededCount, const String &alertMsg);

// storage.ino
void initSD();
bool saveDataToSD();
void checkAutoSave();

// sdi12.ino
void initSDI12();
void handleSDI12Measurements();
void processSDI12Input();
void processSDI12Command(String input);
void sendMeasurementData(int idx);
void SDI12Send(String message);

// onewire_eeprom.ino
bool eepromWriteRow(uint8_t rowAddress, const uint8_t data[8]);
bool eepromRead(uint8_t address, uint8_t *buffer, uint8_t length);
void saveSDI12Address(char address);
void loadSDI12Address();

// watchdog.ino  (watchdogSetup() and WDT_Handler() are declared by the Due core)
void setupWatchdog();
void resetWatchdog();

// display.ino
void refreshCurrentScreen();
void redrawCurrentScreen();
void resetRefreshTimer();
void showSaveConfirmation(const char* msg1, const char* msg2);
void displayMainMenu();
void chosenOptionDraw(int option);
void displaySensorsMenu();
void drawLineGraph(float history[], int size, float minVal, float maxVal,
                   int x, int y, int width, int height, uint16_t color, int interval);
void timeAtBottom();
void displaySensorMenu(const char* title, float value, const char* unit, float* history,
                       uint16_t color, int minVal, int maxVal, int interval,
                       int titleX, int valueX);
void displayTemperatureMenu();
void displayHumidityMenu();
void displayPressureMenu();
void displayGasMenu();
void displayLightMenu();
void displayAllDataMenu();
void displayRTCMenu();
void displayTime(DateTime time, int x, int y, const char* prefix);
void drawAnalogClock(DateTime time, int centerX, int centerY, int radius);
void displayHelpMenu();
void displayTimeRange(const char* label, int hour, int minute, int second, int fieldOffset, int y);
void displaySavePeriodMenu();

// icons.ino
void drawClockIcon(int x, int y, bool isSelected);
void drawIcon(bool isSelected);
void selectAllIcon(bool isSelected);
void SDCardIcon(bool isSelected);

#endif