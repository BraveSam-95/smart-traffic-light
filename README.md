# Density-Based Smart Traffic Light System

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D?logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/language-C%2B%2B%20(Arduino)-blue)
![License](https://img.shields.io/badge/license-MIT-green)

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
- [License](#license)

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
| Red LED | 4 |
| Yellow LED | 4 |
| Green LED | 4 |
| 220 ohm resistor | 12 |
| Breadboard and jumper wires | as needed |
| USB cable | 1 |

## Pin connections

| Lane | Direction | Red | Yellow | Green | IR sensor |
|---|---|---|---|---|---|
| 1 | North | D2 | D3 | D4 | A0 |
| 2 | East | D5 | D6 | D7 | A1 |
| 3 | South | D8 | D9 | D10 | A2 |
| 4 | West | D11 | D12 | D13 | A3 |

Each sensor: `VCC` to 5V, `GND` to GND, `OUT` to its analog pin.
Each LED: Arduino pin, then 220 ohm resistor, then LED long leg, and the short leg to GND.

More detail and troubleshooting: [docs/wiring.md](docs/wiring.md).

## Repository structure

```
smart-traffic-light/
├── README.md
├── LICENSE
├── .gitignore
├── src/
│   └── smart_traffic_light/
│       ├── smart_traffic_light.ino   # main program
│       └── config.h                  # pins and timing settings
├── tests/
│   ├── led_test/
│   │   └── led_test.ino              # check LED wiring
│   └── sensor_test/
│       └── sensor_test.ino           # check IR sensors
└── docs/
    ├── how-it-works.md               # logic explained step by step
    ├── wiring.md                     # wiring guide and troubleshooting
    └── images/                       # add photos and circuit diagrams here
```

> The Arduino IDE needs the sketch folder to have the same name as the `.ino`
> file, which is why each sketch sits in its own folder.

## Getting started

### Option 1: Arduino IDE

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Clone or download this repository:
   ```bash
   git clone https://github.com/<your-username>/smart-traffic-light.git
   ```
3. Open `src/smart_traffic_light/smart_traffic_light.ino` (it will open `config.h` as a second tab).
4. Select **Tools > Board > Arduino Uno** and choose the correct **Port**.
5. Click **Upload**.
6. Open **Tools > Serial Monitor** and set it to **9600 baud** to watch the system work.

### Option 2: Arduino CLI

```bash
arduino-cli core install arduino:avr
arduino-cli compile --fqbn arduino:avr:uno src/smart_traffic_light
arduino-cli upload -p <your-port> --fqbn arduino:avr:uno src/smart_traffic_light
```

## Testing your build

Upload these sketches **before** the main program to check your wiring.

| Sketch | What it does |
|---|---|
| `tests/led_test` | Lights every LED in turn (Red, Yellow, Green for each lane) |
| `tests/sensor_test` | Prints BLOCKED or clear for each sensor in the Serial Monitor |

If something does not work, see the troubleshooting table in [docs/wiring.md](docs/wiring.md).

## Configuration

All settings are in [`src/smart_traffic_light/config.h`](src/smart_traffic_light/config.h).

| Setting | Default | Meaning |
|---|---|---|
| `NUM_LANES` | 4 | Number of lanes |
| `MIN_GREEN` | 5000 ms | Shortest green time |
| `MAX_GREEN` | 20000 ms | Longest green time |
| `TIME_PER_VEHICLE` | 2000 ms | Extra green time for each waiting vehicle |
| `YELLOW_TIME` | 2000 ms | Yellow light duration |
| `ALL_RED_TIME` | 1000 ms | Safety gap with all lanes red |
| `MAX_WAIT` | 60000 ms | A lane waiting longer than this gets priority |

For a faster demo, try `MIN_GREEN = 3000` and `TIME_PER_VEHICLE = 1000`.

## Example Serial Monitor output

Example output from a simulated run with different traffic on each lane:

```
Smart Traffic Light System Starting...
Vehicle detected on Lane 3  | Count = 1
----------------------------------
Lane 3 GREEN for 7 sec  (vehicles waiting: 1)
Vehicle detected on Lane 1  | Count = 1
Vehicle detected on Lane 2  | Count = 1
Vehicle detected on Lane 1  | Count = 2
Vehicle detected on Lane 1  | Count = 3
Vehicle detected on Lane 1  | Count = 4
Vehicle detected on Lane 1  | Count = 5
Vehicle detected on Lane 1  | Count = 6
Waiting -> L1: 6   L2: 1   L3: 0   L4: 0   
----------------------------------
Lane 1 GREEN for 17 sec  (vehicles waiting: 6)
Vehicle detected on Lane 3  | Count = 1
Vehicle detected on Lane 3  | Count = 2
Vehicle detected on Lane 3  | Count = 3
Vehicle detected on Lane 3  | Count = 4
Vehicle detected on Lane 3  | Count = 5
Vehicle detected on Lane 2  | Count = 2
Vehicle detected on Lane 4  | Count = 1
Vehicle detected on Lane 2  | Count = 3
Vehicle detected on Lane 3  | Count = 6
Vehicle detected on Lane 2  | Count = 4
Vehicle detected on Lane 2  | Count = 5
Vehicle detected on Lane 3  | Count = 7
Vehicle detected on Lane 3  | Count = 8
Vehicle detected on Lane 2  | Count = 6
Vehicle detected on Lane 2  | Count = 7
Waiting -> L1: 0   L2: 7   L3: 8   L4: 1   
----------------------------------
Lane 3 GREEN for 20 sec  (vehicles waiting: 8)
```

Lane 3 had the most vehicles (8) when the second cycle was chosen, so it received the maximum green time of 20 seconds.

## Trying it without hardware

- **Push buttons:** the sensor pins use `INPUT_PULLUP` and treat LOW as a detected vehicle, so a push button connected between a sensor pin and GND behaves like a vehicle passing.
- **Simulator:** the sketch can be run in an online Arduino simulator such as [Wokwi](https://wokwi.com). Use an Arduino Uno, 12 LEDs, and 4 push buttons on A0 to A3 wired to GND.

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

## License

This project is released under the [MIT License](LICENSE).
