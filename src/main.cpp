#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

// Hardware configuration
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Battery monitoring configuration
const int BATTERY_PIN = A0;
const float BATTERY_MAX = 4.2;      // LiPo fully charged
const float BATTERY_MIN = 3.0;      // LiPo cutoff voltage
const float BATTERY_LOW = 3.3;      // Low battery warning
const float BATTERY_CRITICAL = 3.1; // Critical battery warning

// Screen cycling configuration
const unsigned long SCREEN_INTERVAL = 3000; // Switch screens every 3 seconds
unsigned long lastScreenSwitch = 0;
int currentScreen = 0; // 0 = Welcome, 1 = Battery Monitor

// Button PIN configuration
const int BUTTON1_PIN = 2;  // D2 on Arduino Nano
const int BUTTON2_PIN = 3;  // D3 on Arduino Nano

// Button debouncing configuration
const unsigned long DEBOUNCE_DELAY = 50; // 50ms debounce time
unsigned long lastDebounceTime1 = 0;
unsigned long lastDebounceTime2 = 0;
int lastButton1State = HIGH;
int lastButton2State = HIGH;
int button1State = HIGH;
int button2State = HIGH;

// Debounced button reading function
// Returns true if button was just pressed (transition from HIGH to LOW)
bool readButtonPress(int buttonPin, int &lastState, int &currentState, unsigned long &lastDebounceTime) {
  int reading = digitalRead(buttonPin);
  bool buttonPressed = false;

  // Check if button state changed
  if (reading != lastState) {
    lastDebounceTime = millis(); // Reset debounce timer
  }

  // If enough time has passed, accept the reading
  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    // If state has changed
    if (reading != currentState) {
      currentState = reading;

      // Button was just pressed (went from HIGH to LOW)
      if (currentState == LOW) {
        buttonPressed = true;
      }
    }
  }

  lastState = reading;
  return buttonPressed;
}

// Function to read battery voltage
float readBatteryVoltage() {
  int rawValue = analogRead(BATTERY_PIN);
  // Convert ADC reading to voltage (5V reference, 10-bit ADC)
  float voltage = (rawValue / 1023.0) * 5.0;
  return voltage;
}

// Function to calculate battery percentage
int getBatteryPercent(float voltage) {
  if (voltage >= BATTERY_MAX) return 100;
  if (voltage <= BATTERY_MIN) return 0;

  float percent = ((voltage - BATTERY_MIN) / (BATTERY_MAX - BATTERY_MIN)) * 100.0;
  return (int)percent;
}

// Function to draw battery bar graph
void drawBatteryBar(int percent) {
  lcd.setCursor(0, 3);
  lcd.print("Batt:[");

  // Draw 10-segment bar graph
  int segments = map(percent, 0, 100, 0, 10);
  for (int i = 0; i < 10; i++) {
    if (i < segments) {
      lcd.print((char)255); // Full block character
    } else {
      lcd.print(" ");
    }
  }
  lcd.print("]");
}

// Function to display welcome screen
void displayWelcomeScreen() {
  lcd.clear();

  // Line 0: Title
  lcd.setCursor(0, 0);
  lcd.print("    TOOL GUN v1.0   ");

  lcd.setCursor(0, 1);
  lcd.print(" Physics Manipulator");
  lcd.setCursor(0, 2);
  lcd.print("   Ready for Action!");
  lcd.setCursor(0, 3);
  lcd.print("  Press Any Button  ");
}

// Function to display battery monitor screen
void displayBatteryScreen(float voltage, int percent) {
  lcd.clear();

  // Line 0: Title
  lcd.setCursor(0, 0);
  lcd.print("BATTERY MONITOR");

  // Line 1: Voltage
  lcd.setCursor(0, 1);
  lcd.print("Voltage: ");
  lcd.print(voltage, 2);
  lcd.print("V");

  // Line 2: Percentage
  lcd.setCursor(0, 2);
  lcd.print("Charge:  ");
  lcd.print(percent);
  lcd.print("%");

  // Battery status warning
  if (voltage < BATTERY_CRITICAL) {
    lcd.print(" CRIT!");
  } else if (voltage < BATTERY_LOW) {
    lcd.print(" LOW!");
  }

  // Line 3: Battery bar graph
  drawBatteryBar(percent);
}

void setup() {
  // Initialize serial for debugging
  Serial.begin(9600);
  Serial.println("Tool Gun Starting...");

  // Initialize button pins with internal pull-up resistors
  pinMode(BUTTON1_PIN, INPUT_PULLUP);
  pinMode(BUTTON2_PIN, INPUT_PULLUP);
  Serial.println("Buttons initialized");

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Tool Gun boot screen
  lcd.setCursor(0, 0);
  lcd.print("TOOL GUN v1.0");
  lcd.setCursor(0, 1);
  lcd.print("System Startup...");
  lcd.setCursor(0, 2);
  lcd.print("Initializing...");

  delay(2000); // Show boot screen for 2 seconds
  lcd.print("Done.");

  lcd.setCursor(0, 3);
  lcd.print("Press any button");

  Serial.println("LCD initialized");
}

void loop() {
  // Read battery voltage
  float voltage = readBatteryVoltage();
  int percent = getBatteryPercent(voltage);

  // Check for button presses using readButtonPress()
  bool button1Pressed = readButtonPress(BUTTON1_PIN, lastButton1State, button1State, lastDebounceTime1);
  bool button2Pressed = readButtonPress(BUTTON2_PIN, lastButton2State, button2State, lastDebounceTime2);

  // Debug: Print button states
  if (button1Pressed) {
    Serial.println(">>> BUTTON 1 PRESSED!");
  }
  if (button2Pressed) {
    Serial.println(">>> BUTTON 2 PRESSED!");
  }

  // Handle button 1 press - advance to next screen
  // Hint: Increment currentScreen and use modulo to wrap around
  if (button1Pressed) {
    currentScreen = (currentScreen + 1) % 2;
    // Display appropriate screen
    if (currentScreen == 0) {
      displayWelcomeScreen();
      Serial.println("Screen: Welcome");
    } else {
      displayBatteryScreen(voltage, percent);
      Serial.print("Screen: Battery - ");
      Serial.print(voltage, 2);
      Serial.print("V (");
      Serial.print(percent);
      Serial.println("%)");
    }
  }

  // Handle button 2 press - go to previous screen
  // Hint: Decrement currentScreen, add 2 before modulo to handle negative wrapping
  if (button2Pressed) {
    currentScreen = (currentScreen + 1) % 2;  // For now, same as button 1
    // Display appropriate screen
    if (currentScreen == 1) {
      displayBatteryScreen(voltage, percent);
      Serial.print("Screen: Battery - ");
      Serial.print(voltage, 2);
      Serial.print("V (");
      Serial.print(percent);
      Serial.println("%)");
    } else {
      displayWelcomeScreen();
      Serial.println("Screen: Welcome");
    }
  }

  delay(100); // Small delay to prevent excessive CPU usage
}
