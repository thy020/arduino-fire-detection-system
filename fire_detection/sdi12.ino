void initSDI12()
{
  Serial1.begin(SDI12_BAUD, SERIAL_7E1);
  pinMode(DIRO, OUTPUT);
  digitalWrite(DIRO, HIGH); // HIGH = receive

  Serial.println("SDI-12 interface initialized");
  tft.println("SDI-12 initialized");
}

// Run measurements that SDI-12 commands have scheduled
void handleSDI12Measurements()
{
  if (measurementRequested && !measurementComplete && millis() >= measurementTime)
  {
    takeMeasurement();
    measurementComplete = true;
  }

  if (continuousMeasurement && millis() - lastContinuousMeasurementTime >= SDI12_CONTINUOUS_MS)
  {
    takeMeasurement();
    lastContinuousMeasurementTime = millis();
  }
}

// Collect bytes until the '!' terminator, then process the command
void processSDI12Input()
{
  resetWatchdog();
  if (!Serial1.available())
    return;

  int c = Serial1.read();
  if (c == '!')
  {
    Serial.print("Received command: ");
    Serial.println(command + "!");
    processSDI12Command(command);
    command = "";
  }
  else if (c != 0)
  { // Skip the break / start byte
    command += char(c);
  }
}

void processSDI12Command(String input)
{
  resetWatchdog();

  // Address query ?!
  if (input == "?")
  {
    SDI12Send(String(sensorAddress));
    return;
  }

  // Ignore commands for other sensors
  if (input.charAt(0) != sensorAddress)
    return;

  char cmd = input.charAt(1);
  int len = input.length();

  // Acknowledge active a!
  if (len == 1)
  {
    SDI12Send(String(sensorAddress));
    return;
  }

  // Change address aAb!
  if (cmd == 'A' && len == 3 && isalnum(input.charAt(2)))
  {
    sensorAddress = input.charAt(2);
    SDI12Send(String(sensorAddress));
    Serial.print("Address changed to: ");
    Serial.println(sensorAddress);
    saveSDI12Address(sensorAddress);
  }
  // Identification aI!
  else if (cmd == 'I' && len == 2)
  {
    SDI12Send(String(sensorAddress) + SDI12_IDENTIFICATION);
  }
  // Start measurement aM!  -> atttn (ready in 3 s, SDI12_VALUE_COUNT values)
  else if (cmd == 'M' && len == 2)
  {
    continuousMeasurement = false;
    continuousMeasurementType = -1;
    measurementRequested = true;
    measurementComplete = false;
    measurementTime = millis() + 3000;
    SDI12Send(String(sensorAddress) + "003" + String(SDI12_VALUE_COUNT));
  }
  // Send data aD0-9! or continuous aR0-9!
  else if ((cmd == 'D' || cmd == 'R') && len == 3 && isdigit(input.charAt(2)))
  {
    int idx = input.charAt(2) - '0';

    if (cmd == 'R')
    {
      continuousMeasurement = true;
      continuousMeasurementType = idx;
      takeMeasurement();
      measurementComplete = true;
      lastContinuousMeasurementTime = millis();
    }
    else
    {
      if (measurementRequested && !measurementComplete)
      {
        if (millis() >= measurementTime)
        {
          takeMeasurement();
          measurementComplete = true;
        }
        else
        {
          SDI12Send(String(sensorAddress)); // Not ready yet
          return;
        }
      }
      else if (!measurementComplete)
      {
        SDI12Send(String(sensorAddress)); // No measurement started
        return;
      }

      // Reset flags once a request beyond the available values is made
      if (idx >= SDI12_VALUE_COUNT && idx != 5)
      {
        measurementRequested = false;
        measurementComplete = false;
      }
    }

    sendMeasurementData(idx);
  }
  // Unknown command
  else
  {
    SDI12Send(String(sensorAddress));
  }
}

void sendMeasurementData(int idx)
{
  String response = String(sensorAddress);

  if (idx <= 4)
  {
    float values[] = {temperature, humidity, pressure, gasResistance, lightIntensity};
    response += "+" + String(values[idx], 2);
  }
  else if (idx == 5)
  {
    response += "+" + String(temperature, 2) + "+" + String(humidity, 2) +
                "+" + String(pressure, 2) + "+" + String(gasResistance, 2) +
                "+" + String(lightIntensity, 2);
  }

  SDI12Send(response);
}

void SDI12Send(String message)
{
  resetWatchdog();
  Serial.print("Sending: ");
  Serial.println(message);

  digitalWrite(DIRO, LOW); // Transmit
  delay(100);
  Serial1.print(message + "\r\n");
  Serial1.flush(); // Wait for transmission to finish
  Serial1.end();
  Serial1.begin(SDI12_BAUD, SERIAL_7E1);
  digitalWrite(DIRO, HIGH); // Back to receive
}
