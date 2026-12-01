/*

Geiger counter pulses illuminating a uranium glass figurine

After getting a beautiful uranium glass Viking figurine from uranshop.cz (special thanks to Tonda and Radek),
I came up with this little project. It consists of a readily available and inexpensive Geiger counter module 
from DFRobot (any other Geiger counter will work, too) and an ESP8266 Node MCU for pulse processing and driving 
a UV LED through an IRLZ34N MOSFET to illuminate the figurine.

At normal background radiation levels, the Viking irregularly flashes green a few times per minute.

If the Viking is illuminated continuously, sh*t has hit the fan (or one of your "friends" may have placed 
some rather spicy uranium ore nearby).

Input wiring: Geiger counter active-low pulse output → INPUT_PIN

Output wiring: 
• UV LED (+) → Positive Power Supply (via your current-limiting resistor).
• UV LED (-) → IRLZ34N Drain (Center pin).
• IRLZ34N Source (Right pin) → Common GND.
• IRLZ34N Gate (Left pin) → 220 Ω resistor → OUTPUT_PIN.


V1.1 -  added MAX_PENDING_OUTPUTS constant

*/

#include <Arduino.h>
#include <ESP8266WiFi.h> // Required to access WiFi control functions

// --- Configuration ---
const uint8_t INPUT_PIN = D2;          // Pin connected to Geiger counter (Active-Low)
const uint8_t OUTPUT_PIN = D5;         // Pin for stretched pulse output (Active-High)
const uint32_t PULSE_DIVISOR = 10;     // "x" - Divide incoming pulses by this number
const uint32_t PULSE_WIDTH_MS = 100;   // "y" - Stretched pulse length for the UV LED
const uint32_t MAX_PENDING_OUTPUTS = 5;// Cap queued flashes to prevent lingering after exposure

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
    if (pendingOutputs < MAX_PENDING_OUTPUTS) {
      pendingOutputs++;
    }
  }
}

void setup() {
  // 1. COMPLETELY DISABLE WIFI RADIO AND PERIPHERALS
  // This powers down the RF stage to save power and stop RF interference
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  WiFi.forceSleepBegin();
  delay(10); // Short delay to allow the radio core to fully power down

  // Configure pins
  pinMode(INPUT_PIN, INPUT_PULLUP); // Safety fallback if signal wire disconnects
  pinMode(OUTPUT_PIN, OUTPUT);
  digitalWrite(OUTPUT_PIN, LOW);

  // Attach interrupt on falling edge
  attachInterrupt(digitalPinToInterrupt(INPUT_PIN), handleGeigerPulse, FALLING);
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
