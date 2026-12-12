/*
  ==========================================================
   DENSITY BASED SMART TRAFFIC LIGHT SYSTEM
   Science Fair Project
  ==========================================================
  Idea:
  A normal traffic light gives every road the same green time,
  even if one road is empty and another is jammed. This project
  counts the vehicles waiting on each lane using IR sensors and
  gives more green time to the lane with more traffic.

  How it works (simple version):
   1. Each IR sensor counts a vehicle when something passes it.
   2. The Arduino picks the lane with the MOST vehicles.
   3. That lane gets green. More vehicles = longer green time
      (but never more than a maximum limit).
   4. Then yellow, then red, then the next busiest lane goes.
   5. If a lane has been waiting too long it gets priority,
      so no lane is ignored forever (this is called starvation).

  Pins and timings are in config.h
*/

#include "config.h"

// ---------------- FUNCTION PROTOTYPES ----------------
void setLights(int lane, int r, int y, int g);
void startupTest();
void countVehicles();
void waitAndCount(unsigned long ms);
int  chooseNextLane();
void runGreen(int lane);
void printCounts();

// ---------------- VARIABLES ----------------
int vehicleCount[NUM_LANES];            // vehicles waiting on each lane
bool lastSensorState[NUM_LANES];        // was the sensor blocked last time?
unsigned long waitingSince[NUM_LANES];  // when did this lane turn red

int greenLane = -1;                     // which lane is green right now (-1 = none)
int lastLane = NUM_LANES - 1;           // which lane had green last

// ==========================================================
//  SETUP - runs once when Arduino starts
// ==========================================================
void setup() {
  Serial.begin(9600);
  Serial.println("Smart Traffic Light System Starting...");

  for (int i = 0; i < NUM_LANES; i++) {
    pinMode(RED_PINS[i], OUTPUT);
    pinMode(YELLOW_PINS[i], OUTPUT);
    pinMode(GREEN_PINS[i], OUTPUT);

    // INPUT_PULLUP: the IR sensor gives LOW when it sees a vehicle.
    // (It also lets us test with a push button connected to GND)
    pinMode(SENSOR_PINS[i], INPUT_PULLUP);

    vehicleCount[i] = 0;
    lastSensorState[i] = false;
    waitingSince[i] = millis();
  }

  startupTest();

  // Start with all lanes red
  for (int i = 0; i < NUM_LANES; i++) {
    setLights(i, 1, 0, 0);
  }
  waitAndCount(2000);
}

// ==========================================================
//  LOOP - runs again and again
// ==========================================================
void loop() {
  int nextLane = chooseNextLane();
  runGreen(nextLane);
}

// ==========================================================
//  FUNCTIONS
// ==========================================================

// Turn the Red, Yellow, Green LEDs of one lane ON (1) or OFF (0)
void setLights(int lane, int r, int y, int g) {
  digitalWrite(RED_PINS[lane], r);
  digitalWrite(YELLOW_PINS[lane], y);
  digitalWrite(GREEN_PINS[lane], g);
}

// Blink every LED once to check that the wiring is correct
void startupTest() {
  for (int i = 0; i < NUM_LANES; i++) {
    setLights(i, 1, 1, 1);
  }
  delay(700);
  for (int i = 0; i < NUM_LANES; i++) {
    setLights(i, 0, 0, 0);
  }
  delay(300);
}

// Check all sensors and count vehicles.
// A vehicle is counted only when the sensor changes from
// "nothing" to "blocked", so one vehicle is not counted many times.
void countVehicles() {
  for (int i = 0; i < NUM_LANES; i++) {

    // Don't count vehicles on the lane that is already green,
    // because those vehicles are leaving the junction
    if (i == greenLane) {
      lastSensorState[i] = false;
      continue;
    }

    bool detected = (digitalRead(SENSOR_PINS[i]) == LOW);

    if (detected && !lastSensorState[i]) {
      vehicleCount[i]++;
      Serial.print("Vehicle detected on Lane ");
      Serial.print(i + 1);
      Serial.print("  | Count = ");
      Serial.println(vehicleCount[i]);
    }
    lastSensorState[i] = detected;
  }
}

// A delay() that keeps counting vehicles while it waits.
// (If we used normal delay(), vehicles would be missed!)
void waitAndCount(unsigned long ms) {
  unsigned long startTime = millis();
  while (millis() - startTime < ms) {
    countVehicles();
    delay(20);
  }
}

// Decide which lane gets the next green light
int chooseNextLane() {

  // Rule 1: a lane with vehicles that has waited too long goes first
  for (int i = 0; i < NUM_LANES; i++) {
    if (vehicleCount[i] > 0 && (millis() - waitingSince[i] > MAX_WAIT)) {
      Serial.print("Lane ");
      Serial.print(i + 1);
      Serial.println(" waited too long - giving priority");
      return i;
    }
  }

  // Rule 2: pick the lane with the most vehicles.
  // We start checking from the lane AFTER the last one, so if two
  // lanes have the same count they take turns.
  int bestLane = -1;
  int bestCount = 0;
  for (int k = 1; k <= NUM_LANES; k++) {
    int i = (lastLane + k) % NUM_LANES;
    if (vehicleCount[i] > bestCount) {
      bestCount = vehicleCount[i];
      bestLane = i;
    }
  }
  if (bestLane != -1) {
    return bestLane;
  }

  // Rule 3: no vehicles anywhere, so just go to the next lane in order
  return (lastLane + 1) % NUM_LANES;
}

// Run the full green -> yellow -> red cycle for one lane
void runGreen(int lane) {

  // Green time = minimum + extra time for each waiting vehicle
  unsigned long greenTime = MIN_GREEN + (unsigned long)vehicleCount[lane] * TIME_PER_VEHICLE;
  if (greenTime > MAX_GREEN) {
    greenTime = MAX_GREEN;
  }

  Serial.println("----------------------------------");
  Serial.print("Lane ");
  Serial.print(lane + 1);
  Serial.print(" GREEN for ");
  Serial.print(greenTime / 1000);
  Serial.print(" sec  (vehicles waiting: ");
  Serial.print(vehicleCount[lane]);
  Serial.println(")");

  greenLane = lane;
  vehicleCount[lane] = 0;        // these vehicles are now going

  // GREEN
  setLights(lane, 0, 0, 1);
  waitAndCount(greenTime);

  // YELLOW
  setLights(lane, 0, 1, 0);
  waitAndCount(YELLOW_TIME);

  // RED
  setLights(lane, 1, 0, 0);
  waitingSince[lane] = millis();
  greenLane = -1;
  lastLane = lane;

  // Small gap where everything is red (safety)
  waitAndCount(ALL_RED_TIME);

  printCounts();
}

// Print how many vehicles are waiting on each lane
void printCounts() {
  Serial.print("Waiting -> ");
  for (int i = 0; i < NUM_LANES; i++) {
    Serial.print("L");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(vehicleCount[i]);
    Serial.print("   ");
  }
  Serial.println();
}
