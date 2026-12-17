// Festo single-cylinder test, reconstructed from the Hofstra project.
// Reads a position signal scaled from 0–10 V to the Uno's 0–5 V ADC range.
// Monitor mode never configures a motion output. All tuning below is illustrative.
#include "PositionControl.h"

constexpr int sensorPin = A0;
constexpr int target = 512;  // ADC counts, not millimeters
constexpr int band = 8;
constexpr unsigned long sampleMs = 10;

#ifndef FESTO_BENCH
#define FESTO_BENCH 0
#endif

#if FESTO_BENCH
// Only for a verified external interface with active-high direction requests.
// Both LOW must inhibit both directions. Never connect a piezo directly.
// Define the following six values for the actual interface and travel limits.
constexpr int extendPin = FESTO_EXTEND_PIN;
constexpr int retractPin = FESTO_RETRACT_PIN;
constexpr int enablePin = FESTO_ENABLE_PIN;  // Separate hold-to-run input, active LOW
constexpr int minReading = FESTO_MIN_ADC;
constexpr int maxReading = FESTO_MAX_ADC;
constexpr unsigned long runMs = FESTO_RUN_MS;

static_assert(validUnoPin(extendPin) && validUnoPin(retractPin) && validUnoPin(enablePin),
              "Choose Uno pins D2 through D12");
static_assert(extendPin != retractPin && enablePin != extendPin && enablePin != retractPin,
              "Use three distinct pins");
static_assert(runMs >= sampleMs && runMs <= 60000UL, "Set a bounded run time");
#else
constexpr int minReading = 1;     // Reject ADC rails in monitor mode
constexpr int maxReading = 1022;
#endif

static_assert(minReading > 0 && maxReading < 1023 && band >= 0 &&
              minReading < target - band && maxReading > target + band,
              "Keep the entire target band inside the calibrated travel range");

void setup() {
#if FESTO_BENCH
  digitalWrite(extendPin, LOW);
  digitalWrite(retractPin, LOW);
  pinMode(extendPin, OUTPUT);
  pinMode(retractPin, OUTPUT);
  pinMode(enablePin, INPUT_PULLUP);
#endif
  Serial.begin(115200);
  Serial.println(F("adc,error,request,enabled"));
}

void loop() {
  static unsigned long lastSample = 0;
  static unsigned long lastReport = 0;
  const unsigned long now = millis();
  if (now - lastSample < sampleMs) return;
  lastSample = now;

  const int reading = analogRead(sensorPin);
  const Request request = decide(reading, target, band, minReading, maxReading);
  bool enabled = false;

#if FESTO_BENCH
  // A release is required after startup, invalid feedback or a timeout.
  static bool ready = false;
  static bool running = false;
  static unsigned long started = 0;
  const bool pressed = digitalRead(enablePin) == LOW;
  if (!pressed || request == Request::Fault) {
    ready = !pressed && request != Request::Fault;
    running = false;
  } else if (ready) {
    ready = false;
    running = true;
    started = now;
  }
  if (running && now - started >= runMs) running = false;
  enabled = running;

  // Drop the opposite request before asserting a new one.
  const bool extend = enabled && request == Request::Extend;
  const bool retract = enabled && request == Request::Retract;
  if (!extend) digitalWrite(extendPin, LOW);
  if (!retract) digitalWrite(retractPin, LOW);
  if (extend) digitalWrite(extendPin, HIGH);
  if (retract) digitalWrite(retractPin, HIGH);
#endif

  if (now - lastReport >= 100) {
    lastReport = now;
    Serial.print(reading);
    Serial.print(',');
    Serial.print(target - reading);
    Serial.print(',');
    switch (request) {
      case Request::Extend:  Serial.print(F("EXTEND")); break;
      case Request::Retract: Serial.print(F("RETRACT")); break;
      case Request::Hold:    Serial.print(F("HOLD")); break;
      case Request::Fault:   Serial.print(F("FAULT")); break;
    }
    Serial.print(',');
    Serial.println(enabled ? 1 : 0);
  }
}
