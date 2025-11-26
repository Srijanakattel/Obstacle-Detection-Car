#include <AFMotor_R4.h>

// Motors on L293D Shield
AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);

// Ultrasonic Sensor Pins
const int trigPin = 10;
const int echoPin = 9;

long duration;
int distance;

// -------------------
// Motor control functions
// -------------------
void moveForward() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void moveBackward() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void turnRight() {
  motor1.run(FORWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(BACKWARD);
}

void turnLeft() {
  motor1.run(BACKWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(FORWARD);
}

void stopMotors() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

// -------------------
// Ultrasonic function
// -------------------
int getDistance() {
  stopMotors();           // stop briefly for accurate reading
  delay(50);

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout
  if (duration == 0) duration = 30000;      // no echo detected

  int dist = duration * 0.034 / 2;          // convert to cm
  moveForward(); // resume forward motion
  return dist;
}

void setup() {
  Serial.begin(9600);
  Serial.println("Obstacle Avoidance Car Starting...");

  // Set motor speeds
  motor1.setSpeed(200);
  motor2.setSpeed(200);
  motor3.setSpeed(200);
  motor4.setSpeed(200);

  // Ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Start moving forward
  moveForward();
}

void loop() {
  int frontDist = getDistance();
  Serial.print("Front Distance: ");
  Serial.println(frontDist);

  if (frontDist < 20) {  // obstacle detected
    Serial.println("Obstacle detected! STOP 2 sec");
    stopMotors();
    delay(2000);

    // Try left
    Serial.println("Turning LEFT to check path");
    turnLeft();
    delay(1000);
    stopMotors();
    int leftDist = getDistance();
    Serial.print("Left Distance: ");
    Serial.println(leftDist);

    if (leftDist < 20) {
      // Left blocked → go right
      Serial.println("Left blocked, turning RIGHT");
      turnRight();
      delay(2000);   // turn past original position
      stopMotors();
    }

    // Move forward after checking
    Serial.println("Moving FORWARD in free path");
    moveForward();
  } 
  else {
    // No obstacle → keep moving forward
    moveForward();
  }

  delay(100); // small delay for sensor stability
}