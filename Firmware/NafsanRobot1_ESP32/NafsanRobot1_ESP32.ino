// ============================================================================
//  NAFSAN ROBOTICS R1 - ESP32 edition: Bluetooth / Wi-Fi 4WD robot
// ============================================================================
//  Hardware : ESP32 NodeMCU-32S (USB-C) + PCA9685 servo board + 2 x DRV8833 motor drivers
//             4 TT gear motors:  M1 left front   M2 right front   M3 left rear   M4 right rear
//               (DRV8833 A, left side : IN1/IN2 <- PCA9685 8/9 = M1, IN3/IN4 <- 12/13 = M3
//                DRV8833 B, right side: IN1/IN2 <- PCA9685 10/11 = M2, IN3/IN4 <- 14/15 = M4)
//             HC-SR04P "eyes" in the face: TRIG -> GPIO26, ECHO -> GPIO27, VCC -> 3V3
//             optional: 3 TCRT5000 line sensors, OUT -> GPIO32 (left) 33 (centre) 34 (right)
//             passive buzzer on GPIO25 = horn and beeps; lights (optional LEDs) on GPIO4
//             2 x 18650 -> switch -> 5 V 3 A buck -> PCA9685 V+, DRV8833 VCC, ESP32 5V
//  Phone app: Android: PhoneApp/NafsanRobot1_Android.aia (App Inventor, Bluetooth)
//             iPhone : join Wi-Fi "NAFSAN-R1-xxxx" (password nafsan123), open http://192.168.4.1
//  Arduino IDE: board "ESP32 Dev Module", Partition Scheme "Minimal SPIFFS (1.9MB APP with OTA)"
//
//  Commands:  F forward   B back   L spin left   R spin right   S stop
//             G fwd-left  I fwd-right  H back-left  J back-right
//             0..9 speed (slow..fast)   q fastest
//             U / u  lights on / off
//             V / v  horn on / off
//             M manual   A obstacle-avoid   N line-follow      (X / x = A / M)
//             D  stop everything (all modes off, lights off)
//             #  app hello: turns on the connection-lost failsafe and
//                the distance telemetry "Eyes <cm> cm"
// ============================================================================
#include "nafsan_esp32.h"

// ---------------- settings ----------------
// If a side drives backwards when you send F, flip it here (no rewiring needed).
const bool INVERT_LEFT = false;
const bool INVERT_RIGHT = false;
const int STOP_DISTANCE_CM = 15;      // manual mode: refuses to drive into walls
const int AVOID_DISTANCE_CM = 25;     // auto mode: start avoiding below this
const int TURN_SPEED_PCT = 80;        // spin speed relative to drive speed
const int CURVE_INNER_PCT = 35;       // inner wheels in G / I / H / J curves
const int LINE_ON_BLACK = 1;          // most TCRT5000 modules output 1 (HIGH) on black
const uint32_t FAILSAFE_MS = 700;     // stop if the app goes silent

// ---------------- state ----------------
enum { MANUAL, AVOID, LINE };
int mode = MANUAL;
int speedPwm = 200;                   // 0..255
char driveCmd = 'S';
bool hornOn = false;
bool smartApp = false;
bool lightsOn = false;
uint32_t lastTelemetry = 0, lastFace = 0;
int avoidStep = 0;                    // 0 cruise, 1 reverse, 2 turn
uint32_t avoidUntil = 0;
bool wasConnected = false;

// ---------------- motors ----------------
void drive(int left, int right) {
  if (INVERT_LEFT) left = -left;
  if (INVERT_RIGHT) right = -right;
  drv::motor(1, left);
  drv::motor(3, left);
  drv::motor(2, right);
  drv::motor(4, right);
}

void stopMotors() { drive(0, 0); }

void applyDrive(char c) {
  int s = speedPwm;
  int t = speedPwm * TURN_SPEED_PCT / 100;
  int inner = speedPwm * CURVE_INNER_PCT / 100;
  if (c == 'F') drive(s, s);
  else if (c == 'B') drive(-s, -s);
  else if (c == 'L') drive(-t, t);
  else if (c == 'R') drive(t, -t);
  else if (c == 'G') drive(inner, s);
  else if (c == 'I') drive(s, inner);
  else if (c == 'H') drive(-inner, -s);
  else if (c == 'J') drive(-s, -inner);
  else stopMotors();
}

bool goesForward(char c) { return c == 'F' || c == 'G' || c == 'I'; }

// ---------------- status LED + lights ----------------
void updateFace() {
  digitalWrite(PIN_LIGHTS, lightsOn);
  if (mode == AVOID || mode == LINE) showFace(FACE_AUTO);
  else if (phone::connected) showFace(FACE_READY);
  else showFace(FACE_ASLEEP);
}

void hornOff() {
  hornOn = false;
  sound::off();
}

void setMode(int m) {
  mode = m;
  stopMotors();
  driveCmd = 'S';
  avoidStep = 0;
  beep(80, m == MANUAL ? 1500 : (m == AVOID ? 2000 : 2500));
  updateFace();
}

