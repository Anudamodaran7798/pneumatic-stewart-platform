// Host checks for the actual sketch, with a simulated Uno clock and I/O.
// g++ -std=c++11 tests/controller_test.cpp -o /tmp/festo && /tmp/festo
// Repeat with -DFESTO_BENCH=1 to test interlocks using dummy pins.
#include <cassert>
#include <cstdio>
#include <limits>

#define F(x) x
enum { LOW = 0, HIGH = 1, OUTPUT = 1, INPUT_PULLUP = 2, A0 = 14 };
struct {
  void begin(int) {}
  template<class T> void print(T) {}
  template<class T> void println(T) {}
} Serial;

unsigned long clockMs;
int feedback, released = LOW;
int writes, modes, pins[14];
unsigned long millis() { return clockMs; }
int analogRead(int pin) { assert(pin == A0); return feedback; }
int digitalRead(int pin) { assert(pin == 4); return released; }
void pinMode(int, int) { ++modes; }
void digitalWrite(int pin, int state) {
  assert(pin == 2 || pin == 3);
  pins[pin] = state;
  ++writes;
  assert(!(pins[2] && pins[3]));  // Includes the instant direction changes.
}

// Dummy interface values only. No real board is connected.
#define FESTO_EXTEND_PIN 2
#define FESTO_RETRACT_PIN 3
#define FESTO_ENABLE_PIN 4
#define FESTO_MIN_ADC 100
#define FESTO_MAX_ADC 900
#define FESTO_RUN_MS 200
#include "../bench/FestoCylinderBench/FestoCylinderBench.ino"

void tick(int adc, int expectedExtend, int expectedRetract) {
  feedback = adc;
  clockMs += sampleMs;
  loop();
  assert(pins[2] == expectedExtend && pins[3] == expectedRetract);
}

int main() {
  setup();
  for (int adc = 0; adc <= 1023; ++adc) {
    const auto expected = adc < minReading || adc > maxReading ? Request::Fault :
                          adc < 504 ? Request::Extend :
                          adc > 520 ? Request::Retract : Request::Hold;
    assert(decide(adc, target, band, minReading, maxReading) == expected);
  }
#if FESTO_BENCH
  tick(450, 0, 0);     // Button held at startup
  released = HIGH;
  tick(450, 0, 0);
  released = LOW;
  tick(503, 1, 0);
  tick(504, 0, 0);
  tick(520, 0, 0);
  tick(521, 0, 1);
  tick(400, 1, 0);     // Direct reversal
  tick(901, 0, 0);     // Invalid feedback locks out further commands
  tick(400, 0, 0);
  released = HIGH;
  clockMs = std::numeric_limits<unsigned long>::max() - 50;
  tick(650, 0, 0);
  released = LOW;
  tick(650, 0, 1);
  clockMs += runMs - 2 * sampleMs;
  tick(650, 0, 1);     // Last sample before timeout, after clock rollover
  tick(650, 0, 0);
  tick(650, 0, 0);     // Held button cannot restart motion
  released = HIGH;
  tick(650, 0, 0);
  released = LOW;
  tick(650, 0, 1);
  released = HIGH;
  tick(650, 0, 0);
  std::puts("Bench logic passed with simulated I/O.");
#else
  for (int adc = 0; adc <= 1023; ++adc) tick(adc, 0, 0);
  assert(writes == 0 && modes == 0);
  std::puts("Monitor logic passed without pin writes.");
#endif
}
