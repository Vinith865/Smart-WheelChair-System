// Smart Wheelchair Control System
// Sensor-based navigation with obstacle avoidance

#define TRIG_F 2
#define ECHO_F 3
#define TRIG_L 4
#define ECHO_L 5
#define TRIG_R 6
#define ECHO_R 7

#define MOTOR_L_FWD 8
#define MOTOR_L_BWD 9
#define MOTOR_R_FWD 10
#define MOTOR_R_BWD 11
#define JOYSTICK_X A0
#define JOYSTICK_Y A1

#define SAFE_DIST 20  // cm

float getDistance(int trig, int echo) {
  digitalWrite(trig, LOW); delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  return pulseIn(echo, HIGH) * 0.034 / 2;
}

void moveForward()  { digitalWrite(MOTOR_L_FWD,HIGH); digitalWrite(MOTOR_R_FWD,HIGH); }
void moveBackward() { digitalWrite(MOTOR_L_BWD,HIGH); digitalWrite(MOTOR_R_BWD,HIGH); }
void turnLeft()     { digitalWrite(MOTOR_R_FWD,HIGH); }
void turnRight()    { digitalWrite(MOTOR_L_FWD,HIGH); }
void stopAll()      { digitalWrite(MOTOR_L_FWD,LOW); digitalWrite(MOTOR_L_BWD,LOW);
                      digitalWrite(MOTOR_R_FWD,LOW); digitalWrite(MOTOR_R_BWD,LOW); }

void setup() {
  for(int p : {TRIG_F,TRIG_L,TRIG_R}) pinMode(p, OUTPUT);
  for(int p : {ECHO_F,ECHO_L,ECHO_R}) pinMode(p, INPUT);
  for(int p : {MOTOR_L_FWD,MOTOR_L_BWD,MOTOR_R_FWD,MOTOR_R_BWD}) pinMode(p, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  float front = getDistance(TRIG_F, ECHO_F);
  int jx = analogRead(JOYSTICK_X);
  int jy = analogRead(JOYSTICK_Y);

  stopAll();

  if (front < SAFE_DIST) {
    Serial.println("[OBSTACLE] Auto-stop!");
    return;
  }

  if (jy > 600) moveForward();
  else if (jy < 400) moveBackward();
  else if (jx < 400) turnLeft();
  else if (jx > 600) turnRight();

  delay(100);
}
