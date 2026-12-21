#include <Servo.h>

// Pin configuration
#define FLAME_SENSOR A0
#define RELAY_PIN 7
#define SERVO_PIN 9

#define IN1 5
#define IN2 6
#define IN3 10
#define IN4 11

// Configurable parameters
const int FLAME_THRESHOLD = 400;
const int CLEAR_THRESHOLD = 450;

const int SERVO_MIN = 60;
const int SERVO_MAX = 120;

const unsigned long SERVO_INTERVAL = 30;
const unsigned long MOVE_DURATION = 1000;
const unsigned long SPRAY_DURATION = 3000;

Servo fireServo;

int servoPos = 80;
int servoDirection = 1;
int flameValue = 0;

unsigned long lastServoMove = 0;
unsigned long stateStartTime = 0;

enum RobotState {
  IDLE,
  MOVING,
  SPRAYING,
  WAITING_FOR_CLEAR
};

RobotState currentState = IDLE;

void setup() {
  pinMode(FLAME_SENSOR, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Default outputs to OFF
  digitalWrite(RELAY_PIN, HIGH);
  stopMotors();

  fireServo.attach(SERVO_PIN);
  fireServo.write(servoPos);

  Serial.begin(9600);
  Serial.println("FireSafe Robotics Initialized");
}

void loop() {
  unsigned long currentMillis = millis();

  flameValue = analogRead(FLAME_SENSOR);

  Serial.print("Flame Sensor Value: ");
  Serial.println(flameValue);

  switch (currentState) {

    case IDLE:
      stopMotors();
      digitalWrite(RELAY_PIN, HIGH);

      if (flameValue < FLAME_THRESHOLD) {
        Serial.println("Flame detected");

        moveForward();
        stateStartTime = currentMillis;
        currentState = MOVING;
      } else {
        sweepServo(currentMillis);
      }
      break;

    case MOVING:
      if (currentMillis - stateStartTime >= MOVE_DURATION) {
        stopMotors();

        digitalWrite(RELAY_PIN, LOW);
        stateStartTime = currentMillis;
        currentState = SPRAYING;

        Serial.println("Pump activated");
      }
      break;

    case SPRAYING:
      if (currentMillis - stateStartTime >= SPRAY_DURATION) {
        digitalWrite(RELAY_PIN, HIGH);
        stopMotors();

        currentState = WAITING_FOR_CLEAR;

        Serial.println("Spray cycle completed");
      }
      break;

    case WAITING_FOR_CLEAR:
      stopMotors();
      digitalWrite(RELAY_PIN, HIGH);

      if (flameValue >= CLEAR_THRESHOLD) {
        currentState = IDLE;
        Serial.println("Sensor clear");
      }
      break;
  }
}

void sweepServo(unsigned long currentMillis) {
  if (currentMillis - lastServoMove >= SERVO_INTERVAL) {
    lastServoMove = currentMillis;

    servoPos += servoDirection;

    if (servoPos >= SERVO_MAX) {
      servoPos = SERVO_MAX;
      servoDirection = -1;
    }
    else if (servoPos <= SERVO_MIN) {
      servoPos = SERVO_MIN;
      servoDirection = 1;
    }

    fireServo.write(servoPos);
  }
}

void moveForward() {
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
