#include <Servo.h>
#include <SoftwareSerial.h>

// =================================================
// PIN CONFIGURATION
// =================================================

// Ultrasonic sensor
const int PIN_TRIG = 9;
const int PIN_ECHO = 8;

// Servo
const int PIN_SERVO = 10;

// L298N motor driver
const int PIN_IN1 = 5;
const int PIN_IN2 = 4;
const int PIN_IN3 = 3;
const int PIN_IN4 = 2;

const int PIN_ENA = 6;
const int PIN_ENB = 11;

// HC-05 Bluetooth
const int PIN_BT_RX = 12;  // Arduino RX <- HC-05 TXD
const int PIN_BT_TX = 7;   // Arduino TX -> divider -> HC-05 RXD

SoftwareSerial bt(PIN_BT_RX, PIN_BT_TX);

Servo scanServo;

// =================================================
// BLUETOOTH AND SERIAL CONFIGURATION
// =================================================

const long USB_BAUD = 115200;
const long BT_BAUD = 9600;

// =================================================
// ROBOT SETTINGS
// =================================================

const int STOP_DIST_CM = 25;
const int BACK_TIME_MS = 400;

const int MIN_PWM = 70;
const int TURN_SPEED = 100;

int speedVal = 85;
int DRIVE_BURST_MS = 1500;

int LEFT_TRIM = 0;
int RIGHT_TRIM = 0;

// Turning calibration
int msPerDeg = 5;

const int TURN_PULSE_MS = 60;
const int TURN_PAUSE_MS = 90;

// Servo scanning
const int SERVO_ORIGIN = 90;

const int ANGLES[] = {30, 60, 90, 120, 150};

const int N = 5;

const int SERVO_STEP_DEG = 1;
const int SERVO_STEP_DELAY_MS = 25;
const int SERVO_SETTLE_MS = 300;

const int PAUSE_AFTER_SCAN_MS = 400;
const int PAUSE_AFTER_MOVE_MS = 300;

// =================================================
// GLOBAL VARIABLES
// =================================================

int dist[N];

bool autoMode = true;

int motion = 0;
//  1 = Forward
// -1 = Backward
//  0 = Stopped / Turning

int curAngle = SERVO_ORIGIN;

int lastValid = 999;

// =================================================
// FUNCTION DECLARATIONS
// =================================================

void handleSerial();
void handleStream(Stream &s);

long readOnce();
int readCm();

void moveServo(int angle);
void scanPath();

void setSpeed(int left, int right);
void setLeft(int dir);
void setRight(int dir);

void forward();
void backward();
void turnLeft();
void turnRight();
void stopMotors();

void turnByAngle(int degrees);
void shortMove();

void sendStatus(Stream &s, const char *message);

// =================================================
// STATUS MESSAGES
// =================================================

void sendStatus(Stream &s, const char *message) {
  s.println(message);
}

// =================================================
// ULTRASONIC SENSOR
// =================================================

long readOnce() {

  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(PIN_TRIG, LOW);

  long us = pulseIn(PIN_ECHO, HIGH, 25000UL);

  return us == 0 ? -1 : us / 58;
}

int readCm() {

  long values[3];
  int count = 0;

  for (int i = 0; i < 3; i++) {

    long d = readOnce();

    if (d > 0) {
      values[count++] = d;
    }

    delay(8);
  }

  if (count == 0) {
    return (lastValid < 40) ? 1 : 999;
  }

  // Sort readings
  for (int i = 0; i < count - 1; i++) {

    for (int j = i + 1; j < count; j++) {

      if (values[j] < values[i]) {

        long temp = values[i];
        values[i] = values[j];
        values[j] = temp;
      }
    }
  }

  int distance = values[count / 2];

  lastValid = distance;

  return distance;
}

// =================================================
// SERVO MOVEMENT
// =================================================

void moveServo(int angle) {

  while (curAngle != angle) {

    int diff = angle - curAngle;

    if (abs(diff) <= SERVO_STEP_DEG) {
      curAngle = angle;
    }
    else {
      curAngle += (diff > 0)
                  ? SERVO_STEP_DEG
                  : -SERVO_STEP_DEG;
    }

    scanServo.write(curAngle);

    delay(SERVO_STEP_DELAY_MS);

    // Check Bluetooth commands during scanning
    handleSerial();

    if (!autoMode) {
      return;
    }
  }

  delay(SERVO_SETTLE_MS);
}