// ---------------- commands ----------------
void handle(char c) {
  if (c >= '0' && c <= '9') {
    speedPwm = 90 + (c - '0') * 145 / 9;
    if (mode == MANUAL) applyDrive(driveCmd);
    return;
  }
  if (c == 'q') {
    speedPwm = 255;
    if (mode == MANUAL) applyDrive(driveCmd);
  } else if (c == 'U' || c == 'W') {
    lightsOn = true;
    updateFace();
  } else if (c == 'u' || c == 'w') {
    lightsOn = false;
    updateFace();
  } else if (c == 'V') {
    if (!hornOn) sound::ring(880);
    hornOn = true;
  } else if (c == 'v') hornOff();
  else if (c == 'X' || c == 'A') setMode(AVOID);
  else if (c == 'N') setMode(LINE);
  else if (c == 'x' || c == 'M') setMode(MANUAL);
  else if (c == 'D') {
    lightsOn = false;
    hornOff();
    setMode(MANUAL);
  } else if (c == '#') {
    smartApp = true;
    beep(60, 2600);
  } else if (strchr("FBLRSGIHJ", c)) {
    if (mode != MANUAL) setMode(MANUAL);          // touching the D-pad takes over
    driveCmd = c;
    if (goesForward(c) && sonar::cm() < STOP_DISTANCE_CM) {
      stopMotors();
      beep(120, 400);
      return;
    }
    applyDrive(c);
  }
}

// ---------------- auto modes ----------------
void obstacleAvoid(uint32_t now) {
  int cruise = min(speedPwm, 190);
  int distanceCm = sonar::cm();
  if (avoidStep == 0) {
    if (distanceCm < AVOID_DISTANCE_CM) {
      stopMotors();
      beep(60, 1000);
      avoidStep = 1;
      avoidUntil = now + 350;
      drive(-cruise, -cruise);
    } else drive(cruise, cruise);
  } else if (avoidStep == 1) {
    if (now > avoidUntil) {
      avoidStep = 2;
      avoidUntil = now + 300 + random(0, 401);
      if (random(2)) drive(-cruise, cruise);
      else drive(cruise, -cruise);
    }
  } else if (avoidStep == 2) {
    if (now > avoidUntil) {
      avoidStep = distanceCm < AVOID_DISTANCE_CM ? 1 : 0;
      if (avoidStep == 1) {
        avoidUntil = now + 250;
        drive(-cruise, -cruise);
      }
    }
  }
}

int lineLast = 0;                     // -1 left, 0 centre, 1 right

void lineFollow() {
  bool l = digitalRead(PIN_LINE_L) == LINE_ON_BLACK;
  bool c = digitalRead(PIN_LINE_C) == LINE_ON_BLACK;
  bool r = digitalRead(PIN_LINE_R) == LINE_ON_BLACK;
  int s = min(speedPwm, 170);         // slower is more reliable
  if (sonar::cm() < STOP_DISTANCE_CM) {   // something on the track
    stopMotors();
    return;
  }
  if (c && !l && !r) {
    drive(s, s);
    lineLast = 0;
  } else if (l && !r) {
    drive(s / 4, s);
    lineLast = -1;
  } else if (r && !l) {
    drive(s, s / 4);
    lineLast = 1;
  } else if (l && c && r) drive(s, s);   // crossing / thick line
  else {                                 // line lost: search
    if (lineLast < 0) drive(-s / 2, s);
    else if (lineLast > 0) drive(s, -s / 2);
    else drive(s / 2, s / 2);
  }
}

// ---------------- start ----------------
void setup() {
  nafsanBegin();
  pinMode(PIN_LINE_L, INPUT);
  pinMode(PIN_LINE_C, INPUT);
  pinMode(PIN_LINE_R, INPUT);
  stopMotors();
  phone::start("R1", handle);
  lightsOn = true;
  updateFace();
  chirps({1800, 2400}, 90, 60);
  lightsOn = false;
  updateFace();
}

// control loop, 50 x per second; sonar, wall stop, telemetry and the status LED in between
void loop() {
  nafsanPoll();
  static uint32_t lastTick = 0;
  uint32_t now = millis();
  if (now - lastTick < 20) return;
  lastTick = now;
  int distanceCm = sonar::cm();

  if (mode == MANUAL && goesForward(driveCmd) && distanceCm < STOP_DISTANCE_CM) {
    stopMotors();
    driveCmd = 'S';
    beep(120, 400);
  }
  if (smartApp && now - lastTelemetry >= 400) {
    lastTelemetry = now;
    phone::send(String("Eyes ") + (distanceCm >= 400 ? String("--") : String(distanceCm)) + " cm");
  }
  if (phone::connected != wasConnected) {
    wasConnected = phone::connected;
    if (!wasConnected) smartApp = false;
    updateFace();
  }
  if (smartApp && mode == MANUAL && driveCmd != 'S' && now - phone::lastCmd > FAILSAFE_MS) {
    stopMotors();
    driveCmd = 'S';
  }
  if (mode == AVOID) obstacleAvoid(now);
  else if (mode == LINE) lineFollow();
}
