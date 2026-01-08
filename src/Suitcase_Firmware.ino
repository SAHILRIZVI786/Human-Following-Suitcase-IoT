/*
 * Project: Human Following Suitcase
 * Platform: Arduino Uno
 * Description: Autonomous suitcase with obstacle avoidance and anti-theft detection.
 * * Hardware:
 * - Arduino Uno (ATmega328P)
 * - HC-SR04 Ultrasonic Sensor
 * - IR Sensors (Left, Right, and Bottom/Theft)
 * - L298N Motor Driver
 * - DC Gear Motors
 * - Active Buzzers
 */

#include <NewPing.h>

// --- Pin Definitions ---
#define IN4 8
#define IN3 9
#define IN2 10
#define IN1 11
#define IR_LEFT 7
#define IR_RIGHT 6
#define IR_THEFT 2
#define TRIG A3
#define ECHO A4
#define BUZZER1 12
#define BUZZER2 13
#define ENA 5
#define ENB 3

// --- Constants ---
#define MAX_DISTANCE 300
#define SPEED 100

// --- Objects & Variables ---
NewPing sonar(TRIG, ECHO, MAX_DISTANCE);
volatile bool theftTriggered = false;

// --- Helper Functions ---

long getDistance() {
  long d = sonar.ping_cm();
  if (!d) d = MAX_DISTANCE; // If no ping, assume max distance
  return d;
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void forward() {
  digitalWrite(IN2, HIGH);
  digitalWrite(IN1, LOW);
  digitalWrite(IN4, HIGH);
  digitalWrite(IN3, LOW);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Interrupt Service Routine for Theft Detection
void theftISR() {
  theftTriggered = (digitalRead(IR_THEFT) == HIGH) ? true : false;
}

// --- Main Setup ---
void setup() {
  // Sensor Setup
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);
  pinMode(IR_THEFT, INPUT);
  
  // Attach Interrupt for Anti-Theft (Pin 2)
  attachInterrupt(digitalPinToInterrupt(IR_THEFT), theftISR, CHANGE);
  theftISR(); // Check initial state

  // Output Setup
  pinMode(BUZZER1, OUTPUT);
  pinMode(BUZZER2, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Set Motor Speed
  analogWrite(ENA, SPEED);
  analogWrite(ENB, SPEED);
}

// --- Main Loop ---
void loop() {
  // 1. Check Theft Protocol First
  if (theftTriggered) {
    stopMotors();
    // Alarm Loop
    for (int i = 0; i < 10000; i++) {
      digitalWrite(BUZZER1, HIGH);
      digitalWrite(BUZZER2, HIGH);
      delayMicroseconds(50);
      digitalWrite(BUZZER1, LOW);
      digitalWrite(BUZZER2, LOW);
      delayMicroseconds(50);
    }
    return; // Skip the rest of the loop while theft is triggered
  }

  // 2. Navigation Logic
  int leftIR = digitalRead(IR_LEFT);
  int rightIR = digitalRead(IR_RIGHT);

  if (leftIR && !rightIR) {
    left();
  }
  else if (rightIR && !leftIR) {
    right();
  }
  else {
    long dist = getDistance();
    // Move forward only if object is within 5-30cm range
    if (dist >= 5 && dist <= 30) {
      forward();
    } else {
      stopMotors();
    }
  }
}