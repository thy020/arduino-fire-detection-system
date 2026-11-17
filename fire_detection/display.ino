// Timer1 refresh: only redraw screens that show live data.

void refreshCurrentScreen()
{
  static unsigned long lastCallTime = 0;
  unsigned long now = millis();
  if (now - lastCallTime < 500)
    return; // Avoid back-to-back redraws
  lastCallTime = now;

  switch (currentMenu)
  {
  case TEMPERATURE_MENU:
    displayTemperatureMenu();
    break;
  case HUMIDITY_MENU:
    displayHumidityMenu();
    break;
  case PRESSURE_MENU:
    displayPressureMenu();
    break;
  case GAS_MENU:
    displayGasMenu();
    break;
  case LIGHT_MENU:
    displayLightMenu();
    break;
  case ALL_DATA_MENU:
    displayAllDataMenu();
    break;
  case RTC_MENU:
    displayRTCMenu();
    break;
  default:
    break;
  }
}

// Redraw what menu is current (used after the alert screen).
void redrawCurrentScreen()
{
  switch (currentMenu)
  {
  case MAIN_MENU:
    displayMainMenu();
    break;
  case SENSORS_MENU:
    displaySensorsMenu();
    break;
  case TEMPERATURE_MENU:
    displayTemperatureMenu();
    break;
  case HUMIDITY_MENU:
    displayHumidityMenu();
    break;
  case PRESSURE_MENU:
    displayPressureMenu();
    break;
  case GAS_MENU:
    displayGasMenu();
    break;
  case LIGHT_MENU:
    displayLightMenu();
    break;
  case ALL_DATA_MENU:
    displayAllDataMenu();
    break;
  case RTC_MENU:
    displayRTCMenu();
    break;
  case HELP_MENU:
    displayHelpMenu();
    break;
  case SAVE_PERIOD_MENU:
    displaySavePeriodMenu();
    break;
  case SAVE_DATA_MENU:
    displayMainMenu();
    break;
  }
}

void resetRefreshTimer()
{
  screenRefreshPending = false;
  Timer1.stop();
  Timer1.start(SCREEN_REFRESH_PERIOD_US);
}

void showSaveConfirmation(const char *msg1, const char *msg2)
{
  tft.fillRect(30, 50, 100, 40, ST77XX_BLUE);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(35, 60);
  tft.println(msg1);
  tft.setCursor(35, 75);
  tft.println(msg2);
  delay(1000);
}

// ---------------------------------------------------------------------
//  Main menu
// ---------------------------------------------------------------------
void displayMainMenu()
{
  tft.fillScreen(ST7735_BLACK);
  tft.setCursor(27, 4);
  tft.setTextColor(ST7735_CYAN);
  tft.setTextSize(2);
  tft.print("MAIN MENU");

  chosenOptionDraw(selectedOption);
}

void chosenOptionDraw(int option)
{
  uint16_t colors[4];
  for (int i = 0; i < 4; i++)
    colors[i] = (option == i) ? ST77XX_YELLOW : ST77XX_WHITE;

  tft.setTextSize(1);

  tft.drawRoundRect(10, 25, 65, 44, 5, colors[0]);
  selectAllIcon(option == 0);
  tft.setCursor(10, 70);
  tft.setTextColor(option == 0 ? ST77XX_YELLOW : ST7735_CYAN);
  tft.print("All sensors");

  tft.drawRoundRect(85, 25, 65, 44, 5, colors[1]);
  drawClockIcon(98, 27, option == 1);
  tft.setCursor(109, 70);
  tft.setTextColor(option == 1 ? ST77XX_YELLOW : ST7735_CYAN);
  tft.print("RTC");

  tft.drawRoundRect(10, 80, 65, 40, 5, colors[2]);
  SDCardIcon(option == 2);
  tft.setCursor(12, 121);
  tft.setTextColor(option == 2 ? ST77XX_YELLOW : ST7735_CYAN);
  tft.print("Save to SD");

  tft.drawRoundRect(85, 80, 65, 40, 5, colors[3]);
  drawIcon(option == 3);
  tft.setCursor(105, 121);
  tft.setTextColor(option == 3 ? ST77XX_YELLOW : ST7735_CYAN);
  tft.print("Help");
}

// ---------------------------------------------------------------------
//  Sensors list
// ---------------------------------------------------------------------
void displaySensorsMenu()
{
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.setTextColor(ST77XX_CYAN);
  tft.println("MEASUREMENTS");

  const char *items[] = {
      "1. Temperature (C)",
      "2. Humidity (%)",
      "3. Pressure (hPa)",
      "4. Gas (KOhms)",
      "5. Light intensity (Lx)",
      "6. All data"};

  tft.setTextSize(1);
  for (int i = 0; i < 6; i++)
  {
    tft.setCursor(10, 35 + i * 15);
    tft.setTextColor(selectedOption == i ? ST77XX_YELLOW : ST77XX_WHITE);
    tft.println(items[i]);
  }

  tft.setCursor(10, 130);
  tft.setTextColor(ST77XX_GREEN);
  tft.print("SELECT: Choose");
  tft.setCursor(125, 130);
  tft.print("BACK");
}

