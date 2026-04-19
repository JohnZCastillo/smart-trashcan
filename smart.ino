#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int IR_PIN = 9;
const int MOISTURE_PIN = A0;
const int SERVO_PIN = 6;
const int GREEN_LED = 4;
const int RED_LED = 3;
const int BUZZER_PIN = 7;

const int MOISTURE_THRESHOLD = 1000;
const int NON_BIO_ANGLE = 90;
const int BIO_ANGLE = 45;
const int LID_CLOSE_ANGLE = 0;
const int OPEN_DURATION = 4000;
const int DEBOUNCE_DELAY = 300;
int flag = 0;

Servo lidServo;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  showLCD("Smart Trash Can", "Starting...");

  pinMode(IR_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lidServo.attach(SERVO_PIN);
  lidServo.write(LID_CLOSE_ANGLE);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  delay(2000);
  showLCD("Ready", "Place trash");
}

void loop() {

  if(flag == 0){
    showLCD("Ready", "Place trash");
  }

  // showLCD("Scanning", "Checking IR...");

  int irValue = digitalRead(IR_PIN);
  Serial.print("IR Value: ");
  Serial.println(irValue);

  if (irValue == LOW) {
    showLCD("Object detected", "Checking moisture");
    delay(DEBOUNCE_DELAY);

    int moistureValue = analogRead(MOISTURE_PIN);
    Serial.print("Moisture: ");
    Serial.println(moistureValue);

    showLCD("Moisture:", String(moistureValue));

    delay(1000);

    if (moistureValue > MOISTURE_THRESHOLD) {
      showLCD("Non-biodegradable", "Opening lid");
      delay(3000);
        handleWaste(NON_BIO_ANGLE, RED_LED, GREEN_LED, 2);
    } else {
      showLCD("Biodegradable", "Opening lid");
      delay(3000);
      handleWaste(BIO_ANGLE, GREEN_LED, RED_LED , 3);
    }

    flag = 0;
    resetSystem();
    delay(2000);
  } else {
    flag = 1;
  }

  delay(100);
}

void handleWaste(int angle, int activeLed, int otherLed, int beepTimes) {
  digitalWrite(activeLed, HIGH);
  digitalWrite(otherLed, LOW);

  showLCD("Opening lid", "Angle: " + String(angle));
  lidServo.write(angle);
  beep(beepTimes);
  delay(OPEN_DURATION);

  showLCD("Lid opened", "Please drop it");
}

void resetSystem() {
  showLCD("Closing lid", "Resetting...");
  lidServo.write(LID_CLOSE_ANGLE);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  delay(1000);
  showLCD("Ready", "Place trash");
}

void beep(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN, LOW);
    delay(200);
  }
}

void showLCD(String line1, String line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1.substring(0, 16));
  lcd.setCursor(0, 1);
  lcd.print(line2.substring(0, 16));
}