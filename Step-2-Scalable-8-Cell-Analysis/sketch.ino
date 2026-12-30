
#include <Arduino.h>

#define NUM_CELLS 8

float cellVoltage[NUM_CELLS] = {
  4.15, 4.10, 4.05, 4.12,
    4.18, 4.08, 4.14, 4.11
    };

    float minVoltage, maxVoltage, imbalance;
    int weakestCell, strongestCell;

    void analyzeBattery() {
      minVoltage = maxVoltage = cellVoltage[0];
        weakestCell = strongestCell = 1;

          for (int i = 1; i < NUM_CELLS; i++) {
              if (cellVoltage[i] < minVoltage) {
                    minVoltage = cellVoltage[i];
                          weakestCell = i + 1;
                              }

                                  if (cellVoltage[i] > maxVoltage) {
                                        maxVoltage = cellVoltage[i];
                                              strongestCell = i + 1;
                                                  }
                                                    }

                                                      imbalance = maxVoltage - minVoltage;
                                                      }

                                                      void setup() {
                                                        Serial.begin(115200);
                                                          Serial.println("EV-BMS Scalable Engine Started");
                                                          }

                                                          void loop() {
                                                            analyzeBattery();

                                                              Serial.println("\n--- EV BATTERY REPORT ---");
                                                                Serial.print("Total Cells: ");
                                                                  Serial.println(NUM_CELLS);

                                                                    for (int i = 0; i < NUM_CELLS; i++) {
                                                                        Serial.print("Cell ");
                                                                            Serial.print(i + 1);
                                                                                Serial.print(": ");
                                                                                    Serial.print(cellVoltage[i], 3);
                                                                                        Serial.println(" V");
                                                                                          }

                                                                                            Serial.print("Weakest Cell: ");
                                                                                              Serial.println(weakestCell);

                                                                                                Serial.print("Strongest Cell: ");
                                                                                                  Serial.println(strongestCell);

                                                                                                    Serial.print("Voltage Imbalance: ");
                                                                                                      Serial.print(imbalance, 3);
                                                                                                        Serial.println(" V");

                                                                                                          delay(2000);
                                                                                                          }
                                                                                                          
