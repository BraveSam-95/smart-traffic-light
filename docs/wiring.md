# Wiring Guide

This page explains how to connect everything to the Arduino Uno.

## Components

| Component | Quantity | Notes |
|---|---|---|
| Arduino Uno (or compatible) | 1 | Any 5V board with enough pins will work |
| IR obstacle sensor module (e.g. FC-51) | 4 | One per lane |
| Red LED | 4 | One per lane |
| Yellow LED | 4 | One per lane |
| Green LED | 4 | One per lane |
| 220 Ω resistor | 12 | One per LED |
| Breadboard | 1 or more | |
| Jumper wires | ~40 | |
| USB cable | 1 | For power and uploading |

## Pin map

The same table lives in `src/smart_traffic_light/config.h`.

| Lane | Direction | Red | Yellow | Green | IR sensor |
|---|---|---|---|---|---|
| 1 | North | D2 | D3 | D4 | A0 |
| 2 | East | D5 | D6 | D7 | A1 |
| 3 | South | D8 | D9 | D10 | A2 |
| 4 | West | D11 | D12 | D13 | A3 |

## Wiring one LED

```
Arduino pin ──► 220 Ω resistor ──► LED long leg (+)
                                     LED short leg (–) ──► GND
```

Repeat for all 12 LEDs. The long leg of the LED is the positive side.
If an LED does not light, try turning it around.

## Wiring one IR sensor

| Sensor pin | Connect to |
|---|---|
| VCC | 5V |
| GND | GND |
| OUT | A0 / A1 / A2 / A3 (see table above) |

The sensor output goes **LOW** when it detects an object. The code uses
`INPUT_PULLUP` and treats LOW as "vehicle detected".

## Where to place the sensors

- Put each sensor at the **stop line** of its lane, facing the road.
- Every vehicle must pass in front of the sensor, one at a time.
- Keep the sensor pointing away from direct sunlight and bright lamps,
  because infrared sensors can be confused by strong light.
- Use the small screw (potentiometer) on the module to set the detection
  distance. For model cars, a few centimetres is usually enough.

## Troubleshooting

| Problem | What to check |
|---|---|
| An LED never lights | Direction of the LED, resistor connected, correct pin in `config.h` |
| All LEDs of a lane stay off | Run `tests/led_test` to find the faulty LED or wire |
| A lane is always counting vehicles | Sensor too sensitive or facing a wall. Turn the potentiometer |
| A lane never counts vehicles | Sensor too weak or too far from the road. Run `tests/sensor_test` |
| One vehicle is counted twice | Sensor range too long and seeing the next car. Reduce range |
| Counts are random | Sunlight on the sensor, or loose jumper wires |
