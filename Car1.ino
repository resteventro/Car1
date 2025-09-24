int LEFTforwardPin = 12; // variable for forward pin LEFT MOTOR
int LEFTbackwardPin = 11; // variable for backward pin LEFT MOTOR
int LEFTSpeedControl = 6;

int RIGHTforwardPin = 10; // variable for forward pin RIGHT MOTOR
int RIGHTbackwardPin = 9; // variable for backward pin RIGHT MOTOR
int RIGHTSpeedControl = 5;

int leftSensor = A0; // left TCRT5000
int rightSensor = A1; // right TCRT5000

int threshold = 500;

void setup() {
  pinMode(LEFTbackwardPin, OUTPUT);
  pinMode(LEFTforwardPin, OUTPUT);
  pinMode(LEFTSpeedControl, OUTPUT);

  pinMode(RIGHTbackwardPin, OUTPUT);
  pinMode(RIGHTforwardPin, OUTPUT);
  pinMode(RIGHTSpeedControl, OUTPUT);
}

void driveForward(int delay_time) {
  // Set both motors to drive forward
  analogWrite(LEFTSpeedControl, 100);
  analogWrite(RIGHTSpeedControl, 100);
  digitalWrite(RIGHTforwardPin, HIGH);
  digitalWrite(RIGHTbackwardPin, LOW);
  digitalWrite(LEFTforwardPin, HIGH);
  digitalWrite(LEFTbackwardPin, LOW);
  delay(delay_time);
}

void driveBackward(int delay_time) {
  // Set both motors to drive backward
  analogWrite(LEFTSpeedControl, 100);
  analogWrite(RIGHTSpeedControl, 100);
  digitalWrite(RIGHTforwardPin, LOW);
  digitalWrite(RIGHTbackwardPin, HIGH);
  digitalWrite(LEFTforwardPin, LOW);
  digitalWrite(LEFTbackwardPin, HIGH);
  delay(delay_time);
}

void turnRight() {
  // Move left wheel forward, stop right wheel
  analogWrite(LEFTSpeedControl, 100); // Left motor forward
  analogWrite(RIGHTSpeedControl, 0); // Right motor stopped
  digitalWrite(LEFTforwardPin, HIGH);
  digitalWrite(LEFTbackwardPin, LOW);
  digitalWrite(RIGHTforwardPin, LOW);
  digitalWrite(RIGHTbackwardPin, LOW);
}

void turnLeft() {
  // Move right wheel forward, stop left wheel
  analogWrite(LEFTSpeedControl, 0); // Left motor stopped
  analogWrite(RIGHTSpeedControl, 100); // Right motor forward
  digitalWrite(LEFTforwardPin, LOW);
  digitalWrite(LEFTbackwardPin, LOW);
  digitalWrite(RIGHTforwardPin, HIGH);
  digitalWrite(RIGHTbackwardPin, LOW);
}

void stopMotors(int delay_time) {
  // Stop both motors
  digitalWrite(RIGHTforwardPin, LOW);
  digitalWrite(RIGHTbackwardPin, LOW);
  digitalWrite(LEFTforwardPin, LOW);
  digitalWrite(LEFTbackwardPin, LOW);
  delay(delay_time);
}

void loop() {
  int leftValue = analogRead(leftSensor);
  int rightValue = analogRead(rightSensor);

  if (leftValue > threshold && rightValue > threshold) {
    // Both sensors on black → Go forward
    driveForward(50);
  } else if (leftValue <= threshold && rightValue > threshold) {
    // Left sensor on white → Turn right
    turnRight();
  } else if (rightValue <= threshold && leftValue > threshold) {
    // Right sensor on white → Turn left
    turnLeft();
  } else {
    // Both sensors on white → Stop (or adjust)
    stopMotors(50);
  }
}
