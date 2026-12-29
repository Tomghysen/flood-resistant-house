#include <IRremote.h>

//set pins
const int irPin = 11;
const int standby = 9;

//motor_1 pins
const int motor1Pwm = 3;
const int motor1DirA = 4;
const int motor1DirB = 5;

//motor_2 pins
const int motor2Pwm = 6;
const int motor2DirA = 7;
const int motor2DirB = 8;

//define hex of buttons we want to use
const uint32_t code2 = 0xE718FF00;
const uint32_t code8 = 0xAD52FF00;
const uint32_t code1 = 0xF30CFF00;
const uint32_t code3 = 0xA15EFF00;
const uint32_t code7 = 0xBD42FF00;
const uint32_t code9 = 0xB54AFF00;

//set states 2 = both up, 8 = both down, 1 = left up, 3 = right up, 7 = left down, 9 = right down, 0 = stop
int state = 0;

unsigned long lastSeen = 0;
const unsigned long timeout = 250;
uint32_t lastCommandCode = 0;

void setup() {
  IrReceiver.begin(irPin);
  pinMode(motor1Pwm, OUTPUT);
  pinMode(motor1DirA, OUTPUT);
  pinMode(motor1DirB, OUTPUT);
  pinMode(motor2Pwm, OUTPUT);
  pinMode(motor2DirA, OUTPUT);
  pinMode(motor2DirB, OUTPUT);
  pinMode(standby, OUTPUT);
}

void loop() {
  if (IrReceiver.decode()) {
    bool isRepeat = (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT);
    uint32_t code = IrReceiver.decodedIRData.decodedRawData;

    if (isRepeat) code = lastCommandCode;

    if (code == code2) {
      state = 2; lastSeen = millis();
      if (!isRepeat) lastCommandCode = code;
    } else if (code == code8) {
      state = 8; lastSeen = millis();
      if (!isRepeat) lastCommandCode = code;
    } else if (code == code1) {
      state = 1; lastSeen = millis();
      if (!isRepeat) lastCommandCode = code;
    } else if (code == code3) {
      state = 3; lastSeen = millis();
      if (!isRepeat) lastCommandCode = code;
    } else if (code == code7) {
      state = 7; lastSeen = millis();
      if (!isRepeat) lastCommandCode = code;
    } else if (code == code9) {
      state = 9; lastSeen = millis();
      if (!isRepeat) lastCommandCode = code;
    }

    IrReceiver.resume();
  }

  if (state != 0 && (millis() - lastSeen) > timeout) {
    state = 0;
    lastCommandCode = 0;
  }

  if (state == 2) {
    digitalWrite(standby, HIGH);
    digitalWrite(motor1DirA, LOW); digitalWrite(motor1DirB, HIGH); analogWrite(motor1Pwm, 100);
    digitalWrite(motor2DirA, LOW); digitalWrite(motor2DirB, HIGH); analogWrite(motor2Pwm, 100);
  } else if (state == 8) {
    digitalWrite(standby, HIGH);
    digitalWrite(motor1DirA, HIGH); digitalWrite(motor1DirB, LOW); analogWrite(motor1Pwm, 100);
    digitalWrite(motor2DirA, HIGH); digitalWrite(motor2DirB, LOW); analogWrite(motor2Pwm, 100);
  } else if (state == 1) {
    // left/motor1 up only
    digitalWrite(standby, HIGH);
    digitalWrite(motor1DirA, LOW); digitalWrite(motor1DirB, HIGH); analogWrite(motor1Pwm, 100);
    digitalWrite(motor2DirA, LOW);  digitalWrite(motor2DirB, LOW); analogWrite(motor2Pwm, 0);
  } else if (state == 3) {
    // right/motor2 up only
    digitalWrite(standby, HIGH);
    digitalWrite(motor1DirA, LOW);  digitalWrite(motor1DirB, LOW); analogWrite(motor1Pwm, 0);
    digitalWrite(motor2DirA, LOW); digitalWrite(motor2DirB, HIGH); analogWrite(motor2Pwm, 100);
  } else if (state == 7) {
    // left/motor1 down only
    digitalWrite(standby, HIGH);
    digitalWrite(motor1DirA, HIGH); digitalWrite(motor1DirB, LOW); analogWrite(motor1Pwm, 100);
    digitalWrite(motor2DirA, LOW); digitalWrite(motor2DirB, LOW);  analogWrite(motor2Pwm, 0);
  } else if (state == 9) {
    // right/motor2 down only
    digitalWrite(standby, HIGH);
    digitalWrite(motor1DirA, LOW); digitalWrite(motor1DirB, LOW);  analogWrite(motor1Pwm, 0);
    digitalWrite(motor2DirA, HIGH); digitalWrite(motor2DirB, LOW); analogWrite(motor2Pwm, 100);
  } else {
    digitalWrite(standby, LOW);
    digitalWrite(motor1DirA, LOW); digitalWrite(motor1DirB, LOW); analogWrite(motor1Pwm, 0);
    digitalWrite(motor2DirA, LOW); digitalWrite(motor2DirB, LOW); analogWrite(motor2Pwm, 0);
  }
}