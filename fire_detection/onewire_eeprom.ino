#define DS_WRITE_SCRATCHPAD  0x0F
#define DS_READ_SCRATCHPAD   0xAA
#define DS_COPY_SCRATCHPAD   0x55
#define DS_READ_MEMORY       0xF0

// Write one aligned 8-byte row. Returns true if the device confirmed the copy.
bool eepromWriteRow(uint8_t rowAddress, const uint8_t data[8]) {
  // 1. Write scratchpad
  if (!ds.reset()) return false;
  ds.select(eepromRom);
  ds.write(DS_WRITE_SCRATCHPAD);
  ds.write(rowAddress);   // TA1
  ds.write(0x00);         // TA2
  for (int i = 0; i < 8; i++) ds.write(data[i]);

  // 2. Read scratchpad back and collect the authorisation bytes
  if (!ds.reset()) return false;
  ds.select(eepromRom);
  ds.write(DS_READ_SCRATCHPAD);
  uint8_t ta1 = ds.read();
  uint8_t ta2 = ds.read();
  uint8_t es  = ds.read();
  for (int i = 0; i < 8; i++) {
    if (ds.read() != data[i]) {
      Serial.println("EEPROM scratchpad verify failed");
      return false;
    }
  }

  // 3. Copy scratchpad to EEPROM (keep the bus powered during programming)
  if (!ds.reset()) return false;
  ds.select(eepromRom);
  ds.write(DS_COPY_SCRATCHPAD);
  ds.write(ta1);
  ds.write(ta2);
  ds.write(es, 1);
  delay(15); // tPROG is 10 ms max
  ds.depower();

  uint8_t status = ds.read(); // 0xAA = copy completed
  ds.reset();
  return status == 0xAA;
}

bool eepromRead(uint8_t address, uint8_t *buffer, uint8_t length) {
  if (!ds.reset()) return false;
  ds.select(eepromRom);
  ds.write(DS_READ_MEMORY);
  ds.write(address); // TA1
  ds.write(0x00); // TA2
  for (int i = 0; i < length; i++) buffer[i] = ds.read();
  ds.reset();
  return true;
}

void saveSDI12Address(char address) {
  uint8_t row[8] = {'S', 'D', 'I', (uint8_t)address, 0, 0, 0, 0};
  Serial.println("Writing SDI-12 address to EEPROM");
  if (eepromWriteRow(EEPROM_SDI12_ROW, row)) {
    Serial.println("EEPROM write OK");
  } else {
    Serial.println("EEPROM write FAILED");
  }
}

// Load the address saved by saveSDI12Address(), or keep the default
void loadSDI12Address() {
  Serial.println("Reading SDI-12 address from EEPROM");
  uint8_t row[8];

  if (!eepromRead(EEPROM_SDI12_ROW, row, 8)) {
    Serial.println("No EEPROM found, using default address: " + String(sensorAddress));
    return;
  }

  if (row[0] == 'S' && row[1] == 'D' && row[2] == 'I' && isalnum(row[3])) {
    sensorAddress = (char)row[3];
    Serial.println("Loaded address from EEPROM: " + String(sensorAddress));
  } else {
    Serial.println("No saved address in EEPROM, using default: " + String(sensorAddress));
  }

  Serial.println("SDI-12 address: " + String(sensorAddress));
}
