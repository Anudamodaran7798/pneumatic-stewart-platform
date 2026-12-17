// Arduino Uno | Single-cylinder bang-bang control, reconstructed.
// A0 reads the divided Hall signal. Serial shows the request only.
// These example settings assume the reading rises as the rod extends.
const int target = 512;     // ADC counts
const int deadband = 8;     // Hold from 504 through 520

void setup() {
  Serial.begin(115200);
}

void loop() {
  int position = analogRead(A0);
  int error = target - position;

  Serial.print(position);
  Serial.print(',');
  if (position == 0 || position == 1023) {
    Serial.println("FAULT");    // Signal at either ADC limit
  } else if (error > deadband) {
    Serial.println("EXTEND");
  } else if (error < -deadband) {
    Serial.println("RETRACT");
  } else {
    Serial.println("HOLD");
  }
  delay(10);
}
