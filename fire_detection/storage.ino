void initSD()
{
  Serial.print("Initializing SD card... ");
  if (!sd.begin(SD_CONFIG))
  {
    sdReady = false;
    Serial.println("card failed or not present");
    tft.println("SD Card failed");
    delay(2000);
  }
  else
  {
    sdReady = true;
    Serial.println("OK");
    tft.println("SD Card OK");
  }
}

// Take a fresh reading and append it to SENSOR.CSV. Returns true on success
bool saveDataToSD()
{
  resetWatchdog();
  takeMeasurement();

  if (!sdReady)
  {
    Serial.println("SD card not available - data not saved");
    return false;
  }

  if (!dataFile.open("SENSOR.CSV", O_RDWR | O_CREAT))
  {
    Serial.println("Error opening SENSOR.CSV");
    return false;
  }

  if (dataFile.size() == 0)
  {
    dataFile.println("Date,Time,Temperature(C),Humidity(%),Pressure(hPa),Gas(kOhms),Light(lx)");
  }
  else
  {
    dataFile.seekEnd();
  }

  DateTime now = rtc.now();
  char dataString[200];
  snprintf(dataString, sizeof(dataString), "%04d/%02d/%02d,%02d:%02d:%02d,%.2f,%.2f,%.2f,%.2f,%.2f",
           now.year(), now.month(), now.day(),
           now.hour(), now.minute(), now.second(),
           temperature, humidity, pressure, gasResistance, lightIntensity);

  dataFile.println(dataString);
  dataFile.close();
  Serial.println("Data saved to SENSOR.CSV");
  return true;
}

// Save every AUTOSAVE_INTERVAL_MS while the RTC time is inside the window
void checkAutoSave()
{
  if (!autoSaveEnabled)
    return;

  DateTime now = rtc.now();
  long nowS = now.hour() * 3600L + now.minute() * 60L + now.second();
  long startS = startHour * 3600L + startMinute * 60L + startSecond;
  long endS = endHour * 3600L + endMinute * 60L + endSecond;

  bool inWindow;
  if (endS < startS)
  {
    inWindow = (nowS >= startS || nowS <= endS); // Window spans midnight
  }
  else
  {
    inWindow = (nowS >= startS && nowS <= endS);
  }

  if (inWindow && millis() - lastAutoSaveTime >= AUTOSAVE_INTERVAL_MS)
  {
    saveDataToSD();
    lastAutoSaveTime = millis();

    char buf[40];
    snprintf(buf, sizeof(buf), "Auto-save at %02d:%02d:%02d", now.hour(), now.minute(), now.second());
    Serial.println(buf);
  }
}
