#define ALERT_YELLOW ST77XX_YELLOW
#define ALERT_RED ST77XX_RED

int countExceededThresholds(String &msg)
{
  int count = 0;
  msg = "";

  if (temperature > thresholds.tempHigh)
  {
    count++;
    msg += "HIGH TEMP (" + String(temperature, 1) + "C) ";
  }
  if (humidity < thresholds.humidityLow)
  {
    count++;
    msg += "LOW HUMIDITY (" + String(humidity, 1) + "%) ";
  }
  if (gasResistance < thresholds.gasLow)
  {
    count++;
    msg += "SMOKE/VOC (" + String(gasResistance, 1) + "kOhm) ";
  }
  msg.trim();
  return count;
}

void stopBuzzer()
{
  digitalWrite(BUZZER, LOW);
  buzzerActive = false;
  buzzerState = false;
}

void acknowledgeAlert()
{
  criticalAlertActive = false;
  alertLevel = 0;
  stopBuzzer();
  alertSystemEnabled = false;
  alertDisableTime = millis();

  Serial.println("Alert acknowledged - alerts snoozed for " + String(ALERT_SNOOZE_MS / 60000UL) + " min");

  tft.fillScreen(ST77XX_BLUE);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(3);
  tft.setCursor(37, 37);
  tft.println("ALERT");
  tft.setCursor(54, 70);
  tft.println("OFF");
  resetWatchdog();
  delay(3000);
  resetWatchdog();

  currentMenu = MAIN_MENU;
  selectedOption = mainMenuSelection;
  displayMainMenu();
}

void evaluateAlerts()
{
  String msg;
  int exceeded = countExceededThresholds(msg);

  if (exceeded == 0)
  {
    if (criticalAlertActive)
    {
      criticalAlertActive = false;
      alertLevel = 0;
      stopBuzzer();
      Serial.println("Alert cleared - readings back to normal");
      redrawCurrentScreen();
    }
    return;
  }

  int newLevel = (exceeded >= 3) ? 2 : 1;
  if (!criticalAlertActive || alertLevel != newLevel)
  {
    Serial.println(String(newLevel == 2 ? "CRITICAL: " : "WARNING: ") + exceeded +
                   " indicator(s) exceeded - " + msg);
    criticalAlertActive = true;
    alertLevel = newLevel;
    buzzerActive = true;
    buzzerState = false;
    lastBuzzerToggle = millis();
    lastAlertFlash = 0; // Show the alert screen straight away
  }

  saveCriticalAlert(exceeded, msg);
}

void updateBuzzer()
{
  if (!(criticalAlertActive && buzzerActive))
  {
    if (buzzerActive || buzzerState)
      stopBuzzer();
    return;
  }

  unsigned long now = millis();
  if (buzzerState && now - lastBuzzerToggle >= BUZZER_ON_MS)
  {
    digitalWrite(BUZZER, LOW);
    buzzerState = false;
    lastBuzzerToggle = now;
  }
  else if (!buzzerState && now - lastBuzzerToggle >= BUZZER_OFF_MS)
  {
    digitalWrite(BUZZER, HIGH);
    buzzerState = true;
    lastBuzzerToggle = now;
  }
}

void drawAlertScreen()
{
  uint16_t color = (alertLevel == 1) ? ALERT_YELLOW : ALERT_RED;
  const char *text = (alertLevel == 1) ? "WARNING" : "CRITICAL";
  const char *desc = (alertLevel == 1) ? "Potential fire hazard" : "Fire detected!";

  tft.fillScreen(color);
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(3);
  tft.setCursor((alertLevel == 1) ? 19 : 10, 40);
  tft.println(text);

  tft.setTextSize(1);
  tft.setCursor((alertLevel == 1) ? 19 : 42, 70);
  tft.println(desc);

  // Show which readings tripped the alert
  int y = 95;
  if (temperature > thresholds.tempHigh)
  {
    tft.setCursor(5, y);
    tft.print("TEMP: ");
    tft.print(temperature, 1);
    tft.println(" C");
    y += 10;
  }
  if (humidity < thresholds.humidityLow)
  {
    tft.setCursor(5, y);
    tft.print("HUM:  ");
    tft.print(humidity, 1);
    tft.println(" %");
    y += 10;
  }
  if (gasResistance < thresholds.gasLow)
  {
    tft.setCursor(5, y);
    tft.print("GAS:  ");
    tft.print(gasResistance, 1);
    tft.println(" kOhms");
  }
}

void processAlertSystem()
{
  // 1. SELECT during an alert = acknowledge + snooze
  if (buttonFlags[BTN_SELECT] && criticalAlertActive)
  {
    buttonFlags[BTN_SELECT] = false;
    acknowledgeAlert();
    return;
  }

  // 2. Re-enable after the snooze period
  if (!alertSystemEnabled && millis() - alertDisableTime >= ALERT_SNOOZE_MS)
  {
    alertSystemEnabled = true;
    Serial.println("Alert system re-enabled");
  }

  // 3. Buzzer pattern
  updateBuzzer();

  // 4. Periodic sample + threshold check (Timer2)
  if (alertCheckPending)
  {
    alertCheckPending = false;
    takeMeasurement();
    if (alertSystemEnabled)
      evaluateAlerts();
  }

  // 5. Flash between the alert screen and the current menu
  if (criticalAlertActive && millis() - lastAlertFlash >= ALERT_FLASH_MS)
  {
    lastAlertFlash = millis();
    alertFlashState = !alertFlashState;
    if (alertFlashState)
      drawAlertScreen();
    else
      redrawCurrentScreen();
  }

  // 6. SELECT with no alert = normal menu action
  if (buttonFlags[BTN_SELECT] && !criticalAlertActive)
  {
    buttonFlags[BTN_SELECT] = false;
    if (digitalRead(PB3) == LOW)
      selectMenuOption();
  }
}

void saveCriticalAlert(int exceededCount, const String &alertMsg)
{
  if (!sdReady)
    return;

  if (!alertFile.open("ALERTS.CSV", O_RDWR | O_CREAT))
  {
    Serial.println("Error opening ALERTS.CSV");
    return;
  }

  if (alertFile.size() == 0)
  {
    alertFile.println("Date,Time,ExceededCount,AlertLevel,Temperature(C),Humidity(%),Gas(kOhms),Details");
  }
  else
  {
    alertFile.seekEnd();
  }

  DateTime now = rtc.now();
  char buffer[220];
  snprintf(buffer, sizeof(buffer), "%04d/%02d/%02d,%02d:%02d:%02d,%d,%s,%.1f,%.1f,%.1f,%s",
           now.year(), now.month(), now.day(), now.hour(), now.minute(), now.second(),
           exceededCount, (alertLevel == 1) ? "WARNING" : "CRITICAL",
           temperature, humidity, gasResistance, alertMsg.c_str());

  alertFile.println(buffer);
  alertFile.close();
  Serial.println("Alert logged to ALERTS.CSV");
}
