#include <Servo.h>

#define FLAME_SENSOR A0
#define RELAY_PIN 7
#define SERVO_PIN 9
#define IN1 5
#define IN2 6
#define IN3 10
#define IN4 11

Servo fireServo;

int flameValue = 0;
int servoPos = 80;       // Start at 80°
int servoDirection = 1;  // 1 = forward, -1 = backward
bool fireDetected = false;
unsigned long lastServoMove = 0;
const int servoDelay = 30; // ms between servo steps

void setup() {
  pinMode(FLAME_SENSOR, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH); // Relay OFF (active LOW)
  stopMotors();

  fireServo.attach(SERVO_PIN);
  fireServo.write(80); // Initial position

  Serial.begin(9600);
  Serial.println("Fire Extinguisher Robot Initialized");
}

void loop() {
  flameValue = analogRead(FLAME_SENSOR);
  Serial.print("Flame Sensor Value: ");
  Serial.println(flameValue);

  // Adjust threshold based on your sensor
  if (flameValue < 400) { // Fire detected
    fireDetected = true;
  } else {
    fireDetected = false;
  }

  if (!fireDetected) {
    // Idle state
    stopMotors();
    digitalWrite(RELAY_PIN, HIGH); // Pump off
    sweepServo();
  } else {
    // Fire detected
    stopServo(); // Stop servo at fire direction
    moveForward();
    delay(1000); // Move close to fire

    digitalWrite(RELAY_PIN, LOW); // Pump ON (active LOW)
    delay(3000); // Spray duration (adjust as needed)
    digitalWrite(RELAY_PIN, HIGH); // Pump OFF

    stopMotors();
    delay(1000);
  }
}

// Sweep servo from 60° to 120° continuously
void sweepServo() {
  unsigned long currentMillis = millis();
  if (currentMillis - lastServoMove >= servoDelay) {
    lastServoMove = currentMillis;

    fireServo.write(servoPos);
    servoPos += servoDirection;

    if (servoPos >= 120) {
      servoDirection = -1;
    } else if (servoPos <= 60) {
      servoDirection = 1;
    }
  }
}

// Stop servo at current position
void stopServo() {
  fireServo.detach(); // Freeze position
}

// Move vehicle forward
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Stop vehicle
void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}