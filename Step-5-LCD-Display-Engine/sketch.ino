
#include <Arduino.h>

#define NUM_CELLS 8

float cellVoltage[NUM_CELLS] = {
  4.15, 4.10, 4.05, 4.12,
    4.18, 4.08, 4.14, 4.11
    };

    enum BMSState {
      NORMAL,
        DEGRADED,
          FAILSAFE,
            SHUTDOWN
            };

            BMSState currentState = NORMAL;

            bool relayON = true;

            unsigned long lastCheck = 0;
            unsigned long recoveryStart = 0;

            const unsigned long CHECK_INTERVAL = 500;
            const unsigned long RECOVERY_TIME = 3000;

            String getStateName(BMSState state) {
              switch (state) {
                  case NORMAL: return "NORMAL";
                      case DEGRADED: return "DEGRADED";
                          case FAILSAFE: return "FAILSAFE";
                              case SHUTDOWN: return "SHUTDOWN";
                                }
                                  return "UNKNOWN";
                                  }

                                  void changeState(BMSState newState) {
                                    if (newState != currentState) {
                                        Serial.print("STATE CHANGE: ");
                                            Serial.print(getStateName(currentState));
                                                Serial.print(" -> ");
                                                    Serial.println(getStateName(newState));

                                                        currentState = newState;
                                                          }
                                                          }

                                                          void analyzeBattery() {
                                                            float minVoltage = cellVoltage[0];
                                                              float maxVoltage = cellVoltage[0];

                                                                for (int i = 1; i < NUM_CELLS; i++) {
                                                                    if (cellVoltage[i] < minVoltage)
                                                                          minVoltage = cellVoltage[i];

                                                                              if (cellVoltage[i] > maxVoltage)
                                                                                    maxVoltage = cellVoltage[i];
                                                                                      }

                                                                                        float imbalance = maxVoltage - minVoltage;

                                                                                          Serial.print("Voltage imbalance: ");
                                                                                            Serial.print(imbalance, 3);
                                                                                              Serial.println(" V");

                                                                                                // Critical cell voltage
                                                                                                  if (maxVoltage >= 4.25 || minVoltage <= 2.80) {
                                                                                                      relayON = false;
                                                                                                          changeState(SHUTDOWN);
                                                                                                              return;
                                                                                                                }

                                                                                                                  // Serious cell voltage
                                                                                                                    if (maxVoltage > 4.20 || minVoltage < 3.00) {
                                                                                                                        relayON = false;
                                                                                                                            recoveryStart = 0;
                                                                                                                                changeState(FAILSAFE);
                                                                                                                                    return;
                                                                                                                                      }

                                                                                                                                        // Minor imbalance
                                                                                                                                          if (imbalance > 0.080) {
                                                                                                                                              relayON = true;
                                                                                                                                                  recoveryStart = 0;
                                                                                                                                                      changeState(DEGRADED);
                                                                                                                                                          return;
                                                                                                                                                            }

                                                                                                                                                              // Recovery from a fault state
                                                                                                                                                                if (currentState == FAILSAFE ||
                                                                                                                                                                      currentState == DEGRADED) {

                                                                                                                                                                          if (recoveryStart == 0) {
                                                                                                                                                                                recoveryStart = millis();
                                                                                                                                                                                      Serial.println("Recovery verification started");
                                                                                                                                                                                          }

                                                                                                                                                                                              if (millis() - recoveryStart >= RECOVERY_TIME) {
                                                                                                                                                                                                    relayON = true;
                                                                                                                                                                                                          recoveryStart = 0;
                                                                                                                                                                                                                changeState(NORMAL);
                                                                                                                                                                                                                      Serial.println("Recovery verified");
                                                                                                                                                                                                                          }
                                                                                                                                                                                                                            }
                                                                                                                                                                                                                            }

                                                                                                                                                                                                                            void setup() {
                                                                                                                                                                                                                              Serial.begin(115200);
                                                                                                                                                                                                                                Serial.println("EV-BMS Fault State Machine Started");
                                                                                                                                                                                                                                }

                                                                                                                                                                                                                                void loop() {
                                                                                                                                                                                                                                  unsigned long now = millis();

                                                                                                                                                                                                                                    if (now - lastCheck >= CHECK_INTERVAL) {
                                                                                                                                                                                                                                        lastCheck = now;

                                                                                                                                                                                                                                            if (currentState != SHUTDOWN) {
                                                                                                                                                                                                                                                  analyzeBattery();
                                                                                                                                                                                                                                                      }

                                                                                                                                                                                                                                                          Serial.print("Current State: ");
                                                                                                                                                                                                                                                              Serial.println(getStateName(currentState));

                                                                                                                                                                                                                                                                  Serial.print("Relay: ");
                                                                                                                                                                                                                                                                      Serial.println(relayON ? "ON" : "OFF");
                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                        
