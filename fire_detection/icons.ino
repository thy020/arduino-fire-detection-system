#define ICON_SIZE 40
#define ICON_COLOR ST77XX_WHITE

// RTC tile: clock face
void drawClockIcon(int x, int y, bool isSelected)
{
  uint16_t color = isSelected ? ST77XX_YELLOW : ICON_COLOR;
  int centerX = x + ICON_SIZE / 2;
  int centerY = y + ICON_SIZE / 2;
  int radius = ICON_SIZE / 2 - 5;

  tft.drawCircle(centerX, centerY, radius, color);
  tft.fillCircle(centerX, centerY, 2, color);

  for (int i = 0; i < 12; i++)
  {
    float angle = i * 30 * PI / 180.0;
    int x1 = centerX + (radius - 2) * sin(angle);
    int y1 = centerY - (radius - 2) * cos(angle);
    int x2 = centerX + radius * sin(angle);
    int y2 = centerY - radius * cos(angle);
    tft.drawLine(x1, y1, x2, y2, color);
  }

  float hourAngle = 10 * 30 * PI / 180.0;
  tft.drawLine(centerX, centerY,
               centerX + (radius * 0.5) * sin(hourAngle),
               centerY - (radius * 0.5) * cos(hourAngle), color);

  float minAngle = 2 * 30 * PI / 180.0;
  tft.drawLine(centerX, centerY,
               centerX + (radius * 0.7) * sin(minAngle),
               centerY - (radius * 0.7) * cos(minAngle), color);
}

// Help tile: light bulb
void drawIcon(bool isSelected)
{
  const int xOffset = 0, yOffset = 52;
  uint16_t outline = isSelected ? ST77XX_YELLOW : ST7735_WHITE;

  // Vertical runs: {x, yStart, yEnd}
  int outlineData[][3] = {
      {107, 39, 42}, {108, 37, 38}, {108, 43, 44}, {109, 34, 36}, {109, 45, 47}, {110, 32, 33}, {112, 51, 58}, {114, 62, 63}, {120, 62, 63}, {121, 50, 51}, {121, 59, 61}, {122, 51, 58}, {123, 45, 47}, {124, 32, 33}, {124, 43, 44}, {125, 34, 36}, {125, 45, 47}, {126, 37, 38}, {126, 43, 44}, {127, 39, 42}};
  for (auto &o : outlineData)
  {
    for (int y = o[1]; y <= o[2]; y++)
      tft.drawPixel(o[0] + xOffset, y + yOffset, outline);
  }

  // Single pixels: {x, y}
  int singleOutline[][2] = {
      {110, 48}, {111, 31}, {111, 49}, {112, 30}, {112, 49}, {113, 29}, {113, 50}, {113, 53}, {113, 56}, {113, 59}, {113, 60}, {113, 61}, {114, 29}, {114, 53}, {114, 56}, {114, 59}, {115, 28}, {115, 43}, {115, 48}, {115, 53}, {115, 56}, {115, 59}, {115, 64}, {116, 28}, {116, 43}, {116, 47}, {116, 49}, {116, 52}, {116, 55}, {116, 58}, {116, 64}, {117, 28}, {117, 44}, {117, 47}, {117, 49}, {117, 52}, {117, 55}, {117, 58}, {117, 65}, {118, 28}, {118, 44}, {118, 46}, {118, 50}, {118, 52}, {118, 55}, {118, 58}, {118, 64}, {119, 28}, {119, 44}, {119, 46}, {119, 50}, {119, 52}, {119, 55}, {119, 58}, {119, 64}, {120, 29}, {120, 45}, {120, 51}, {120, 54}, {120, 57}, {121, 29}, {121, 54}, {121, 57}, {122, 30}, {122, 49}, {123, 31}, {123, 49}, {124, 48}, {125, 49}};
  for (auto &p : singleOutline)
  {
    tft.drawPixel(p[0] + xOffset, p[1] + yOffset, outline);
  }
}

