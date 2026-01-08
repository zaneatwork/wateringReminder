/*
* Water reminder
* A little device to keep track of the last time plants were watered.
* Components:
* - Arduino Uno
* - 16x2 I2C LCD (Wired to pins SDA, SDC, GND, and VCC)
* - 2x Momentary push buttons (one button to reset the date and one for backlight on/off) (Wired to ground, D2, and D3 respectively)
* - Battery box for 3x AAA batteries (wired to GND and VCC)
*/

#include <stdio.h> 
#include <EEPROM.h>
#include <LiquidCrystal_I2C.h>

#define RESET_BUTTON_PIN 2
#define BACKLIGHT_BUTTON_PIN 3
#define DISPLAY_COLS 16
#define DISPLAY_ROWS 2
#define MS_PER_DAY 86400000UL
#define LOOP_CYCLE_TIME 1000 // a balance between power consumption and time resolution

LiquidCrystal_I2C lcd(0x27, DISPLAY_COLS, DISPLAY_ROWS);

unsigned long startTimestamp = 0;
unsigned long lastReset = 0;
bool backlightEnabled = false;

unsigned int msToDays(int timeInMs) {
  return timeInMs / MS_PER_DAY;
}

char* formatMillisecondsToTimestamp(unsigned long milliseconds, char* buffer, size_t bufferSize) {
    if (bufferSize < 16) { return NULL; }
    
    unsigned long seconds = milliseconds / 1000UL;
    unsigned long minutes = seconds / 60UL;
    unsigned long hours = minutes / 60UL;
    unsigned long days = hours / 24UL;
    
    seconds %= 60;
    minutes %= 60;
    hours %= 24;
    
    snprintf(buffer, bufferSize, "%02lud %02luh %02lum %02lus", 
             days, hours, minutes, seconds);
    
    return buffer;
}

void displayBootAnimation() {
  for (int i = 0; i < DISPLAY_COLS; i++) {
    lcd.scrollDisplayRight();
  }
  lcd.print("starting...");
  for (int i = 0; i < DISPLAY_COLS; i++) {
    lcd.scrollDisplayLeft();
    delay(300);
  }
  lcd.clear();
}

void updateLcdDisplay(unsigned long time) {
  if (time == startTimestamp) { return; }
  char timestamp[16];
  formatMillisecondsToTimestamp(time, timestamp, sizeof(timestamp));
  lcd.setCursor(0, 0);
  lcd.print("Last watered");
  lcd.setCursor(0, 1);
  lcd.print(timestamp);
}

void updateBacklightState() {
  if (digitalRead(BACKLIGHT_BUTTON_PIN) == LOW) {
    backlightEnabled = !backlightEnabled; 
  }

  if (backlightEnabled) {
    lcd.backlight();
  } else {
    lcd.noBacklight(); 
  }
}

void setup() {
  pinMode(RESET_BUTTON_PIN, INPUT_PULLUP);
  pinMode(BACKLIGHT_BUTTON_PIN, INPUT_PULLUP);
  lcd.init();
  displayBootAnimation();
  EEPROM.get(0, startTimestamp);

  Serial.begin(9600);
  Serial.print("Resumed with ");
  Serial.print(startTimestamp);
  Serial.println("ms");
}

void loop() {
  unsigned long currentTimestamp = millis();
  unsigned long timeSinceLastReset = currentTimestamp - lastReset;

  if (msToDays(timeSinceLastReset) > msToDays(startTimestamp)) {
    // Save to EEPROM (but not too often to preserve EEPROM life)
    EEPROM.put(0, timeSinceLastReset);
  }
  
  updateLcdDisplay(timeSinceLastReset); 
  updateBacklightState();
  startTimestamp = timeSinceLastReset;

  if (digitalRead(RESET_BUTTON_PIN) == LOW) {
    lastReset = currentTimestamp;
    startTimestamp = 0;
    EEPROM.put(0, startTimestamp);

    lcd.clear(); 
    lcd.setCursor(0, 1);
    lcd.print("Reset!");
  }

  delay(LOOP_CYCLE_TIME);
}