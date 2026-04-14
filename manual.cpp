#include <Servo.h>

// Create servo objects
Servo indexServo;
Servo middleServo;
Servo ringServo;
Servo pinkyServo;
Servo thumbBaseServo;
Servo thumbFoldServo;

// Pin assignments (change if needed)
#define PIN_INDEX 3
#define PIN_MIDDLE 5
#define PIN_RING 6
#define PIN_PINKY 9
#define PIN_TB 10
#define PIN_TF 11

String input = "";

void setup() {
  Serial.begin(9600);

  indexServo.attach(PIN_INDEX);
  middleServo.attach(PIN_MIDDLE);
  ringServo.attach(PIN_RING);
  pinkyServo.attach(PIN_PINKY);
  thumbBaseServo.attach(PIN_TB);
  thumbFoldServo.attach(PIN_TF);

  openHand(); // default position
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n') {
      processCommand(input);
      input = "";
    } else {
      input += c;
    }
  }
}

// =========================
// COMMAND PROCESSING
// =========================
void processCommand(String cmd) {
  cmd.trim();

  // Individual finger control
  if (cmd.startsWith("I:")) {
    indexServo.write(getValue(cmd));
  }
  else if (cmd.startsWith("M:")) {
    middleServo.write(getValue(cmd));
  }
  else if (cmd.startsWith("R:")) {
    ringServo.write(getValue(cmd));
  }
  else if (cmd.startsWith("P:")) {
    pinkyServo.write(getValue(cmd));
  }
  else if (cmd.startsWith("TB:")) {
    thumbBaseServo.write(getValue(cmd));
  }
  else if (cmd.startsWith("TF:")) {
    thumbFoldServo.write(getValue(cmd));
  }

  // All commands
  else if (cmd == "ALL:OPEN") {
    openHand();
  }
  else if (cmd == "ALL:CLOSE") {
    closeHand();
  }

  // Gestures
  else if (cmd.startsWith("G:")) {
    int gesture = getValue(cmd);
    performGesture(gesture);
  }
}

// =========================
// HELPER FUNCTIONS
// =========================
int getValue(String cmd) {
  int colonIndex = cmd.indexOf(':');
  return cmd.substring(colonIndex + 1).toInt();
}

// =========================
// HAND ACTIONS
// =========================
void openHand() {
  indexServo.write(0);
  middleServo.write(0);
  ringServo.write(0);
  pinkyServo.write(0);
  thumbBaseServo.write(0);
  thumbFoldServo.write(0);
}

void closeHand() {
  indexServo.write(180);
  middleServo.write(180);
  ringServo.write(180);
  pinkyServo.write(180);
  thumbBaseServo.write(180);
  thumbFoldServo.write(180);
}

// =========================
// GESTURES
// =========================
void performGesture(int g) {
  switch (g) {
    case 1: // Only index up
      closeHand();
      indexServo.write(0);
      break;

    case 2: // Peace sign
      closeHand();
      indexServo.write(0);
      middleServo.write(0);
      break;

    case 3: // Three fingers
      closeHand();
      indexServo.write(0);
      middleServo.write(0);
      ringServo.write(0);
      break;

    case 4: // Rock sign
      closeHand();
      indexServo.write(0);
      pinkyServo.write(0);
      break;
  }
}