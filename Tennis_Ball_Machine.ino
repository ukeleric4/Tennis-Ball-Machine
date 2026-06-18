#include <LiquidCrystal.h>
#include <IRremote.h>
#include <Servo.h>

const int rs = 22, en = 23, d4 = 24, d5 = 26, d6 = 28, d7 = 30;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
IRrecv IR(34);

const int ENA = 3, IN1 = 29, IN2 = 31, ENB = 2, IN3 = 25, IN4 = 27, ENA_transfer = 4, IN1_transfer = 35, IN2_transfer = 33;

Servo pitchServo;
Servo yawServo;

int currentLine = 0;
String modes[] = {"Sweep", "Depth", "Random", "Manual"};
int currentMode = 0;
int frequency = 4;
int topSpeed = 50;
int bottomSpeed = 50;
String direction[] = {"Left", "Middle", "Right"};
int currentDirection = 0;
String angle[] = {"Low", "Middle", "High"};
int currentAngle = 0;

byte smiley[8] = {0b00000, 0b00000, 0b01010, 0b00000,
                  0b00000, 0b10001, 0b01110, 0b00000};

void setup() {
  // Initialize hardware
  yawServo.attach(11);
  pitchServo.attach(12);

    // Top shooter motor
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
    // Bottom shooter motor
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
    // Transfer motor
  pinMode(ENA_transfer, OUTPUT);
  pinMode(IN1_transfer, OUTPUT);
  pinMode(IN2_transfer, OUTPUT);

  // Screen stuff
  lcd.begin(16, 2);
  Serial.begin(9600);
  IR.enableIRIn();

  lcd.createChar(1, smiley);
  lcd.setCursor(3, 0);

  lcd.print("Welcome! ");
  lcd.write(byte(1));
  delay(1000);
  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.scrollDisplayRight();
  lcd.print("Remote to ");
  lcd.setCursor(1, 1);
  lcd.print("change modes");
  delay(3000);
  lcd.clear();

  writeServo(pitchServo, 0);
}

void loop() {
  updateHardware();

  updateScreen();
  checkIrReceiver();

  Serial.println("check");
}

// ----------Hardware Functions----------

void updateHardware() {
  switch (currentMode) {
    // Sweep
    case 0:
      break;

    // Depth
    case 1:
      writeServo(yawServo, 90);
      break;

    // Random
    case 2:
      break;

    // Manual
    case 3:
      //digitalWrite(IN1, HIGH);
      //digitalWrite(IN2, LOW);
      //digitalWrite(ENA, HIGH);
      if (currentAngle == 0) {
        writeServo(pitchServo, 0);
      } else if (currentAngle == 1) {
        writeServo(pitchServo, 90);
      } else {
        writeServo(pitchServo, 180);
      }

      if (currentDirection == 0) {
        writeServo(yawServo, 0);
      } else if (currentDirection == 1) {
        writeServo(yawServo, 90);
      } else {
        writeServo(yawServo, 180);
      }
      break;
  }
}

void writeServo(Servo &servo, float angle) {
  int value = (angle / 270.0) * 180.0;
  servo.write(value);
}

void powerTopShooter(int percent) {
  percent = constrain(percent, -100, 100);

  if (percent > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else if (percent < 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  int pwm = abs(percent) * 255 / 100;
  analogWrite(ENA, pwm);
}

void powerBottomShooter(int percent) {
  percent = constrain(percent, -100, 100);

  if (percent > 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else if (percent < 0) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }

  int pwm = abs(percent) * 255 / 100;
  analogWrite(ENB, pwm);
}

void driveTransfer(int percent) {
  percent = constrain(percent, -100, 100);

  if (percent > 0) {
    digitalWrite(IN1_transfer, HIGH);
    digitalWrite(IN2_transfer, LOW);
  } else if (percent < 0) {
    digitalWrite(IN1_transfer, LOW);
    digitalWrite(IN2_transfer, HIGH);
  } else {
    digitalWrite(IN1_transfer, LOW);
    digitalWrite(IN2_transfer, LOW);
  }

  int pwm = abs(percent) * 255 / 100;
  analogWrite(ENA_transfer, pwm);
}

// ----------Main LCD Screen Updates----------
void updateScreen() {
  lcd.clear();
  switch (currentLine) {
    case (0):
      printMode(0);
      printFrequency(1);
      break;
    case (1):
      printFrequency(0);
      printTopWheelSpeed(1);
      break;
    case (2):
      printTopWheelSpeed(0);
      printBottomWheelSpeed(1);
      break;
    case (3):
      printBottomWheelSpeed(0);
      printDirection(1);
      break;
    case (4):
      printDirection(0);
      printAngle(1);
      break;
  }
}

void checkIrReceiver() {
  if (IR.decode()) {
    uint16_t button = IR.decodedIRData.decodedRawData >> 16;
    Serial.println(button);
    
    switch(button) {
      case (47175):
        if (currentMode != 3) {
          currentMode += 1;
        } else {
          currentMode = 0;
        }
        break;
      case (47940):
        if (frequency != 2) {
          frequency--;
        }
        break;
      case (48195):
        frequency++;
        break;
      case (63495):
        if (currentLine < 4) {
          currentLine++;
        }
        break;
      case (62985):
        if (currentLine > 0) {
          currentLine--;
        }
        break;
      case (47430):
        if (topSpeed < 100) {
          topSpeed += 10;
        }
        break;
      case (48960):
        if (topSpeed > 0) {
          topSpeed -= 10;
        }
        break;
      case (59925):
        if (bottomSpeed < 100) {
          bottomSpeed += 10;
        }
        break;
      case (58905):
        if (bottomSpeed > 0) {
          bottomSpeed -= 10;
        }
        break;
      case (59670):
        if (currentDirection != 2) {
          currentDirection += 1;
        } else {
          currentDirection = 0;
        }
        break;
      case (61965):
        if (currentAngle != 2) {
          currentAngle += 1;
        } else {
          currentAngle = 0;
        }
        break;
    }

    delay(250);
    IR.resume();
  } else {
    delay(250);
  }
}

// ----------LCD Screen Helper Functions----------
void printMode(int line) {
  lcd.setCursor(0, line);
  lcd.print("Mode: ");
  lcd.print(modes[currentMode]);
}

void printFrequency(int line) {
  lcd.setCursor(0, line);
  lcd.print("Frequency: ");
  lcd.print(frequency);
  lcd.print("s");
}

void printTopWheelSpeed(int line) {
  lcd.setCursor(0, line);
  lcd.print("Top: ");
  lcd.print(topSpeed);
  lcd.print("%");
}

void printBottomWheelSpeed(int line) {
  lcd.setCursor(0, line);
  lcd.print("Bottom: ");
  lcd.print(bottomSpeed);
  lcd.print("%");
}

void printDirection(int line) {
  lcd.setCursor(0, line);
  lcd.print("Orient: ");
  lcd.print(direction[currentDirection]);
}

void printAngle(int line) {
  lcd.setCursor(0, line);
  lcd.print("Angle: ");
  lcd.print(angle[currentAngle]);
}