void initRTC()
{
  if (!rtc.begin())
  {
    Serial.println("Couldn't find RTC");
    tft.println("RTC not found");
    delay(2000);
    return;
  }

#if RTC_SET_ON_EVERY_BOOT
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
#else
  // Only set the clock if the backup battery ran out; otherwise every reset would roll the time back to when the sketch was compiled
  if (rtc.lostPower())
  {
    Serial.println("RTC lost power - setting to compile time");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
#endif

  Serial.println("RTC initialized");
  tft.println("RTC OK");
}

void initBME680()
{
  if (!bme.begin(BME680_I2C_ADDR))
  {
    Serial.println("Could not find a valid BME680 sensor");
    tft.println("BME680 not found");
    delay(2000);
    return;
  }

  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setPressureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150); // 320 °C for 150 ms

  Serial.println("BME680 initialized");
  tft.println("BME680 OK");
}

void initBH1750()
{
  if (lightMeter.begin())
  {
    Serial.println("BH1750 initialized");
    tft.println("BH1750 OK");
  }
  else
  {
    Serial.println("Could not find a valid BH1750 sensor");
    tft.println("BH1750 not found");
    delay(2000);
  }
}

// Read every sensor into the global readings and append to the graph history
void takeMeasurement()
{
  resetWatchdog();

  if (!bme.performReading())
  {
    Serial.println("Failed to perform BME680 reading");
    return;
  }

  temperature = bme.temperature;
  humidity = bme.humidity;
  pressure = bme.pressure / 100.0; // Pa -> hPa
  gasResistance = bme.gas_resistance / 1000.0; // Ω  -> kΩ
  lightIntensity = lightMeter.readLightLevel();

  updateSensorHistory();

#if LOG_MEASUREMENTS
  Serial.print("T=");
  Serial.print(temperature);
  Serial.print("C  ");
  Serial.print("H=");
  Serial.print(humidity);
  Serial.print("%  ");
  Serial.print("P=");
  Serial.print(pressure);
  Serial.print("hPa  ");
  Serial.print("G=");
  Serial.print(gasResistance);
  Serial.print("kOhm  ");
  Serial.print("L=");
  Serial.print(lightIntensity);
  Serial.println("lx");
#endif
}

void updateSensorHistory()
{
  tempHistory[historyIndex] = temperature;
  humidityHistory[historyIndex] = humidity;
  pressureHistory[historyIndex] = pressure;
  gasHistory[historyIndex] = gasResistance;
  lightHistory[historyIndex] = lightIntensity;

  historyIndex = (historyIndex + 1) % GRAPH_POINTS;
}
