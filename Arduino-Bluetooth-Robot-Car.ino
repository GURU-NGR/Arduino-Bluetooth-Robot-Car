#include <SoftwareSerial.h>

// Create SoftwareSerial for Bluetooth communication
SoftwareSerial BTSerial(2, 3); // RX, TX pins for HC-05

// Motor control pins
#define ENA 5  // Right Motor Speed
#define IN1 7  // Right Motor Forward
#define IN2 8  // Right Motor Backward

#define ENB 6  // Left Motor Speed
#define IN3 9  // Left Motor Forward
#define IN4 10 // Left Motor Backward

void setup() {
  Serial.begin(9600);       // Start Serial Monitor
  BTSerial.begin(9600);     // Start Bluetooth communication

  // Set motor pins as OUTPUT
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors(); // Ensure motors are stopped initially
  Serial.println("Slave Ready to Receive");
}

void loop() {
  // Check if Bluetooth command is received
  if (BTSerial.available()) {
    String command = BTSerial.readStringUntil('\n'); // Read until newline
    command.trim(); // Remove extra whitespace
    Serial.println("Received: " + command);
    
    // Execute corresponding action
    if (command == "FORWARD") {
      moveForward();
    } else if (command == "BACKWARD") {
      moveBackward();
    } else if (command == "LEFT") {
      turnLeft();
    } else if (command == "RIGHT") {
      turnRight();
    } else if (command == "BOOST") {
      moveFast();
    } else {
      stopMotors();
    }
  }
}

// Function to move forward
void moveForward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
}

// Function to move backward
void moveBackward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
}

// Function to turn left
void turnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
}

// Function to turn right
void turnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
}

// Function to move fast (boost)
void moveFast() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 255);
  analogWrite(ENB, 255);
}

// Function to stop motors
void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite
