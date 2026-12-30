
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define NUM_CELLS 8

// LCD address 0x27, 16 columns and 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

float cellVoltage[NUM_CELLS] = {
  4.15, 4.10, 4.05, 4.12,
  4.18, 4.08, 4.14, 4.11
};

bool relayON = true;
bool faultActive = false;

unsigned long lastPageChange = 0;
unsigned long lastDisplayUpdate = 0;

const unsigned long PAGE_INTERVAL = 3000;
const unsigned long DISPLAY_INTERVAL = 250;

int currentPage = 0;
String previousLine1 = "";
String previousLine2 = "";

float getAverageVoltage() {
  float total = 0;

  for (int i = 0; i < NUM_CELLS; i++) {
    total += cellVoltage[i];
  }

  return total / NUM_CELLS;
}

float getImbalance() {
  float minimum = cellVoltage[0];
  float maximum = cellVoltage[0];

  for (int i = 1; i < NUM_CELLS; i++) {
    if (cellVoltage[i] < minimum) minimum = cellVoltage[i];
    if (cellVoltage[i] > maximum) maximum = cellVoltage[i];
  }

  return maximum - minimum;
}

void updateLCD(String line1, String line2) {
  if (line1 != previousLine1) {
    lcd.setCursor(0, 0);
    lcd.print("                ");
    lcd.setCursor(0, 0);
    lcd.print(line1.substring(0, 16));
    previousLine1 = line1;
  }

  if (line2 != previousLine2) {
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(line2.substring(0, 16));
    previousLine2 = line2;
  }
}

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  updateLCD("EV BATTERY BMS", "System Starting");
  delay(1500);

  previousLine1 = "";
  previousLine2 = "";
}

void loop() {
  unsigned long now = millis();

  // Immediate fault-screen override
  for (int i = 0; i < NUM_CELLS; i++) {
    if (cellVoltage[i] > 4.20 || cellVoltage[i] < 3.00) {
      faultActive = true;
      break;
    }
  }

  if (faultActive) {
    updateLCD("!!! BATTERY !!!", "VOLTAGE FAULT");
    return;
  }

  if (now - lastPageChange >= PAGE_INTERVAL) {
    lastPageChange = now;
    currentPage = (currentPage + 1) % 3;
  }

  if (now - lastDisplayUpdate >= DISPLAY_INTERVAL) {
    lastDisplayUpdate = now;

    if (currentPage == 0) {
      updateLCD("BMS PAGE 1/3",
                "Cells: 8 Relay:ON");
    }
    else if (currentPage == 1) {
      updateLCD("Average Voltage",
                String(getAverageVoltage(), 2) + " V");
    }
    else {
      updateLCD("Cell Imbalance",
                String(getImbalance(), 3) + " V");
    }
  }
}
