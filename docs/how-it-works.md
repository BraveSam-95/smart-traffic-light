# How It Works

## The problem with a normal traffic light

A fixed-time traffic light gives every lane the same green time, for example
20 seconds each. If Lane 1 has 10 cars and Lane 3 has none, Lane 3 still gets
its full green time while the cars in Lane 1 keep waiting. That wastes time.

## The idea

Count the vehicles on every lane and give the busiest lane the green light
first, for a longer time.

## Step 1 - Counting vehicles

Each lane has one IR sensor. A vehicle is counted only when the sensor changes
from **clear** to **blocked**. This is called edge detection.

```
sensor:  clear  clear  BLOCKED BLOCKED BLOCKED clear
                       ▲
                       counted once here, not three times
```

The sensors are checked every 20 ms. Vehicles on the lane that is currently
green are **not** counted, because they are leaving the junction.

## Step 2 - Choosing the next lane

The function `chooseNextLane()` follows three rules in order:

1. **Priority rule** - a lane that has vehicles and has waited longer than
   `MAX_WAIT` (60 s) goes first. This stops a quiet lane from being ignored
   forever.
2. **Density rule** - otherwise choose the lane with the **most** vehicles.
   If two lanes have the same count, they take turns, because checking starts
   from the lane after the last green one.
3. **Default rule** - if no vehicles are waiting anywhere, simply move to the
   next lane in order.

## Step 3 - Deciding the green time

```
green time = MIN_GREEN + (vehicles waiting x TIME_PER_VEHICLE)
green time is never more than MAX_GREEN
```

With the default settings (5 s minimum, 2 s per vehicle, 20 s maximum):

| Vehicles waiting | Green time |
|---|---|
| 0 | 5 s |
| 3 | 11 s |
| 6 | 17 s |
| 8 | 21 s, limited to 20 s |

## Step 4 - The signal cycle

```
GREEN (calculated time)  ->  YELLOW (2 s)  ->  RED  ->  all-red gap (1 s)  ->  next lane
```

The all-red gap gives vehicles still in the junction time to clear before the
next lane starts.

## Why `waitAndCount()` instead of `delay()`

The Arduino's `delay()` stops the program completely. Any vehicle that passes
a sensor during a delay would be missed. `waitAndCount()` waits in small 20 ms
steps and checks all sensors each time, so vehicles are counted even while a
light is green or yellow.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Count vehicles on all lanes]
    B --> C{Any lane with vehicles waiting more than 60 s?}
    C -- Yes --> D[Choose that lane]
    C -- No --> E{Any vehicles waiting?}
    E -- Yes --> F[Choose the lane with the most vehicles]
    E -- No --> G[Choose the next lane in order]
    D --> H["Green time = 5 s + 2 s per vehicle, max 20 s"]
    F --> H
    G --> H
    H --> I[Green, then Yellow, then Red, then all-red gap]
    I --> B
```
