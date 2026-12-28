# Density-Based Smart Traffic Light System

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D?logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/language-C%2B%2B%20(Arduino)-blue)

This project was presented at the science fair project "Avishkaar Makeathon 2025". It's based on the idea to controls traffic lights using **real-time vehicle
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
- [Testing your build](#testing-your-build)
- [Limitations](#limitations)
- [Future improvements](#future-improvements)
- [Project details](#project-details)
- [Exhibition and Project Showcase](#exhibition-and-project-showcase)
- [Project Demonstration](#project-demonstration)

---

## Features

- Counts vehicles on **4 lanes** using one IR sensor per lane
- **Density-based green time**: more vehicles means a longer green, within a minimum and maximum limit
- **Busiest lane first**, with lanes taking turns when counts are equal
- **Anti-starvation rule**: a lane that waits too long gets priority
- **Yellow phase and all-red safety gap** between lanes
- Keeps counting vehicles during green and yellow phases (no missed vehicles)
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

## Hardware required

| Component | Quantity |
|---|---|
| Arduino Uno (or compatible 5V board) | 1 |
| IR obstacle sensor module (e.g. FC-51) | 4 |
| Breadboard and jumper wires | as needed |
| USB cable | 1 |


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
| **Event** | Avishkaar Makeathon Science Fair|
| **Year** | 2025 |
| **Author** | Samarth Goyal, Tanush Bansal |
| **School** | K.R. Mangalam World School |
| **Mentor** | Ms. Anshika Sharma, Mr. Rohit |

## Exhibition and Project Showcase
The project was presented at science and innovation exhibitions, providing an opportunity to demonstrate its working mechanism, explain its underlying technology, and discuss its potential applications in improving urban traffic management.
![Avishkaar Science Fair](images/Avishkaar-ScienceFair-1.jpeg)
![Avishkaar Science Fair](images/Avishkaar-ScienceFair-2.jpeg)
![Avishkaar Science Fair](images/Avishkaar-ScienceFair-3.jpeg)
![Avishkaar Science Fair](images/Avishkaar-ScienceFair-4.jpeg)
![Avishkaar Science Fair](images/Avishkaar-ScienceFair-5.jpeg)

## Exhibition and Project Showcase
![Avishkaar Science Fair](images/project-demo.mp4)
