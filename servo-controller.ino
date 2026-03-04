#include <Servo.h>

// Initialize Servo object
Servo barrierServo;

// Pin definitions
const int trigPin = 11;
const int echoPin = 12;
const int servoPin = 3;

void setup() {
  // Set pin modes
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Initialize Serial communication
  Serial.begin(9600);
  Serial.println("--- Smart Barrier System Initialized ---");

  // Initial calibration move
  barrierServo.attach(servoPin);        
  barrierServo.write(0);         // Position 0: Barrier Down
  delay(1000);              
  barrierServo.detach();         // Detach to prevent jitter and save power
  
  Serial.println("System Ready! Waiting for vehicle at 5cm range...");
}

void loop() {
  // 1. Trigger the ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // 2. Measure the pulse duration with a 30ms timeout
  long duration = pulseIn(echoPin, HIGH, 30000);
  int distance;
  
  // Calculate distance in cm
  if (duration == 0) {
    distance = 999; // No object detected within range
  } else {
    distance = duration * 0.034 / 2;
  }

  // Print distance for debugging
  Serial.print("Current Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // 3. Logic: Activate barrier if object is within 5cm
  if (distance > 0 && distance <= 5) {
    Serial.println(">>> VEHICLE DETECTED! Opening barrier...");
    
    barrierServo.attach(servoPin);  // Wake up the servo
    barrierServo.write(90);         // Position 90: Barrier Up
    delay(3000);                    // Wait 3 seconds for the vehicle to pass
    
    Serial.println(">>> Closing barrier...");
    barrierServo.write(0);          // Return to 0 degrees
    delay(1000);                    // Wait for movement to complete
    
    barrierServo.detach();          // Sleep mode to ensure clean sensor readings
    Serial.println(">>> Done. Waiting for next vehicle...");
  }
  
  delay(50); // Short stability delay
}