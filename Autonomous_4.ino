// --- Pin Definitions (arrays for cleaner setup) ---
const int ENA = 9, IN1 = 7, IN2 = 4;
const int ENB = 3, IN3 = 10, IN4 = 11;

const int TRIG[] = {2, 5, 12};   // left, front, right
const int ECHO[] = {8, 6, 13};

// --- Tuning Constants ---
const int FORWARD_SPEED = 170;
const int TURN_SPEED    = 140;
const int REVERSE_SPEED = 150;

const int FRONT_SAFE = 15;   // cm
const int SIDE_SAFE  = 5;

const int REVERSE_TIME     = 250;
const int TURN_TIME_SHORT  = 450;
const int TURN_TIME_LONG   = 650;
const int STOP_TIME        = 120;

const int MAX_DIST     = 70;
const int INVALID_DIST = 70;

// --- Sensor Reading ---
int getDistanceCM(uint8_t idx) {
  digitalWrite(TRIG[idx], LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG[idx], HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG[idx], LOW);

  unsigned long dur = pulseIn(ECHO[idx], HIGH, 15000);
  if (dur == 0) return MAX_DIST;

  // Integer-only math: dur * 34 / 2000 == dur * 17 / 1000
  int dist = (int)(dur * 17UL / 1000UL);

  if (dist <= 0)        return INVALID_DIST;
  if (dist > MAX_DIST)  return MAX_DIST;
  return dist;
}

// --- Motor Helpers ---
void setMotors(bool l1, bool l2, bool r1, bool r2, int spd) {
  digitalWrite(IN1, l1);
  digitalWrite(IN2, l2);
  digitalWrite(IN3, r1);
  digitalWrite(IN4, r2);
  analogWrite(ENA, spd);
  analogWrite(ENB, spd);
}

void moveForward(int s)  { setMotors(HIGH, LOW,  HIGH, LOW,  s); }
void moveBackward(int s) { setMotors(LOW,  HIGH, LOW,  HIGH, s); }
void turnLeft(int s)     { setMotors(LOW,  HIGH, HIGH, LOW,  s); }
void turnRight(int s)    { setMotors(HIGH, LOW,  LOW,  HIGH, s); }
void stopCar()           { setMotors(LOW,  LOW,  LOW,  LOW,  0); }

// --- Sensor Debug ---
void printDist(const char* label, int l, int f, int r) {
  Serial.print(label);
  Serial.print(" L:");  Serial.print(l);
  Serial.print(" F:");  Serial.print(f);
  Serial.print(" R:");  Serial.println(r);
}

// --- Setup ---
void setup() {
  const int motorPins[] = {ENA, IN1, IN2, ENB, IN3, IN4};
  for (int i = 0; i < 6; i++) pinMode(motorPins[i], OUTPUT);
  for (int i = 0; i < 3; i++) {
    pinMode(TRIG[i], OUTPUT);
    pinMode(ECHO[i], INPUT);
  }
  stopCar();
  Serial.begin(9600);
}

// --- Main Loop ---
void loop() {
  int dist[3];
  for (int i = 0; i < 3; i++) dist[i] = getDistanceCM(i);

  printDist("", dist[0], dist[1], dist[2]);

  // Front clear: drive and exit early
  if (dist[1] > FRONT_SAFE) {
    moveForward(FORWARD_SPEED);
    delay(60);
    return;
  }

  // Front blocked: stop, reverse, re-read
  stopCar();
  delay(STOP_TIME);
  moveBackward(REVERSE_SPEED);
  delay(REVERSE_TIME);
  stopCar();
  delay(STOP_TIME);

  for (int i = 0; i < 3; i++) dist[i] = getDistanceCM(i);
  printDist("Rev", dist[0], dist[1], dist[2]);

  // Pick turn direction
  int L = dist[0], R = dist[2];

  if (L > R && L > SIDE_SAFE) {
    turnLeft(TURN_SPEED);
    delay(TURN_TIME_SHORT);
  } else if (R > L && R > SIDE_SAFE) {
    turnRight(TURN_SPEED);
    delay(TURN_TIME_SHORT);
  } else if (L >= R) {
    turnLeft(TURN_SPEED);
    delay(TURN_TIME_LONG);
  } else {
    turnRight(TURN_SPEED);
    delay(TURN_TIME_LONG);
  }

  stopCar();
  delay(STOP_TIME);
}
