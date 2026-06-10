#include <Servo.h>

//#define DEBUG

float alpha = 0.8;

float previous_left   = 0;
float previous_center = 0;
float previous_right  = 0;

float filtered_left = 0;
float filtered_center = 0;
float filtered_right = 0;


Servo myservo;

// Motor pins
/* motor 1 */
int IN1 = 11;
int IN2 = 10;

/* motor 2 */
int IN3 = 9;
int IN4 = 8;

// Enable pins (PWM)
int ENA = 3;
int ENB = 6;

// Relay
int relayPin = 7;

// Sensors
int leftSensor = A0;
int centerSensor = A1;
int rightSensor = A2;

// Thresholds (based on your readings)
int th_left = 225;
int th_center = 225;
int th_right = 310;

// Speed
int speedVal = 100;

void setup() {

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(relayPin, OUTPUT);

  myservo.attach(4);

  digitalWrite(relayPin, HIGH); // Pump OFF

  // 🛑 STOP everything at startup
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  delay(2000); // ⏳ 2-second delay after power ON

  Serial.begin(9600);

  // create initialisation sequence
  /* initialisation sequence will check motors health, while moving forward and backward simultaneously */
  moveForward(80);
  delay(2000);
  stopMotors();


  moveBackward(80);
  delay(2000);
  stopMotors();

}

void loop(){
  #ifdef DEBUG
    Serial.println("LEFT SENSOR READINGS: ");
    Serial.println(analogRead(leftSensor));
    Serial.println("CENTER SENSOR READINGS: ");
    Serial.println(analogRead(centerSensor));
    Serial.println("RIGHT SENSOR READINGS: ");
    Serial.println(analogRead(rightSensor));
  #endif

  // collecting raw values
  int raw_left = analogRead(leftSensor);
  int raw_center = analogRead(centerSensor);
  int raw_right = analogRead(rightSensor);


  // applying low pass filter  
  applyLowPassFilter(raw_left, raw_center, raw_right, &filtered_left, &filtered_center, &filtered_right);

  // check if any sensor goes below threshold
  if((filtered_left < th_left) | (filtered_center < th_center) | (filtered_right < th_right)){

     
     if(filtered_left < th_left){             // flame detected in left direction
      // action plan - move left
      moveLeft(200);

     }else if(filtered_center < th_center){   // flame detected in center position
      // action plan - stop + extinguish
      stopMotors();

     }else if(filtered_right < th_right){     // flame detected in right direction
      // action plan - move right
      moveRight(200);

     }

  }else{
    // scan for fire
    moveForward(80);
  }

  delay(100);
}

/*
void loop() {

  int left = analogRead(leftSensor);
  int center = analogRead(centerSensor);
  int right = analogRead(rightSensor);

  Serial.print("L:"); Serial.print(left);
  Serial.print(" C:"); Serial.print(center);
  Serial.print(" R:"); Serial.println(right);

  // 🔥 CENTER FIRE → STOP + EXTINGUISH
  if (center < th_center) {

    stopMotors();
    delay(1000);

    digitalWrite(relayPin, LOW); // Pump ON

    sweepServo();
  }

  // 🔥 LEFT FIRE → TURN LEFT
  else if (left < th_left) {

    digitalWrite(relayPin, HIGH);

    analogWrite(ENA, speedVal);
    analogWrite(ENB, speedVal);

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);

    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }

  // 🔥 RIGHT FIRE → TURN RIGHT
  else if (right < th_right) {

    digitalWrite(relayPin, HIGH);

    analogWrite(ENA, speedVal);
    analogWrite(ENB, speedVal);

    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }

  // 🚗 NO FIRE → MOVE FORWARD
  else {

    digitalWrite(relayPin, HIGH);

    analogWrite(ENA, speedVal);
    analogWrite(ENB, speedVal);

    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

    myservo.write(90); // Center position
  }

  delay(100);
}*/

// 🔧 FUNCTIONS

void applyLowPassFilter(float raw_left, float raw_center, float raw_right, float *left, float *center, float *right){
  *left = (raw_left * alpha) + (previous_left * (1 - alpha));
  *center = (raw_center * alpha) + (previous_center * (1 - alpha));
  *right = (raw_right * alpha) + (previous_right * (1 - alpha));

  // feedback
  previous_left = *left;
  previous_center = *center;
  previous_right = *right;
}

/* all motors will move forward */
void moveForward(uint8_t speed){
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

/* all motors will move backward */
void moveBackward(uint8_t speed){
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void moveLeft(uint8_t speed){
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void moveRight(uint8_t speed){
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void sweepServo() {
  for (int pos = 60; pos <= 120; pos++) {
    myservo.write(pos);
    delay(10);
  }
  for (int pos = 120; pos >= 60; pos--) {
    myservo.write(pos);
    delay(10);
  }
}