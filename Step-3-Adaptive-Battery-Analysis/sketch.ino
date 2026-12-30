
#include <Arduino.h>

#define NUM_CELLS 8

float cellVoltage[NUM_CELLS] = {
  4.15, 4.10, 4.05, 4.12,
    4.18, 4.08, 4.14, 4.11
    };

    // Simulated battery conditions
    float batterySoC = 65.0;
    float dischargeRate = 3.0;

    // Analysis variables
    float minVoltage, maxVoltage;
    float imbalance;
    float adaptiveThreshold;

    float previousImbalance = -1.0;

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

                                                      void calculateAdaptiveThreshold() {

                                                        adaptiveThreshold = 0.080;

                                                          if (batterySoC < 30) {
                                                              adaptiveThreshold += 0.010;
                                                                }

                                                                  if (batterySoC > 80) {
                                                                      adaptiveThreshold -= 0.010;
                                                                        }

                                                                          if (dischargeRate > 5.0) {
                                                                              adaptiveThreshold += 0.020;
                                                                                }
                                                                                }

                                                                                void displayBatteryStatus() {

                                                                                  Serial.println("\n===== EV-BMS ANALYSIS =====");

                                                                                    Serial.print("Battery SoC: ");
                                                                                      Serial.print(batterySoC);
                                                                                        Serial.println("%");

                                                                                          Serial.print("Discharge Rate: ");
                                                                                            Serial.print(dischargeRate);
                                                                                              Serial.println(" A");

                                                                                                Serial.print("Weakest Cell: ");
                                                                                                  Serial.println(weakestCell);

                                                                                                    Serial.print("Strongest Cell: ");
                                                                                                      Serial.println(strongestCell);

                                                                                                        Serial.print("Voltage Imbalance: ");
                                                                                                          Serial.print(imbalance, 3);
                                                                                                            Serial.println(" V");

                                                                                                              Serial.print("Adaptive Threshold: ");
                                                                                                                Serial.print(adaptiveThreshold, 3);
                                                                                                                  Serial.println(" V");

                                                                                                                    if (imbalance > adaptiveThreshold) {
                                                                                                                        Serial.println("Status: IMBALANCE WARNING");
                                                                                                                          } else {
                                                                                                                              Serial.println("Status: BALANCED");
                                                                                                                                }

                                                                                                                                  if (previousImbalance < 0) {
                                                                                                                                      Serial.println("Trend: Initial measurement");
                                                                                                                                        }
                                                                                                                                          else if (imbalance > previousImbalance + 0.001) {
                                                                                                                                              Serial.println("Trend: INCREASING");
                                                                                                                                                }
                                                                                                                                                  else if (imbalance < previousImbalance - 0.001) {
                                                                                                                                                      Serial.println("Trend: DECREASING");
                                                                                                                                                        }
                                                                                                                                                          else {
                                                                                                                                                              Serial.println("Trend: STABLE");
                                                                                                                                                                }

                                                                                                                                                                  previousImbalance = imbalance;

                                                                                                                                                                    Serial.println("==========================");
                                                                                                                                                                    }

                                                                                                                                                                    void setup() {

                                                                                                                                                                      Serial.begin(115200);

                                                                                                                                                                        Serial.println("EV-BMS Adaptive Engine Started");
                                                                                                                                                                        }

                                                                                                                                                                        void loop() {

                                                                                                                                                                          analyzeBattery();

                                                                                                                                                                            calculateAdaptiveThreshold();

                                                                                                                                                                              displayBatteryStatus();

                                                                                                                                                                                delay(2000);
                                                                                                                                                                                }
                                                                                                                                                                                
