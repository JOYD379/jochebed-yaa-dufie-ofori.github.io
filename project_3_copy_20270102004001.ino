
const int flamePin = 2;

// Ultrasonic sensor
const int trigPin = 3;
const int echoPin = 4;

// Motor driver
const int IN1 = 5;
const int IN2 = 6;
const int IN3 = 7;
const int IN4 = 8;
const int ENA = 9;
const int ENB = 10;

// Traffic light
const int redLED = 13;
const int yellowLED = 12;
const int greenLED = 11;

// Motor speed
const int leftSpeed = 120;
const int rightSpeed = 120;

// Distance thresholds
const int warningDistance = 40;
const int obstacleDistance = 25;

// Most common flame sensor modules are active LOW.
// Confirm this with the sensor's DO reading.
const int FLAME_DETECTED = LOW;

bool turnLeftNext = true;

// =================================
// SETUP
// =================================

void setup() {
  Serial.begin(9600);

  pinMode(flamePin, INPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  stopMotors();
  allLightsOff();
}

// =================================
// DISTANCE FUNCTION
// =================================

float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}

// =================================
// TRAFFIC LIGHT FUNCTIONS
// =================================

void allLightsOff() {
  digitalWrite(redLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(greenLED, LOW);
}

void showGreen() {
  allLightsOff();
  digitalWrite(greenLED, HIGH);
}

void showYellow() {
  allLightsOff();
  digitalWrite(yellowLED, HIGH);
}

void showRed() {
  allLightsOff();
  digitalWrite(redLED, HIGH);
}

// =================================
// MOTOR FUNCTIONS
// =================================

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// =================================
// MAIN LOOP
// =================================

void loop() {

  // Read flame sensor
  int flameState = digitalRead(flamePin);

  // Flame detection has highest priority
  if (flameState == FLAME_DETECTED) {

    stopMotors();
    showRed();

    Serial.println("FLAME SIGNAL DETECTED");
    delay(100);

    return;
  }

  // Read ultrasonic sensor
  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  // Invalid distance reading
  if (distance < 0) {
    stopMotors();
    allLightsOff();
    delay(100);
    return;
  }

  // GREEN: Clear path
  if (distance > warningDistance) {

    showGreen();
    moveForward();

  }

  // YELLOW: Obstacle approaching
  else if (distance > obstacleDistance) {

    showYellow();
    moveForward();

  }

  // RED: Obstacle very close
  else {

    showRed();
    stopMotors();
    delay(300);

    moveBackward();
    delay(400);

    stopMotors();
    delay(200);

    if (turnLeftNext) {
      turnLeft();
    } else {
      turnRight();
    }

    delay(450);

    stopMotors();
    delay(200);

    turnLeftNext = !turnLeftNext;
  }

  delay(100);
}