// =================================================
// MOTOR CONTROL
// =================================================

void setSpeed(int left, int right) {

  analogWrite(PIN_ENA, constrain(left, 0, 255));

  analogWrite(PIN_ENB, constrain(right, 0, 255));
}

void setLeft(int dir) {

  digitalWrite(PIN_IN1, dir > 0);
  digitalWrite(PIN_IN2, dir < 0);
}

void setRight(int dir) {

  digitalWrite(PIN_IN3, dir > 0);
  digitalWrite(PIN_IN4, dir < 0);
}

void forward() {

  setSpeed(
    speedVal + LEFT_TRIM,
    speedVal + RIGHT_TRIM
  );

  setLeft(1);
  setRight(1);

  motion = 1;
}

void backward() {

  setSpeed(
    speedVal + LEFT_TRIM,
    speedVal + RIGHT_TRIM
  );

  setLeft(-1);
  setRight(-1);

  motion = -1;
}

void turnLeft() {

  setSpeed(TURN_SPEED, TURN_SPEED);

  setLeft(-1);
  setRight(1);

  motion = 0;
}

void turnRight() {

  setSpeed(TURN_SPEED, TURN_SPEED);

  setLeft(1);
  setRight(-1);

  motion = 0;
}

void stopMotors() {

  setLeft(0);
  setRight(0);

  setSpeed(0, 0);

  motion = 0;
}

// =================================================
// TURN CALIBRATION
// =================================================

void turnByAngle(int degrees) {

  if (degrees == 0) {
    return;
  }

  long remaining =
    (long)abs(degrees) * msPerDeg;

  while (remaining > 0) {

    int on = (remaining < TURN_PULSE_MS)
             ? (int)remaining
             : TURN_PULSE_MS;

    if (degrees > 0) {
      turnLeft();
    }
    else {
      turnRight();
    }

    delay(on);

    stopMotors();

    remaining -= on;

    if (remaining > 0) {
      delay(TURN_PAUSE_MS);
    }
  }

  delay(300);
}

// =================================================
// ULTRASONIC SCANNING
// =================================================

void scanPath() {

  moveServo(ANGLES[0]);

  if (!autoMode) return;

  for (int i = 0; i < N; i++) {

    moveServo(ANGLES[i]);

    if (!autoMode) return;

    dist[i] = readCm();

    // Distance data goes to USB Serial Monitor
    Serial.print("D,");
    Serial.print(ANGLES[i]);
    Serial.print(",");
    Serial.println(dist[i]);
  }

  moveServo(SERVO_ORIGIN);
}

// =================================================
// OBSTACLE WARNING
// =================================================

void warnBlocked() {

  Serial.println("WARN,blocked");

  bt.println("WARN,blocked");
}

// =================================================
// AUTOMATIC MOVEMENT
// =================================================

void shortMove() {

  forward();

  unsigned long start = millis();

  while (
    millis() - start <
    (unsigned long)DRIVE_BURST_MS
  ) {

    handleSerial();

    if (!autoMode) {
      break;
    }

    int d = readCm();

    if (d <= STOP_DIST_CM) {

      warnBlocked();

      break;
    }
  }

  stopMotors();
}

// =================================================
// BLUETOOTH COMMAND HANDLER
// =================================================

