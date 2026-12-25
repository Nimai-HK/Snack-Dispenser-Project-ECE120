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

        // Keeping the flap open for 5 seconds
        delay(5000);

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
