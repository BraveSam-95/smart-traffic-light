/*
  LED TEST
  Lights every LED one by one so you can check your wiring
  BEFORE uploading the main program.

  Expected: for each lane in turn -> Red, then Yellow, then Green.
  If an LED does not light up, check its resistor, its direction
  (long leg = +) and the pin number.
*/

const int NUM_LANES = 4;
const int RED_PINS[NUM_LANES]    = {2, 5, 8, 11};
const int YELLOW_PINS[NUM_LANES] = {3, 6, 9, 12};
const int GREEN_PINS[NUM_LANES]  = {4, 7, 10, 13};

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < NUM_LANES; i++) {
    pinMode(RED_PINS[i], OUTPUT);
    pinMode(YELLOW_PINS[i], OUTPUT);
    pinMode(GREEN_PINS[i], OUTPUT);
  }
}

void blinkLed(int pin, int lane, const char* colour) {
  Serial.print("Lane ");
  Serial.print(lane + 1);
  Serial.print(" - ");
  Serial.println(colour);
  digitalWrite(pin, HIGH);
  delay(500);
  digitalWrite(pin, LOW);
}

void loop() {
  for (int i = 0; i < NUM_LANES; i++) {
    blinkLed(RED_PINS[i], i, "RED");
    blinkLed(YELLOW_PINS[i], i, "YELLOW");
    blinkLed(GREEN_PINS[i], i, "GREEN");
  }
  Serial.println("---- test finished, repeating ----");
  delay(1000);
}
