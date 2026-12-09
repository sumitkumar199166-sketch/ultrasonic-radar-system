#include <Servo.h>

// Ultrasonic Sensor & Servo Pin Definitions
const int trigPin = 10;
const int echoPin = 11;
const int servoPin = 12;

Servo myServo;

// Calculates distance in cm using local speed of sound (343.4 m/s -> 0.03434 cm/us)
int calculateDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  // Trigger 10 microsecond ultrasonic burst
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Read echo pulse duration (timeout 25ms ~ 430cm max)
  long duration = pulseIn(echoPin, HIGH, 25000);
  if (duration == 0) {
    return 999; // Out of range
  }
  
  int distance = duration * 0.03434 / 2;
  return distance;
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
  myServo.attach(servoPin);
}

void loop() {
  // Forward sweep: 15 degrees to 165 degrees
  for (int i = 15; i <= 165; i++) {
    myServo.write(i);
    delay(30);
    int distance = calculateDistance();
    
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
  
  // Reverse sweep: 165 degrees back to 15 degrees
  for (int i = 165; i >= 15; i--) {
    myServo.write(i);
    delay(30);
    int distance = calculateDistance();
    
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
}