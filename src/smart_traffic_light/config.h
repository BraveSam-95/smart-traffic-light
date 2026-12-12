/*
  config.h - all the settings for the Smart Traffic Light System

  Change the pins or timings here. You do NOT need to touch the
  main sketch (smart_traffic_light.ino) for normal changes.
*/

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ---------------- NUMBER OF LANES ----------------
// 4 = a normal 4-way junction (North, East, South, West).
// For a 3-lane or 2-lane junction, change this number AND
// remove the extra pins from the arrays below.
const int NUM_LANES = 4;

// ---------------- PIN SETUP ----------------
// Index 0 = Lane 1 (North), 1 = Lane 2 (East), 2 = Lane 3 (South), 3 = Lane 4 (West)
const int RED_PINS[NUM_LANES]    = {2, 5, 8, 11};
const int YELLOW_PINS[NUM_LANES] = {3, 6, 9, 12};
const int GREEN_PINS[NUM_LANES]  = {4, 7, 10, 13};

// IR obstacle sensors (analog pins used as normal digital pins)
const int SENSOR_PINS[NUM_LANES] = {A0, A1, A2, A3};

// ---------------- TIMING SETTINGS (milliseconds) ----------------
// Shorten these for a quick demo, lengthen them for a realistic model.
const unsigned long MIN_GREEN        = 1000;   // least green time for any lane
const unsigned long MAX_GREEN        = 20000;  // most green time for any lane
const unsigned long TIME_PER_VEHICLE = 2000;   // extra green time per waiting vehicle
const unsigned long YELLOW_TIME      = 2000;   // yellow light duration
const unsigned long ALL_RED_TIME     = 1000;   // safety gap where every lane is red
const unsigned long MAX_WAIT         = 60000;  // a lane waiting longer than this gets priority

#endif