// ---------------------------------------------------------------------
//  Single-sensor screens with history graph
// ---------------------------------------------------------------------
void drawLineGraph(float history[], int size, float minVal, float maxVal,
                   int x, int y, int width, int height, uint16_t color, int interval)
{
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);

  // Frame and axes
  tft.drawRect(x, y, width, height, ST77XX_WHITE);
  tft.drawFastHLine(x, y + height - 1, width, ST77XX_WHITE);
  tft.drawFastVLine(x, y, height, ST77XX_WHITE);

  // Y-axis ticks and labels
  int numIntervals = (maxVal - minVal) / interval;
  for (int i = 0; i <= numIntervals; i++)
  {
    float value = minVal + i * interval;
    int yPos = y + height - 1 - (height - 2) * i / numIntervals;
    tft.drawFastHLine(x - 3, yPos, 3, ST77XX_WHITE);

    String valueStr = String(int(value));
    tft.setCursor(x - 6 - valueStr.length() * 6, yPos - 3);
    tft.print(valueStr);
  }

  // Plot oldest -> newest, skipping empty (0) slots
  int startIdx = 0;
  while (startIdx < size && history[(historyIndex + startIdx) % size] == 0)
    startIdx++;
  if (startIdx >= size)
    return;

  int firstValidIdx = (historyIndex + startIdx) % size;
  int prevX = x + 1;
  int prevY = map(constrain(history[firstValidIdx], minVal, maxVal), minVal, maxVal, y + height - 2, y + 1);

  for (int i = startIdx + 1; i < size; i++)
  {
    int idx = (historyIndex + i) % size;
    if (history[idx] == 0)
      continue;

    int newX = x + 1 + map(i, 0, size - 1, 0, width - 3);
    int newY = map(constrain(history[idx], minVal, maxVal), minVal, maxVal, y + height - 2, y + 1);
    tft.drawLine(prevX, prevY, newX, newY, color);
    prevX = newX;
    prevY = newY;
  }
}

void timeAtBottom()
{
  displayTime(rtc.now(), 65, 115, "");
}

void displaySensorMenu(const char *title, float value, const char *unit, float *history,
                       uint16_t color, int minVal, int maxVal, int interval,
                       int titleX, int valueX)
{
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setCursor(titleX, 5);
  tft.setTextColor(ST77XX_CYAN);
  tft.println(title);

  tft.setCursor(valueX, 25);
  tft.setTextColor(ST77XX_YELLOW);
  tft.print(value, 1);
  tft.println(unit);

  drawLineGraph(history, GRAPH_POINTS, minVal, maxVal, 40, 45, 100, 60, color, interval);
  timeAtBottom();
}

//                                title          value           unit      history          colour          min  max   step  titleX valueX
void displayTemperatureMenu() { displaySensorMenu("TEMPERATURE", temperature, " C", tempHistory, ST77XX_RED, 0, 50, 10, 15, 50); }
void displayHumidityMenu() { displaySensorMenu("HUMIDITY", humidity, " %", humidityHistory, ST77XX_CYAN, 0, 100, 20, 35, 45); }
void displayPressureMenu() { displaySensorMenu("PRESSURE", pressure, " hPa", pressureHistory, ST77XX_MAGENTA, 0, 1500, 300, 35, 25); }
void displayGasMenu() { displaySensorMenu("GAS", gasResistance, " KOhms", gasHistory, ST77XX_GREEN, 0, 100, 20, 65, 20); }
void displayLightMenu() { displaySensorMenu("LIGHT", lightIntensity, " Lx", lightHistory, ST77XX_YELLOW, 0, 2000, 500, 55, 35); }

// ---------------------------------------------------------------------
//  All data
// ---------------------------------------------------------------------
void displayAllDataMenu()
{
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setCursor(35, 5);
  tft.setTextColor(ST77XX_CYAN);
  tft.println("ALL DATA");

  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);

  const char *labels[] = {"Temp: ", "Humidity: ", "Pressure: ", "Gas: ", "Light: "};
  const char *units[] = {" C", " %", " hPa", " KOhms", " Lx"};
  float values[] = {temperature, humidity, pressure, gasResistance, lightIntensity};

  for (int i = 0; i < 5; i++)
  {
    tft.setCursor(10, 30 + i * 15);
    tft.print(labels[i]);
    tft.print(values[i], 1);
    tft.println(units[i]);
  }

  DateTime now = rtc.now();
  tft.setCursor(10, 105);
  tft.print("Date: ");
  tft.print(now.year());
  tft.print('/');
  tft.print(now.month());
  tft.print('/');
  tft.print(now.day());

  displayTime(now, 10, 120, "Time: ");
}

