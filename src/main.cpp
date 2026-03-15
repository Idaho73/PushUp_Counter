#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <IRremote.hpp>

const int trigPin = 9;
const int echoPin = 10;
const int THERM_PIN = A0;
static int IR_RECEIVE_PIN = 12;

static constexpr uint8_t BTN_RESET  = 0x16;
static constexpr uint8_t BTN_MODE   = 0x09;
static constexpr uint8_t BTN_PLUS   = 0x15;
static constexpr uint8_t BTN_MINUS  = 0x07;

int pushUpNum = 0;
int pushUpLeft = 10;
bool isPushedUp = false;

bool countdownMode = false;   

LiquidCrystal_I2C lcd(0x27, 16, 2);

float duration = 0;
float distance = 0;

void updateDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);

  if (!countdownMode) {
    lcd.print("Mode: Count Up");
    lcd.setCursor(0, 1);
    lcd.print("Count: ");
    lcd.print(pushUpNum);
  } else {
    if (pushUpLeft == 0) {
      lcd.print("Congratulations!");
      lcd.setCursor(0, 1);
      lcd.print("Goal reached!");
    } else {
    lcd.print("Mode: CountDown");
    lcd.setCursor(0, 1);
    lcd.print("Left: ");
    lcd.print(pushUpLeft);
    }
  }
}

void handleIrCommand(uint8_t command) {
  if (command == BTN_MODE) {
    countdownMode = !countdownMode;
    updateDisplay();
    return;
  }

  if (command == BTN_RESET) {
    pushUpNum = 0;
    updateDisplay();
    return;
  }

  if (countdownMode) {
    if (command == BTN_PLUS) {
      pushUpLeft++;
      updateDisplay();
      return;
    }

    if (command == BTN_MINUS) {
      if (pushUpLeft > 0) {
        pushUpLeft--;
      }
      updateDisplay();
      return;
    }
  }
}

void setup() {
  lcd.init();
  lcd.backlight();

  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN, DISABLE_LED_FEEDBACK);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  updateDisplay();
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);
  distance = (duration * 0.0343) / 2.0;

  if (duration > 0) {
    Serial.print("Distance: ");
    Serial.println(distance);
  }


  if (duration > 0) {
    if (distance < 10 && isPushedUp) {
      if (!countdownMode) {
        pushUpNum++;
      } else {
        if (pushUpLeft > 0) {
          pushUpLeft--;
        }
      }

      isPushedUp = false;
      updateDisplay();
    }

    if (distance > 20) {
      isPushedUp = true;
    }
  }

  if (IrReceiver.decode()) {
    auto data = IrReceiver.decodedIRData;

    Serial.print("IR protocol=");
    Serial.print(getProtocolString(data.protocol));
    Serial.print(" address=0x");
    Serial.print(data.address, HEX);
    Serial.print(" command=0x");
    Serial.println(data.command, HEX);

    handleIrCommand(data.command);
    IrReceiver.resume();
  }

  delay(100);
}