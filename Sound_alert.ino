/*
 * Project 2: Sound Alert System
 * Level: ABSOLUTELY EASY
 * 
 * Components: Active buzzer module, Key switch module
 * Skills: Digital input/output, conditional statements
 * 
 * Description: Press a button to activate different buzzer sounds. 
 * Great introduction to if/else statements.
 * Learning Goals: Digital input reading, conditional programming
 * 
 * Connections:
 * Active Buzzer Signal -> Pin 9
 * Active Buzzer VCC -> 5V
 * Active Buzzer GND -> GND
 * Key Switch Signal -> Pin 2
 * Key Switch VCC -> 5V
 * Key Switch GND -> GND
 */

// Pin definitions
#define ACTIVE_BUZZER 9
#define KEY_SWITCH 2
#define LED_PIN 13  // Built-in LED for visual feedback

// Variables for button handling
bool lastButtonState = HIGH;
bool buttonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;
int alertMode = 0;  // 0-4 different alert modes
int pressCount = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("=== Sound Alert System ===");
  
  // Initialize pins
  pinMode(ACTIVE_BUZZER, OUTPUT);
  pinMode(KEY_SWITCH, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  
  // Turn off buzzer initially
  digitalWrite(ACTIVE_BUZZER, LOW);
  digitalWrite(LED_PIN, LOW);
  
  Serial.println("Press button to cycle through different alert sounds:");
  Serial.println("Mode 0: Single beep");
  Serial.println("Mode 1: Double beep");
  Serial.println("Mode 2: Triple beep");
  Serial.println("Mode 3: SOS pattern");
  Serial.println("Mode 4: Alarm pattern");
  Serial.println("Current mode: 0");
}

void loop() {
  // Read button with debouncing
  int reading = digitalRead(KEY_SWITCH);
  
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      
      if (buttonState == LOW) {  // Button pressed (active LOW with pullup)
        pressCount++;
        digitalWrite(LED_PIN, HIGH);
        
        Serial.print("Button pressed! Press count: ");
        Serial.println(pressCount);
        
        // Play current alert mode
        playAlert(alertMode);
        
        // Cycle to next alert mode
        alertMode++;
        if (alertMode > 4) {
          alertMode = 0;
        }
        
        Serial.print("Next mode will be: ");
        Serial.println(alertMode);
        
        // Visual feedback based on current mode
        displayModePattern(alertMode);
        
      } else {  // Button released
        digitalWrite(LED_PIN, LOW);
      }
    }
  }
  
  lastButtonState = reading;
  delay(10);  // Small delay for stability
}

// Function to play different alert patterns
void playAlert(int mode) {
  Serial.print("Playing alert mode ");
  Serial.println(mode);
  
  switch(mode) {
    case 0:
      // Single beep
      Serial.println("Alert: Single beep");
      digitalWrite(ACTIVE_BUZZER, HIGH);
      delay(300);
      digitalWrite(ACTIVE_BUZZER, LOW);
      break;
      
    case 1:
      // Double beep
      Serial.println("Alert: Double beep");
      digitalWrite(ACTIVE_BUZZER, HIGH);
      delay(200);
      digitalWrite(ACTIVE_BUZZER, LOW);
      delay(100);
      digitalWrite(ACTIVE_BUZZER, HIGH);
      delay(200);
      digitalWrite(ACTIVE_BUZZER, LOW);
      break;
      
    case 2:
      // Triple beep
      Serial.println("Alert: Triple beep");
      for(int i = 0; i < 3; i++) {
        digitalWrite(ACTIVE_BUZZER, HIGH);
        delay(150);
        digitalWrite(ACTIVE_BUZZER, LOW);
        delay(100);
      }
      break;
      
    case 3:
      // SOS pattern (... --- ...)
      Serial.println("Alert: SOS pattern");
      // Three short beeps
      for(int i = 0; i < 3; i++) {
        digitalWrite(ACTIVE_BUZZER, HIGH);
        delay(200);
        digitalWrite(ACTIVE_BUZZER, LOW);
        delay(200);
      }
      delay(300);
      
      // Three long beeps
      for(int i = 0; i < 3; i++) {
        digitalWrite(ACTIVE_BUZZER, HIGH);
        delay(600);
        digitalWrite(ACTIVE_BUZZER, LOW);
        delay(200);
      }
      delay(300);
      
      // Three short beeps
      for(int i = 0; i < 3; i++) {
        digitalWrite(ACTIVE_BUZZER, HIGH);
        delay(200);
        digitalWrite(ACTIVE_BUZZER, LOW);
        delay(200);
      }
      break;
      
    case 4:
      // Alarm pattern (rapid beeps)
      Serial.println("Alert: Alarm pattern");
      for(int i = 0; i < 10; i++) {
        digitalWrite(ACTIVE_BUZZER, HIGH);
        delay(100);
        digitalWrite(ACTIVE_BUZZER, LOW);
        delay(100);
      }
      delay(500);
      // Second burst
      for(int i = 0; i < 10; i++) {
        digitalWrite(ACTIVE_BUZZER, HIGH);
        delay(80);
        digitalWrite(ACTIVE_BUZZER, LOW);
        delay(80);
      }
      break;
      
    default:
      Serial.println("Unknown alert mode");
      break;
  }
  
  delay(1000);  // Pause between alerts
}

// Function to display LED pattern for current mode
void displayModePattern(int mode) {
  // LED blinks to indicate next mode
  for(int i = 0; i <= mode; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
  
  // Special pattern for mode 0 (reset)
  if(mode == 0) {
    Serial.println("Mode reset to 0!");
    for(int i = 0; i < 5; i++) {
      digitalWrite(LED_PIN, HIGH);
      delay(100);
      digitalWrite(LED_PIN, LOW);
      delay(100);
    }
  }
}