
#include <Arduino.h>

#define NUM_CELLS 4

float cellVoltage[NUM_CELLS] = {
  4.15, 4.10, 4.05, 4.12
};

float minVoltage = 0;
float maxVoltage = 0;
float imbalance = 0;

void analyzeBattery() {

  minVoltage = cellVoltage[0];
  maxVoltage = cellVoltage[0];

  for (int i = 0; i < NUM_CELLS; i++) {

    if (cellVoltage[i] < minVoltage) {
      minVoltage = cellVoltage[i];
    }

    if (cellVoltage[i] > maxVoltage) {
      maxVoltage = cellVoltage[i];
    }
  }

  imbalance = maxVoltage - minVoltage;
}

void setup() {
  Serial.begin(115200);
  Serial.println("EV-BMS Starting...");
}

void loop() {

  analyzeBattery();

  Serial.println("\n--- BATTERY STATUS ---");

  for (int i = 0; i < NUM_CELLS; i++) {
    Serial.print("Cell ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(cellVoltage[i], 2);
    Serial.println(" V");
  }

  Serial.print("Weakest Cell: ");
  Serial.print(minVoltage, 2);
  Serial.println(" V");

  Serial.print("Strongest Cell: ");
  Serial.print(maxVoltage, 2);
  Serial.println(" V");

  Serial.print("Voltage Imbalance: ");
  Serial.print(imbalance, 3);
  Serial.println(" V");

  delay(2000);
}
