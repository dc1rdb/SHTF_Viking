





#include <Arduino.h>
#include <ESP8266WiFi.h> // Required to access WiFi control functions

// --- Configuration ---
const uint8_t INPUT_PIN = D2;       // Pin connected to Geiger counter (Active-Low)
const uint8_t OUTPUT_PIN = D5;      // Pin for stretched pulse output (Active-High)
const uint32_t PULSE_DIVISOR = 10;  // "x" - Divide incoming pulses by this number
const uint32_t PULSE_WIDTH_MS = 100;// "y" - Stretched pulse length for the UV LED

// --- Volatile Variables for Interrupt Service Routine (ISR) ---
volatile uint32_t rawPulseCount = 0;
volatile uint32_t pendingOutputs = 0;

// --- Timing Variables ---
bool outputIsActive = false;
uint32_t outputStartTime = 0;

// --- Interrupt Service Routine ---
void IRAM_ATTR handleGeigerPulse() {
  rawPulseCount++;
  if (rawPulseCount >= PULSE_DIVISOR) {
    rawPulseCount = 0;
    pendingOutputs++;
  }
}

void setup() {
  // 1. COMPLETELY DISABLE WIFI RADIO AND PERIPHERALS
  // This powers down the RF stage to save power and stop RF interference
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  WiFi.forceSleepBegin();
  delay(10); // Short delay to allow the radio core to fully power down

  // Serial.begin(115200);

  // Configure pins
  pinMode(INPUT_PIN, INPUT); // Using the DFRobot's internal pull-up resistor
  pinMode(OUTPUT_PIN, OUTPUT);
  digitalWrite(OUTPUT_PIN, LOW);

  // Attach interrupt on falling edge
  attachInterrupt(digitalPinToInterrupt(INPUT_PIN), handleGeigerPulse, FALLING);

  // Serial.println("WiFi Disabled. Geiger Counter Indicator Active.");
}

void loop() {
  // Check if we need to start a new output pulse
  if (pendingOutputs > 0 && !outputIsActive) {
    noInterrupts();
    pendingOutputs--;
    interrupts();

    digitalWrite(OUTPUT_PIN, HIGH); // Trigger MOSFET / UV LED
    outputStartTime = millis();
    outputIsActive = true;
  }

  // Check if the active pulse has timed out
  if (outputIsActive && (millis() - outputStartTime >= PULSE_WIDTH_MS)) {
    digitalWrite(OUTPUT_PIN, LOW); // Turn off MOSFET / UV LED
    outputIsActive = false;
  }
}