void handleStream(Stream &s) {

  while (s.available()) {

    char c = toupper(s.read());

    // Ignore Android line endings
    if (c == '\r' || c == '\n') {
      continue;
    }

    switch (c) {

      // AUTOMATIC MODE
      case 'A':

        stopMotors();

        autoMode = true;

        s.println("MODE,A");

        break;

      // MANUAL MODE
      case 'M':

        autoMode = false;

        stopMotors();

        s.println("MODE,M");

        break;

      // SPEED CONTROL
      case 'V': {

        int value = s.parseInt();

        if (value >= MIN_PWM && value <= 255) {

          speedVal = value;

          if (motion == 1) forward();
          else if (motion == -1) backward();

          s.print("SPEED,");
          s.println(speedVal);
        }
        else {

          s.println("ERR,SPEED_RANGE");
        }

        break;
      }

      // AUTOMATIC MOVEMENT TIME
      case 'D': {

        int value = s.parseInt();

        if (value >= 100 && value <= 10000) {

          DRIVE_BURST_MS = value;

          s.print("BURST_MS,");
          s.println(DRIVE_BURST_MS);
        }
        else {

          s.println("ERR,BURST_RANGE");
        }

        break;
      }

      // TURN CALIBRATION
      case 'T': {

        int value = s.parseInt();

        if (value >= 1 && value <= 30) {

          msPerDeg = value;

          s.print("MS_PER_DEG,");
          s.println(msPerDeg);
        }
        else {

          s.println("ERR,TURN_RANGE");
        }

        break;
      }

      // 90 DEGREE CALIBRATION TEST
      case 'C':

        stopMotors();

        turnByAngle(90);

        s.println("CALIB,90");

        break;

      // FORWARD
      case 'F':

        if (!autoMode) {

          forward();

          s.println("OK,FORWARD");
        }
        else {

          s.println("ERR,SEND_M_FIRST");
        }

        break;

      // BACKWARD
      case 'B':

        if (!autoMode) {

          backward();

          s.println("OK,BACKWARD");
        }
        else {

          s.println("ERR,SEND_M_FIRST");
        }

        break;

      // LEFT
      case 'L':

        if (!autoMode) {

          turnLeft();

          s.println("OK,LEFT");
        }
        else {

          s.println("ERR,SEND_M_FIRST");
        }

        break;

      // RIGHT
      case 'R':

        if (!autoMode) {

          turnRight();

          s.println("OK,RIGHT");
        }
        else {

          s.println("ERR,SEND_M_FIRST");
        }

        break;

      // STOP
      case 'S':

        stopMotors();

        autoMode = false;

        s.println("OK,STOP");

        break;

      default:

        s.print("ERR,UNKNOWN_COMMAND,");
        s.println(c);

        break;
    }
  }
}

// =================================================
// READ BOTH SERIAL CONNECTIONS
// =================================================

void handleSerial() {

  handleStream(Serial);

  handleStream(bt);
}

// =================================================
// SETUP
// =================================================

void setup() {

  // USB Serial
  Serial.begin(115200);
  Serial.setTimeout(30);

  // Bluetooth Serial
  bt.begin(9600);
  bt.setTimeout(30);

  // Sensor pins
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  // Motor pins
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);

  pinMode(PIN_IN3, OUTPUT);
  pinMode(PIN_IN4, OUTPUT);

  pinMode(PIN_ENA, OUTPUT);
  pinMode(PIN_ENB, OUTPUT);

  // Servo
  scanServo.attach(PIN_SERVO);

  scanServo.write(SERVO_ORIGIN);

  // Stop motors initially
  stopMotors();

  delay(1000);

  Serial.println("ROBOT READY");
  Serial.println("USB: 115200");
  Serial.println("HC-05: 9600");

  bt.println("ROBOT READY");
  bt.println("HC-05 CONNECTED");
  bt.println("SEND M FOR MANUAL MODE");
}

// =================================================
// MAIN LOOP
// =================================================

void loop() {

  // Always check commands first
  handleSerial();

  // MANUAL MODE
  if (!autoMode) {

    // Safety: stop if obstacle is detected ahead
    if (motion == 1 && readCm() < 20) {

      stopMotors();

      warnBlocked();
    }

    delay(40);

    return;
  }

  // AUTOMATIC MODE

  stopMotors();

  // Scan surroundings
  scanPath();

  // Do not continue automatic movement
  // if manual mode was selected during scanning
  if (!autoMode) {
    stopMotors();
    return;
  }

  delay(PAUSE_AFTER_SCAN_MS);

  // Check front directions
  bool frontClear =
    dist[1] >= STOP_DIST_CM &&
    dist[2] >= STOP_DIST_CM &&
    dist[3] >= STOP_DIST_CM;

  if (frontClear) {

    // Move forward
    shortMove();

  }

  else {

    // Find direction with maximum distance
    int best = 0;

    for (int i = 1; i < N; i++) {

      if (dist[i] > dist[best]) {
        best = i;
      }
    }

    // All directions blocked
    if (dist[best] < STOP_DIST_CM) {

      backward();

      delay(BACK_TIME_MS);

      stopMotors();

      delay(300);

      if (autoMode) {
        turnByAngle(180);
      }

      lastValid = 999;
    }

    else {

      // Turn toward the clearest direction
      if (autoMode) {

        turnByAngle(
          ANGLES[best] - SERVO_ORIGIN
        );
      }

      lastValid = 999;
    }
  }

  delay(PAUSE_AFTER_MOVE_MS);
}
