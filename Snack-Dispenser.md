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

**File:** `SmartSnackDispenser.ino`

```cpp
#include <Servo.h> // Importing the library to control the servo motor

// Creating an object for the servo motor
Servo dispenserServo;

// Defining the Arduino pins connected to each component
const int touchPin = 2; // Touch sensor connected to D2
const int irPin = 3;    // IR sensor connected to D3
const int servoPin = 9; // Servo motor connected to D9

// Setting the servo angles for opening and closing the flap
const int closedAngle = 0;  // 0 degrees when closed
const int openAngle = 160;  // 160 degrees when open

// The IR sensor returns LOW when it detects the closed flap
const int irClosedState = LOW;


// Function to check if the touch sensor is tapped again
// 1000 means wait for 1 second
// 0 means keep waiting until another tap is detected
bool waitForNextTap(unsigned long timeout) {

  // Recording the time when we start waiting
  unsigned long startTime = millis();

  // Used to check if the previous touch has been released
  bool released = false;

  // Keep checking the sensor until the time runs out
  // If timeout is 0, the loop continues without a time limit
  while (timeout == 0 || millis() - startTime < timeout) {

    // First check if the finger has been removed
    if (!released) {
      if (digitalRead(touchPin) == LOW) {

        delay(30); // Small delay to confirm the release

        if (digitalRead(touchPin) == LOW) {
          released = true;
        }
      }
    }

    // Once released, check if the sensor is touched again
    else if (digitalRead(touchPin) == HIGH) {

      delay(30); // Making sure it is an actual touch

      if (digitalRead(touchPin) == HIGH) {
        return true; // Another tap was detected
      }
    }
  }

  // Return false if no tap was detected within the given time
  return false;
}


// Setup runs only once when the Arduino is powered on
void setup() {

  // Setting the touch and IR sensor pins as inputs
  pinMode(touchPin, INPUT);
  pinMode(irPin, INPUT);

  // Connecting the servo object to pin D9
  dispenserServo.attach(servoPin);

  // Setting the initial servo position to 0 degrees
  // This keeps the dispenser flap closed at startup
  dispenserServo.write(closedAngle);

  // Initializing serial communication at 9600 baud
  // This sets the rate for the Arduino to communicate with the PC
  Serial.begin(9600);

  // Printing a message to show that initialization is complete
  Serial.println("Snack dispenser ready");
}


// Main loop keeps running as long as the Arduino is powered
void loop() {

  // Checking if the touch sensor has been activated
  if (digitalRead(touchPin) == HIGH) {

    delay(30); // Small delay to confirm the touch

    // If the sensor is no longer touched, ignore the input
    if (digitalRead(touchPin) != HIGH) {
      return;
    }

    // First tap has been detected
    // Now we wait for 1 second to check for another tap
    Serial.println("First tap detected");
    Serial.println("Waiting 1 second for second tap");

    // If another tap is detected within 1 second,
    // the function returns true and loading mode starts
    if (waitForNextTap(1000)) {

      // LOADING MODE

      Serial.println("Second tap detected");
      Serial.println("Loading mode activated");

      // Rotating the servo to 160 degrees to open the flap
      dispenserServo.write(openAngle);
      Serial.println("Flap commanded open for loading");

      // Waiting indefinitely for another tap
      // The flap stays open until the sensor is touched again
      waitForNextTap(0);

      // Once another tap is detected, close the flap
      // This ends loading mode and returns to normal operation
      Serial.println("Next tap detected");
      dispenserServo.write(closedAngle);
      Serial.println("Loading mode deactivated - flap closing");
    }

    else {

      // NORMAL DISPENSING MODE
      // Runs when no second tap is detected within 1 second

      Serial.println("No second tap - normal mode");

      // Reading the IR sensor to check the flap position
      int irState = digitalRead(irPin);

      // If the IR sensor detects the closed flap, start dispensing
      if (irState == irClosedState) {

        Serial.println("Flap detected closed");
        Serial.println("Dispensing snack");

        // Opening the flap by rotating the servo to 160 degrees
        dispenserServo.write(openAngle);

        // Keeping the flap open for 2 seconds
        delay(2000);

        // Rotating the servo back to 0 degrees to close the flap
        dispenserServo.write(closedAngle);

        // Giving the servo 1 second to finish closing
        delay(1000);

        // Printing a message after the dispensing cycle finishes
        Serial.println("Dispensing cycle finished");
      }

      else {

        // If the IR sensor does not detect the closed flap,
        // the servo will not move and dispensing is cancelled
        Serial.println("Flap not detected closed");
        Serial.println("Dispensing cancelled");
      }
    }

    // Waiting for the finger to be removed from the sensor
    // This prevents the same touch from starting another cycle
    while (digitalRead(touchPin) == HIGH) {
      delay(10);
    }

    // The system is ready to accept another touch
    Serial.println("Ready for next input");
  }
}
```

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
