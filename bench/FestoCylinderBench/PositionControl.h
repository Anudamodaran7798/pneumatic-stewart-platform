#pragma once

constexpr bool validUnoPin(int pin) { return pin >= 2 && pin <= 12; }

enum class Request { Extend, Hold, Retract, Fault };

// Increasing ADC counts mean extension. The deadband includes both edges.
inline Request decide(int reading, int target, int band, int low, int high) {
  if (reading < low || reading > high) return Request::Fault;
  const int error = target - reading;
  if (error > band) return Request::Extend;    // Fill bottom, vent top.
  if (error < -band) return Request::Retract;  // Fill top, vent bottom.
  return Request::Hold;                      // Close both flow paths on each side.
}
