receiver 
#include <SoftwareSerial.h>

SoftwareSerial BTSerial(2, 3); // RX, TX for Bluetooth

// Motor control pins
#define ENA 5  // Left Motor Speed
#define IN1 7  // Left Motor Forward
#define IN2 8  // Left Motor Backward

#define ENB 6  // Right Motor Speed
#define IN3 9  // Right Motor Forward
#define IN4 10 // Right Motor Backward

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();
  Serial.println("Slave Ready to Receive");
}

void loop() {
  if (BTSerial.available()) {
    String command = BTSerial.readStringUntil('\n');
    command.trim();
    Serial.println("Received: " + command);

    String direction;
    int speed;
    
    int commaIndex = command.indexOf(',');
    if (commaIndex != -1) {
      direction = command.substring(0, commaIndex);
      speed = command.substring(commaIndex + 1).toInt();
    } else {
      direction = command;
      speed = 0;
    }

    if (direction == "FORWARD") {
      moveForward(speed);
    } else if (direction == "BACKWARD") {
      moveBackward(speed);
    } else if (direction == "LEFT") {
      turnLeft(speed);
    } else if (direction == "RIGHT") {
      turnRight(speed);
    } else {
      stopMotors();
    }
  }
}

// Functions for motor movement
void moveForward(int speed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void moveBackward(int speed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void turnLeft(int speed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speed / 2);  // Reduce left motor speed
  analogWrite(ENB, speed);      // Keep right motor speed higher
}

void turnRight(int speed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speed);      // Keep left motor speed higher
  analogWrite(ENB, speed / 2);  // Reduce right motor speed
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}
