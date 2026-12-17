// Run the sketch on a simulated Uno and check every 10-bit ADC reading.
#include <cassert>
#include <iostream>
#include <string>

constexpr int A0 = 14;
int adc;
int analogRead(int pin) { assert(pin == A0); return adc; }
void delay(unsigned long ms) { assert(ms == 10); }

struct {
  std::string line;
  void begin(unsigned long baud) { assert(baud == 115200); }
  void print(int value) { line += std::to_string(value); }
  void print(char c) { line += c; }
  void println(const char* request) { line += request; }
} Serial;

#include "../FestoCylinder/FestoCylinder.ino"

int main() {
  setup();
  for (adc = 0; adc <= 1023; ++adc) {
    Serial.line.clear();
    loop();
    const char* expected = (adc == 0 || adc == 1023) ? "FAULT" :
                           adc < 504 ? "EXTEND" :
                           adc > 520 ? "RETRACT" : "HOLD";
    assert(Serial.line == std::to_string(adc) + "," + expected);
  }
  std::cout << "All 1024 cylinder readings passed.\n";
}
