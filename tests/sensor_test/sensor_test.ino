/*
  SENSOR TEST
  Shows the state of all 4 IR sensors in the Serial Monitor
  (set it to 9600 baud). Wave your hand or a toy car in front
  of each sensor and check that the right lane says BLOCKED.

  If a sensor is always BLOCKED or never BLOCKED, turn the small
  screw (potentiometer) on the sensor module to change its range.
*/

const int NUM_LANES = 4;
const int SENSOR_PINS[NUM_LANES] = {A0, A1, A2, A3};

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < NUM_LANES; i++) {
    pinMode(SENSOR_PINS[i], INPUT_PULLUP);
  }
  Serial.println("Sensor test started");
}

void loop() {
  for (int i = 0; i < NUM_LANES; i++) {
    Serial.print("L");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(digitalRead(SENSOR_PINS[i]) == LOW ? "BLOCKED" : "clear  ");
    Serial.print("   ");
  }
  Serial.println();
  delay(200);
}