// ---------------------------------------------------------------------
//  RTC
// ---------------------------------------------------------------------
void displayRTCMenu()
{
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 5);
  tft.setTextColor(ST77XX_CYAN);
  tft.println("CURRENT TIME");

  DateTime now = rtc.now();
  drawAnalogClock(now, 80, 60, 35);

  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(52, 105);
  tft.print(now.day());
  tft.print('/');
  if (now.month() < 10)
    tft.print('0');
  tft.print(now.month());
  tft.print('/');
  tft.print(now.year());

  displayTime(now, 56, 120, "");
}

void displayTime(DateTime time, int x, int y, const char *prefix)
{
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(x, y);
  tft.print(prefix);
  if (time.hour() < 10)
    tft.print('0');
  tft.print(time.hour());
  tft.print(':');
  if (time.minute() < 10)
    tft.print('0');
  tft.print(time.minute());
  tft.print(':');
  if (time.second() < 10)
    tft.print('0');
  tft.print(time.second());
}

void drawAnalogClock(DateTime time, int centerX, int centerY, int radius)
{
  tft.drawCircle(centerX, centerY, radius, ST77XX_WHITE);

  // Hour markers
  for (int h = 0; h < 12; h++)
  {
    float angle = h * 30 * PI / 180;
    int markerX = centerX + (radius - 2) * sin(angle);
    int markerY = centerY - (radius - 2) * cos(angle);
    if (h % 3 == 0)
      tft.fillCircle(markerX, markerY, 2, ST77XX_YELLOW);
    else
      tft.drawPixel(markerX, markerY, ST77XX_WHITE);
  }

  // Hands: hour, minute, second
  float angles[] = {
      (float)(((time.hour() % 12) * 30 + time.minute() * 0.5) * PI / 180),
      (float)(time.minute() * 6 * PI / 180),
      (float)(time.second() * 6 * PI / 180)};
  float lengths[] = {radius * 0.5f, radius * 0.7f, radius * 0.8f};
  uint16_t colors[] = {ST77XX_WHITE, ST77XX_GREEN, ST77XX_RED};

  for (int i = 0; i < 3; i++)
  {
    int handX = centerX + lengths[i] * sin(angles[i]);
    int handY = centerY - lengths[i] * cos(angles[i]);
    tft.drawLine(centerX, centerY, handX, handY, colors[i]);
  }
  tft.fillCircle(centerX, centerY, 3, ST77XX_WHITE);
}

// ---------------------------------------------------------------------
//  Help
// ---------------------------------------------------------------------
void displayHelpMenu()
{
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setCursor(20, 10);
  tft.setTextColor(ST77XX_CYAN);
  tft.println("HOW TO USE");

  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  const char *buttons[] = {"PB1: Up", "PB2: Down", "PB3: Select", "PB4: Back"};
  for (int i = 0; i < 4; i++)
  {
    tft.setCursor(20, 40 + i * 20);
    tft.println(buttons[i]);
  }
}

// ---------------------------------------------------------------------
//  Auto-save period
// ---------------------------------------------------------------------
void displayTimeRange(const char *label, int hour, int minute, int second, int fieldOffset, int y)
{
  tft.setCursor(10, y);
  tft.setTextColor(ST77XX_WHITE);
  tft.print(label);

  int times[] = {hour, minute, second};
  for (int i = 0; i < 3; i++)
  {
    tft.setTextColor(selectedTimeField == (fieldOffset + i) ? ST77XX_YELLOW : ST77XX_WHITE);
    if (times[i] < 10)
      tft.print("0");
    tft.print(times[i]);
    if (i < 2)
    {
      tft.setTextColor(ST77XX_WHITE);
      tft.print(":");
    }
  }
}

void displaySavePeriodMenu()
{
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setCursor(15, 5);
  tft.setTextColor(ST77XX_CYAN);
  tft.println("SAVE PERIOD");

  tft.setTextSize(1);
  tft.setCursor(10, 30);
  tft.setTextColor(ST77XX_WHITE);
  tft.println("Auto save: ");
  tft.setCursor(80, 30);
  tft.setTextColor(selectedTimeField == 6 ? ST77XX_YELLOW : (autoSaveEnabled ? ST77XX_GREEN : ST77XX_RED));
  tft.println(autoSaveEnabled ? "ON" : "OFF");

  displayTimeRange("From: ", startHour, startMinute, startSecond, 0, 45);
  displayTimeRange("To:   ", endHour, endMinute, endSecond, 3, 60);

  tft.setCursor(10, 75);
  tft.setTextColor(ST77XX_WHITE);
  tft.println(autoSaveEnabled ? "Auto save is active" : "Auto save is disabled");

  tft.setTextColor(ST77XX_GREEN);
  tft.setCursor(5, 100);
  tft.println("PB1: -  PB2: +  PB3: Save");
  tft.setCursor(5, 115);
  tft.println("PB4: Next Field/Back");
}
