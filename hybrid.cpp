#include <Servo.h>

// =====================
// SERVOS
// =====================
Servo indexServo, middleServo, ringServo;
Servo pinkyServo, thumbBaseServo, thumbFoldServo;

// =====================
// PINS
// =====================
#define PIN_INDEX 3
#define PIN_MIDDLE 5
#define PIN_RING 6
#define PIN_PINKY 9
#define PIN_TB 10
#define PIN_TF 11

#define EMG_PIN A0
#define LO_PLUS 10
#define LO_MINUS 11

// =====================
// MODE
// =====================
enum Mode { GUI_MODE, EMG_MODE };
Mode currentMode = GUI_MODE;

// =====================
// LIMITS {fold, open}
// =====================
int indexLim[2]  = {0, 180};
int middleLim[2] = {0, 180};
int ringLim[2]   = {180, 160};
int pinkyLim[2]  = {0, 90};
int tbLim[2]     = {0, 180};
int tfLim[2]     = {0, 180};

// =====================
String input = "";

// EMG tuning
int emgMin = 300;
int emgMax = 900;

// =====================
void setup() {
  Serial.begin(9600);

  indexServo.attach(PIN_INDEX);
  middleServo.attach(PIN_MIDDLE);
  ringServo.attach(PIN_RING);
  pinkyServo.attach(PIN_PINKY);
  thumbBaseServo.attach(PIN_TB);
  thumbFoldServo.attach(PIN_TF);

  pinMode(LO_PLUS, INPUT);
  pinMode(LO_MINUS, INPUT);

  openHand();
}

// =====================
void loop() {
  readSerial();

  if (currentMode == EMG_MODE) {
    runEMG();
  }
}

// =====================
// SERIAL
// =====================
void readSerial() {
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

// =====================
void processCommand(String cmd) {
  cmd.trim();

  // MODE SWITCH
  if (cmd == "MODE:GUI") {
    currentMode = GUI_MODE;
    Serial.println("GUI MODE");
    return;
  }
  if (cmd == "MODE:EMG") {
    currentMode = EMG_MODE;
    Serial.println("EMG MODE");
    return;
  }

  if (currentMode != GUI_MODE) return;

  // INDIVIDUAL CONTROL
  if (cmd.startsWith("I:")) moveServo(indexServo, indexLim, getValue(cmd));
  else if (cmd.startsWith("M:")) moveServo(middleServo, middleLim, getValue(cmd));
  else if (cmd.startsWith("R:")) moveServo(ringServo, ringLim, getValue(cmd));
  else if (cmd.startsWith("P:")) moveServo(pinkyServo, pinkyLim, getValue(cmd));
  else if (cmd.startsWith("TB:")) moveServo(thumbBaseServo, tbLim, getValue(cmd));
  else if (cmd.startsWith("TF:")) moveServo(thumbFoldServo, tfLim, getValue(cmd));

  else if (cmd == "ALL:OPEN") openHand();
  else if (cmd == "ALL:CLOSE") closeHand();
}

// =====================
// EMG CONTROL (IMPROVED)
// =====================
void runEMG() {

  // Check electrode connection
  if (digitalRead(LO_PLUS) || digitalRead(LO_MINUS)) {
    Serial.println("NO ELECTRODES");
    return;
  }

  // Smooth signal
  int val = 0;
  for (int i = 0; i < 10; i++) {
    val += analogRead(EMG_PIN);
  }
  val /= 10;

  // Clamp noise
  val = constrain(val, emgMin, emgMax);

  // Convert to grip strength
  int grip = map(val, emgMin, emgMax, 0, 180);

  // Apply to all fingers
  moveServo(indexServo, indexLim, grip);
  moveServo(middleServo, middleLim, grip);
  moveServo(ringServo, ringLim, grip);
  moveServo(pinkyServo, pinkyLim, grip);
  moveServo(thumbBaseServo, tbLim, grip);
  moveServo(thumbFoldServo, tfLim, grip);

  delay(30);
}

// =====================
// HELPERS
// =====================
int getValue(String cmd) {
  int i = cmd.indexOf(':');
  return cmd.substring(i + 1).toInt();
}

void moveServo(Servo &s, int lim[2], int val) {
  int angle = map(val, 0, 180, lim[0], lim[1]);
  s.write(angle);
}

// =====================
// HAND ACTIONS
// =====================
void openHand() {
  indexServo.write(indexLim[1]);
  middleServo.write(middleLim[1]);
  ringServo.write(ringLim[1]);
  pinkyServo.write(pinkyLim[1]);
  thumbBaseServo.write(tbLim[1]);
  thumbFoldServo.write(tfLim[1]);
}

void closeHand() {
  indexServo.write(indexLim[0]);
  middleServo.write(middleLim[0]);
  ringServo.write(ringLim[0]);
  pinkyServo.write(pinkyLim[0]);
  thumbBaseServo.write(tbLim[0]);
  thumbFoldServo.write(tfLim[0]);
}