// "All sensors" tile: double tick
void selectAllIcon(bool isSelected)
{
  uint16_t tick = isSelected ? ST77XX_YELLOW : ST7735_WHITE;
  int offsetX = -1, offsetY = -52;

  // Horizontal lines
  for (int x = 29; x <= 46; x++)
  {
    tft.drawPixel(x + offsetX, 89 + offsetY, tick);
    tft.drawPixel(x + offsetX, 91 + offsetY, tick);
    tft.drawPixel(x + offsetX, 114 + offsetY, tick);
    tft.drawPixel(x + offsetX, 116 + offsetY, tick);
  }
  for (int x = 42; x <= 58; x++)
  {
    tft.drawPixel(x + offsetX, 82 + offsetY, tick);
    tft.drawPixel(x + offsetX, 84 + offsetY, tick);
  }
  for (int x = 53; x <= 58; x++)
  {
    tft.drawPixel(x + offsetX, 107 + offsetY, tick);
    tft.drawPixel(x + offsetX, 109 + offsetY, tick);
  }

  // Vertical runs: {x, yStart, yEnd}
  int complexData[][3] = {
      {24, 93, 112}, {25, 92, 92}, {25, 113, 113}, {26, 91, 91}, {26, 94, 111}, {26, 114, 114}, {27, 90, 90}, {27, 93, 93}, {27, 112, 112}, {27, 115, 115}, {28, 89, 89}, {28, 92, 92}, {28, 113, 113}, {28, 116, 116}, {29, 103, 104}, {30, 103, 105}, {31, 104, 106}, {32, 105, 107}, {33, 106, 108}, {34, 107, 109}, {35, 108, 110}, {36, 86, 87}, {36, 107, 109}, {37, 85, 85}, {37, 105, 108}, {38, 84, 84}, {38, 87, 87}, {38, 104, 106}, {39, 83, 83}, {39, 86, 86}, {39, 102, 105}, {40, 82, 82}, {40, 85, 85}, {40, 101, 103}, {41, 82, 82}, {41, 85, 85}, {41, 99, 102}, {42, 98, 100}, {43, 96, 99}, {44, 95, 97}, {45, 94, 96}, {46, 94, 95}, {47, 89, 89}, {47, 92, 92}, {47, 113, 113}, {47, 116, 116}, {48, 90, 90}, {48, 93, 93}, {48, 112, 112}, {48, 115, 115}, {49, 91, 91}, {49, 94, 111}, {49, 114, 114}, {50, 92, 92}, {50, 113, 113}, {51, 93, 112}, {63, 86, 105}};
  for (auto &c : complexData)
  {
    for (int y = c[1]; y <= c[2]; y++)
      tft.drawPixel(c[0] + offsetX, y + offsetY, tick);
  }

  // Single pixels: {x, y}
  int singlePixels[][2] = {
      {59, 82}, {59, 85}, {59, 106}, {59, 109}, {60, 83}, {60, 86}, {60, 105}, {60, 108}, {61, 84}, {61, 87}, {61, 88}, {61, 89}, {61, 90}, {61, 91}, {61, 92}, {61, 93}, {61, 94}, {61, 95}, {61, 96}, {61, 97}, {61, 98}, {61, 99}, {61, 100}, {61, 101}, {61, 102}, {61, 103}, {61, 104}, {61, 107}, {62, 85}, {62, 106}};
  for (auto &p : singlePixels)
  {
    tft.drawPixel(p[0] + offsetX, p[1] + offsetY, tick);
  }
}

// "Save to SD" tile: SD card
void SDCardIcon(bool isSelected)
{
  uint16_t sd = isSelected ? ST77XX_YELLOW : ST7735_WHITE;
  int offsetX = -75, offsetY = 0;

  // Main outline
  for (int x = 106; x <= 129; x++)
    tft.drawPixel(x + offsetX, 116 + offsetY, sd);
  for (int x = 111; x <= 129; x++)
    tft.drawPixel(x + offsetX, 82 + offsetY, sd);

  // Vertical runs: {x, yStart, yEnd}
  int verticalData[][3] = {
      {106, 87, 94}, {106, 97, 115}, {108, 87, 92}, {109, 87, 92}, {128, 90, 100}, {129, 82, 90}, {129, 93, 94}, {129, 100, 115}};
  for (auto &v : verticalData)
  {
    for (int y = v[1]; y <= v[2]; y++)
      tft.drawPixel(v[0] + offsetX, y + offsetY, sd);
  }

  // Contact pins
  int patternCols[] = {111, 112, 114, 115, 117, 118, 120, 121, 123, 124, 126, 127};
  for (int col : patternCols)
  {
    for (int y = 84; y <= 88; y++)
      tft.drawPixel(col + offsetX, y + offsetY, sd);
  }

  // "SD" lettering: {x, yStart, yEnd}
  int textData[][3] = {
      {115, 107, 109}, {115, 112, 113}, {116, 106, 110}, {116, 113, 114}, {117, 106, 107}, {117, 109, 111}, {117, 113, 114}, {118, 106, 107}, {118, 109, 111}, {118, 113, 114}, {119, 106, 107}, {119, 110, 114}, {122, 106, 114}, {123, 106, 114}, {125, 106, 108}, {125, 112, 114}, {126, 107, 113}, {127, 108, 112}};
  for (auto &t : textData)
  {
    for (int y = t[1]; y <= t[2]; y++)
      tft.drawPixel(t[0] + offsetX, y + offsetY, sd);
  }

  // Single pixels: {x, y}
  int singleSD[][2] = {
      {107, 86}, {107, 94}, {107, 95}, {107, 96}, {107, 97}, {108, 85}, {109, 84}, {110, 83}, {128, 82}, {124, 106}, {124, 107}, {124, 113}, {124, 114}, {120, 107}, {120, 108}, {120, 111}, {120, 112}, {120, 113}};
  for (auto &p : singleSD)
  {
    tft.drawPixel(p[0] + offsetX, p[1] + offsetY, sd);
  }
}
