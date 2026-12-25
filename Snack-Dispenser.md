# Smart Snack Dispenser

**Arduino Uno | TTP223 Touch Sensor | IR Sensor | SG90 Servo**

## 1. Working Principle

The touch sensor controls two operating modes:

| Input | Operation |
|---|---|
| First tap | Wait 1 second for another tap |
| No second tap | Check the IR sensor and dispense if the flap is closed |
| Second tap within 1 second | Enter loading mode and open the flap |
| Next tap during loading | Close the flap and exit loading mode |
| Following tap | Begin a new tap sequence |

**Normal mode:** The servo opens the flap to **160°**, holds it for **2 seconds**, then returns to **0°**. The IR sensor checks the flap before this cycle begins.

**Loading mode:** The servo opens to **160°** and remains there until another tap closes it. The IR check is skipped in loading mode.

## 2. Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| TTP223 touch sensor | 1 |
| IR sensor module | 1 |
| SG90 servo motor | 1 |
| Half-size breadboard | 1 |
| Jumper wires | As required |
| Snack container / cardboard model | 1 |

## 3. Connections

All three modules receive power from the **Arduino Uno 5V and GND pins** through the half-size breadboard's power rails. The connections are **parallel**, not series.

| Device | Pin / Wire | Connection |
|---|---|---|
| Touch sensor | VCC | Breadboard +5V rail |
| Touch sensor | GND | Breadboard GND rail |
| Touch sensor | OUT | Arduino D2 |
| IR sensor | VCC | Breadboard +5V rail |
| IR sensor | GND | Breadboard GND rail |
| IR sensor | OUT | Arduino D3 |
| SG90 servo | Red | Breadboard +5V rail |
| SG90 servo | Brown / Black | Breadboard GND rail |
| SG90 servo | Orange / Yellow | Arduino D9 |
| Arduino Uno | 5V | Breadboard +5V rail |
| Arduino Uno | GND | Breadboard GND rail |

**Power note:** This documents the current prototype wiring. The servo can draw enough current to cause unstable operation or Arduino resets, especially under load. If that occurs, power the servo from a suitable regulated 5V supply and connect the supply ground to Arduino GND. Check that the IR module supports 5V. Some breadboards have interrupted power rails; bridge any gaps if necessary.

## 4. Rough Wiring Sketch

```text
                       ARDUINO UNO
                    +----------------+
 Touch OUT ---------| D2             |
 IR OUT ------------| D3             |
 Servo signal ------| D9             |
                    |                |
                    | 5V --------+  |
                    | GND ------+|  |
                    +-----------||---+
                                ||
                    HALF BREADBOARD
                    (POWER RAILS)
                    +---------------------------+
 Arduino 5V ------->| +  +  +  +  +  +  +  +   |---- Touch VCC
                    |                       |   |---- IR VCC
                    |                       +---|---- Servo RED
 Arduino GND ------>| -  -  -  -  -  -  -  -   |---- Touch GND
                    |                       |   |---- IR GND
                    |                       +---|---- Servo BROWN
                    +---------------------------+

 All VCC connections share the +5V rail.
 All GND connections share the GND rail.
 Signal wires go directly to D2, D3 and D9.
```

*Conceptual sketch. The rail layout and continuity depend on the breadboard.*

## 5. Flap Placement (Side View)

```text
           Snack Container
         +------------------+
         |      Snacks      |
         |                  |
         |    [ FLAP ]------|---- SG90 servo
         |       ^          |
         |       |          |
         |    IR sensor     |
         +------------------+
                Exit
```

The IR sensor faces the flap and detects it in the **closed** position. The servo moves between **0° (closed)** and **160° (open)**. These angles depend on the mechanical mounting.

## 6. Arduino Code

Code used for this project is present in the linked file.
**File:** [arduino_code_ino.cpp](arduino_code_ino.cpp)

## 7. Code Reference

| Function / value | Purpose |
|---|---|
| `Serial.begin(9600)` | Starts serial communication at 9600 baud |
| `Serial.println()` | Prints status messages to the Serial Monitor |
| `digitalRead()` | Reads the touch or IR sensor output |
| `waitForNextTap(1000)` | Checks for a second tap within 1 second |
| `waitForNextTap(0)` | Waits indefinitely for the tap that exits loading mode |
| `dispenserServo.write(160)` | Commands the open position |
| `dispenserServo.write(0)` | Commands the closed position |
| `delay(2000)` | Keeps the flap open for 2 seconds in normal mode |

## 8. Testing

1. Connect the Arduino and open the Serial Monitor at **9600 baud**.
2. Tap once and release. If the IR sensor detects the closed flap, normal dispensing begins after the 1-second window.
3. Tap twice within 1 second, releasing between taps. The flap should open and remain open.
4. Tap again to close the flap and exit loading mode.
5. The next tap starts a new 1-second check.
6. If the IR module's closed-flap reading is `HIGH`, change `irClosedState` from `LOW` to `HIGH`.

**Operating assumptions:** The TTP223 outputs `HIGH` when touched. The IR module outputs `LOW` when the flap is closed. The 1-second interval includes the time needed to release the first tap. The IR sensor is checked only before normal dispensing, and servo commands do not independently confirm the flap position.
