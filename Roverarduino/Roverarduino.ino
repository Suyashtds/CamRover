#include <AFMotor.h>
#include <SoftwareSerial.h>

SoftwareSerial esp(2, -1);   // RX on D2 only

AF_DCMotor leftFront(1);     // M1
AF_DCMotor leftRear(2);      // M2
AF_DCMotor rightFront(3);    // M3
AF_DCMotor rightRear(4);     // M4

int motorSpeed = 255;
String inputBuffer = "";
char currentMotion = 'S';

void setAllSpeed(int spd) {
  leftFront.setSpeed(spd);
  leftRear.setSpeed(spd);
  rightFront.setSpeed(spd);
  rightRear.setSpeed(spd);
}

void stopMotor() {
  leftFront.run(RELEASE);
  leftRear.run(RELEASE);
  rightFront.run(RELEASE);
  rightRear.run(RELEASE);
  currentMotion = 'S';
  Serial.println("STOP");
}

void forwardMove() {
  leftFront.run(FORWARD);
  leftRear.run(FORWARD);
  rightFront.run(FORWARD);
  rightRear.run(FORWARD);
  currentMotion = 'F';
  Serial.println("FORWARD");
}

void backwardMove() {
  leftFront.run(BACKWARD);
  leftRear.run(BACKWARD);
  rightFront.run(BACKWARD);
  rightRear.run(BACKWARD);
  currentMotion = 'B';
  Serial.println("BACKWARD");
}

void leftTurn() {
  leftFront.run(BACKWARD);
  leftRear.run(BACKWARD);
  rightFront.run(FORWARD);
  rightRear.run(FORWARD);
  currentMotion = 'L';
  Serial.println("LEFT");
}

void rightTurn() {
  leftFront.run(FORWARD);
  leftRear.run(FORWARD);
  rightFront.run(BACKWARD);
  rightRear.run(BACKWARD);
  currentMotion = 'R';
  Serial.println("RIGHT");
}

void resumeCurrentMotion() {
  if (currentMotion == 'F') forwardMove();
  else if (currentMotion == 'B') backwardMove();
  else if (currentMotion == 'L') leftTurn();
  else if (currentMotion == 'R') rightTurn();
  else stopMotor();
}

void setSpeedFromSlider(int sliderSpeed) {
  if (sliderSpeed <= 0) {
    motorSpeed = 0;
    stopMotor();
    return;
  } else if (sliderSpeed <= 50) {
    motorSpeed = 230;
  } else if (sliderSpeed <= 100) {
    motorSpeed = 240;
  } else if (sliderSpeed <= 150) {
    motorSpeed = 245;
  } else if (sliderSpeed <= 200) {
    motorSpeed = 250;
  } else {
    motorSpeed = 255;
  }

  // Kick start for loaded rover
  setAllSpeed(255);
  delay(120);
  setAllSpeed(motorSpeed);

  // Re-apply current movement direction after speed change
  resumeCurrentMotion();

  Serial.print("Slider Speed: ");
  Serial.print(sliderSpeed);
  Serial.print(" -> Motor Speed: ");
  Serial.println(motorSpeed);
}

void setup() {
  Serial.begin(9600);
  esp.begin(9600);

  setAllSpeed(motorSpeed);
  stopMotor();
  Serial.println("Rover ready");
}

void loop() {
  while (esp.available()) {
    char c = esp.read();

    if (c == 'F') {
      forwardMove();
    } 
    else if (c == 'B') {
      backwardMove();
    } 
    else if (c == 'L') {
      leftTurn();
    } 
    else if (c == 'R') {
      rightTurn();
    } 
    else if (c == 'S') {
      stopMotor();
    } 
    else if (c == 'V') {
      inputBuffer = "";
      delay(5);

      while (esp.available()) {
        char d = esp.read();
        if (d == '\n' || d == '\r') break;
        inputBuffer += d;
      }

      int sliderSpeed = inputBuffer.toInt();
      setSpeedFromSlider(sliderSpeed);
    }
  }
}