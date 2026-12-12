

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>


const int NUM_LANES = 4;


const int RED_PINS[NUM_LANES]    = {2, 5, 8, 11};
const int YELLOW_PINS[NUM_LANES] = {3, 6, 9, 12};
const int GREEN_PINS[NUM_LANES]  = {4, 7, 10, 13};


const int SENSOR_PINS[NUM_LANES] = {A0, A1, A2, A3};


const unsigned long MIN_GREEN        = 1000;   
const unsigned long MAX_GREEN        = 20000;  
const unsigned long TIME_PER_VEHICLE = 2000;   
const unsigned long YELLOW_TIME      = 2000;   
const unsigned long ALL_RED_TIME     = 1000;   
const unsigned long MAX_WAIT         = 60000;  

#endif
