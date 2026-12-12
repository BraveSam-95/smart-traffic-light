# Density-Based Smart Traffic Light System

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D?logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/language-C%2B%2B%20(Arduino)-blue)

A science fair project that controls traffic lights using **real-time vehicle
counts** instead of fixed timers. IR sensors count the vehicles waiting on each
lane, and an Arduino gives the busiest lane a longer green light.

> Normal traffic lights give every road the same green time, even when one road
> is empty and another is jammed. This project explores how simple sensor-based
> automation can reduce that waste.

---

## Table of contents

- [Features](#features)
- [How it works](#how-it-works)
- [Hardware required](#hardware-required)
- [Pin connections](#pin-connections)
- [Repository structure](#repository-structure)
- [Getting started](#getting-started)
- [Testing your build](#testing-your-build)
- [Configuration](#configuration)
- [Example Serial Monitor output](#example-serial-monitor-output)
- [Trying it without hardware](#trying-it-without-hardware)
- [Limitations](#limitations)
- [Future improvements](#future-improvements)
- [Project details](#project-details)

---

## Features

- Counts vehicles on **4 lanes** using one IR sensor per lane
- **Density-based green time**: more vehicles means a longer green, within a minimum and maximum limit
- **Busiest lane first**, with lanes taking turns when counts are equal
- **Anti-starvation rule**: a lane that waits too long gets priority
- **Yellow phase and all-red safety gap** between lanes
- Keeps counting vehicles during green and yellow phases (no missed vehicles)
- Live status printed to the Serial Monitor for debugging and demos
- All pins and timings in one file (`config.h`), easy to change
- Separate test sketches for LEDs and sensors

## How it works

1. Every IR sensor is checked every 20 ms. A vehicle is counted when the sensor changes from clear to blocked.
2. After each signal cycle, the Arduino picks the next lane:
   - a lane that has waited more than 60 s goes first, otherwise
   - the lane with the **most vehicles** goes next, otherwise
   - the next lane in order.
3. Green time is calculated as:

   ```
   green time = 5 s + (2 s x vehicles waiting)      (never more than 20 s)
   ```

4. The lane then goes **Green, Yellow, Red**, followed by a 1 s all-red gap.

```mermaid
flowchart LR
    A[IR sensors count vehicles] --> B[Arduino chooses busiest lane]
    B --> C[Green time based on vehicle count]
    C --> D[Green, Yellow, Red]
    D --> A
```

For the full explanation with a flowchart and worked examples, read
[docs/how-it-works.md](docs/how-it-works.md).

## Hardware required

| Component | Quantity |
|---|---|
| Arduino Uno (or compatible 5V board) | 1 |
| IR obstacle sensor module (e.g. FC-51) | 4 |
| Breadboard and jumper wires | as needed |
| USB cable | 1 |

## Testing your build

Upload these sketches **before** the main program to check your wiring.

| Sketch | What it does |
|---|---|
| `tests/led_test` | Lights every LED in turn (Red, Yellow, Green for each lane) |
| `tests/sensor_test` | Prints BLOCKED or clear for each sensor in the Serial Monitor |

If something does not work, see the troubleshooting table in [docs/wiring.md](docs/wiring.md).



## Limitations

- IR sensors only detect that something passed. They cannot tell a car from a bus or measure the real length of a queue.
- One sensor per lane counts vehicles passing the stop line, so it estimates density rather than measuring it.
- Strong sunlight or bright lamps can disturb IR sensors.
- There is no pedestrian crossing or emergency vehicle handling yet.
- This is a small-scale model built for learning and is not suitable for use on real roads.

## Future improvements

- Emergency vehicle override (for example, a button or a special sensor)
- Pedestrian crossing button
- LCD or OLED display showing the vehicle count for each lane
- Ultrasonic sensors or a camera for better density measurement
- Two sensors per lane to detect queue length
- Wi-Fi board (ESP32) with a live dashboard
- Compare average waiting time against a fixed-timer system and chart the results

## Project details

| | |
|---|---|
| **Project title** | Density-Based Smart Traffic Light System |
| **Event** | <Science fair name> |
| **Year** | <Year> |
| **Author** | <Your Name> |
| **School** | <Your School> |
