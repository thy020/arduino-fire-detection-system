// Button ISRs (debounced, only set flags)
voi isr_handler(int buttonIndex) {
  unsigned long now = millis();
  if (now - lastInterruptTimes[buttonIndex] > DEBOUNCE_MS) {
    buttonFlags[buttonIndex] = true;
    lastInterruptTimes[buttonIndex] = now;
  }
}

void isr_up() { isr_handler(BTN_UP); }
void isr_down() { isr_handler(BTN_DOWN); }
void isr_select() { isr_handler(BTN_SELECT); }
void isr_back() { isr_handler(BTN_BACK); }

// Handle UP, DOWN and BACK. SELECT is handled in processAlertSystem(),
// because it doubles as the alert-acknowledge button.
void processButtonFlags() {
  const int buttonPins[] = {PB1, PB2, PB3, PB4};
  const int handled[] = {BTN_UP, BTN_DOWN, BTN_BACK};

  for (int k = 0; k < 3; k++) {
    int i = handled[k];
    if (!buttonFlags[i]) continue;
    buttonFlags[i] = false;

    // Ignore navigation while the alert screen is up
    if (criticalAlertActive) continue;

    if (digitalRead(buttonPins[i]) == LOW) {
      switch (i) {
        case BTN_UP:   navigateMenu(-1); break;
        case BTN_DOWN: navigateMenu(1);  break;
        case BTN_BACK: goBack();         break;
      }
    }
    resetWatchdog();
    delay(50);
  }
}

// Navigation
voi showSensorScreen(int index) {
  switch (index) {
    case 0: displayTemperatureMenu(); break;
    case 1: displayHumidityMenu();    break;
    case 2: displayPressureMenu();    break;
    case 3: displayGasMenu();         break;
    case 4: displayLightMenu();       break;
    case 5: displayAllDataMenu();     break;
  }
}

void navigateSensorMenus(int direction) {
  sensorsMenuSelection = (sensorsMenuSelection + direction + 6) % 6;
  selectedOption = sensorsMenuSelection;
  currentMenu = SENSOR_MENUS[sensorsMenuSelection];
  showSensorScreen(sensorsMenuSelection);
  resetRefreshTimer();
}

void navigateMenu(int direction) {
  switch (currentMenu) {
    case MAIN_MENU:
      selectedOption = (selectedOption + direction + 4) % 4;
      chosenOptionDraw(selectedOption);
      break;

    case SENSORS_MENU:
      selectedOption = (selectedOption + direction + 6) % 6;
      displaySensorsMenu();
      break;

    case TEMPERATURE_MENU:
    case HUMIDITY_MENU:
    case PRESSURE_MENU:
    case GAS_MENU:
    case LIGHT_MENU:
    case ALL_DATA_MENU:
      navigateSensorMenus(direction);
      break;

    case RTC_MENU:
    case SAVE_DATA_MENU:
    case HELP_MENU:
      break;

    case SAVE_PERIOD_MENU:
      // PB1 decreases, PB2 increases the selected field
      switch (selectedTimeField) {
        case 0: startHour   = (startHour   - direction + 24) % 24; break;
        case 1: startMinute = (startMinute - direction + 60) % 60; break;
        case 2: startSecond = (startSecond - direction + 60) % 60; break;
        case 3: endHour     = (endHour     - direction + 24) % 24; break;
        case 4: endMinute   = (endMinute   - direction + 60) % 60; break;
        case 5: endSecond   = (endSecond   - direction + 60) % 60; break;
        case 6: autoSaveEnabled = !autoSaveEnabled; break;
      }
      displaySavePeriodMenu();
      break;
  }
}

void selectMenuOption() {
  resetWatchdog();

  switch (currentMenu) {
    case MAIN_MENU:
      mainMenuSelection = selectedOption;
      switch (selectedOption) {
        case 0: currentMenu = SENSORS_MENU;     displaySensorsMenu(); break;
        case 1: currentMenu = RTC_MENU;         displayRTCMenu(); resetRefreshTimer(); break;
        case 2: currentMenu = SAVE_PERIOD_MENU; selectedTimeField = 0; displaySavePeriodMenu(); break;
        case 3: currentMenu = HELP_MENU;        displayHelpMenu(); break;
      }
      break;

    case SAVE_PERIOD_MENU:
      autoSaveEnabled = !autoSaveEnabled;
      showSaveConfirmation("Saved! Autosave", autoSaveEnabled ? "is enabled" : "is disabled");
      displaySavePeriodMenu();
      break;

    case TEMPERATURE_MENU:
    case HUMIDITY_MENU:
    case PRESSURE_MENU:
    case GAS_MENU:
    case LIGHT_MENU:
      break;

    case ALL_DATA_MENU:
      Timer1.stop();
      if (saveDataToSD()) {
        showSaveConfirmation("Data Saved", "to SENSOR.CSV");
      } else {
        showSaveConfirmation("Save failed", "Check SD card");
      }
      displayAllDataMenu();
      resetRefreshTimer();
      break;

    case RTC_MENU:
      displayRTCMenu();
      resetRefreshTimer();
      break;

    case SENSORS_MENU:
      sensorsMenuSelection = selectedOption;
      currentMenu = SENSOR_MENUS[selectedOption];
      showSensorScreen(selectedOption);
      resetRefreshTimer();
      break;

    case HELP_MENU:
      displayHelpMenu();
      break;

    case SAVE_DATA_MENU:
      break;
  }
}

void goBack() {
  resetWatchdog();

  switch (currentMenu) {
    case MAIN_MENU:
      break;

    case SENSORS_MENU:
      currentMenu = MAIN_MENU;
      selectedOption = mainMenuSelection;
      displayMainMenu();
      break;

    case TEMPERATURE_MENU:
    case HUMIDITY_MENU:
    case PRESSURE_MENU:
    case GAS_MENU:
    case LIGHT_MENU:
    case ALL_DATA_MENU:
      currentMenu = SENSORS_MENU;
      selectedOption = sensorsMenuSelection;
      displaySensorsMenu();
      break;

    case RTC_MENU:
    case SAVE_DATA_MENU:
    case HELP_MENU:
      currentMenu = MAIN_MENU;
      selectedOption = mainMenuSelection;
      displayMainMenu();
      break;

    case SAVE_PERIOD_MENU:
      // BACK steps through the fields, then leaves the menu after the last one
      if (selectedTimeField < 6) {
        selectedTimeField++;
        displaySavePeriodMenu();
      } else {
        selectedTimeField = 0;
        currentMenu = MAIN_MENU;
        selectedOption = mainMenuSelection;
        displayMainMenu();
      }
      break;
  }
}
