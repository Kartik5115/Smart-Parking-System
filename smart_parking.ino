#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gateServo;

// 🔌 IR Slot Pins
#define IR_SLOT1 2
#define IR_SLOT2 3
#define IR_SLOT3 5

// 🔊 Ultrasonic Sensor Pins
#define TRIG_PIN 7
#define ECHO_PIN 8

#define SERVO_PIN 9

void setup() {
  pinMode(IR_SLOT1, INPUT);
  pinMode(IR_SLOT2, INPUT);
  pinMode(IR_SLOT3, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  gateServo.attach(SERVO_PIN);
  gateServo.write(0);

  lcd.init();
  lcd.backlight();

  // 🎉 Welcome Screen
  lcd.setCursor(0, 0);
  lcd.print("Welcome to");
  lcd.setCursor(0, 1);
  lcd.print("Kartik Parking");
  delay(4000);

  lcd.clear();
}

// 🔊 Distance Function
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2;

  return distance;
}

void loop() {

  int s1 = digitalRead(IR_SLOT1);
  int s2 = digitalRead(IR_SLOT2);
  int s3 = digitalRead(IR_SLOT3);

  // Convert to status
  String slot1 = (s1 == HIGH) ? "E" : "O"; // E = Empty, O = Occupied
  String slot2 = (s2 == HIGH) ? "E" : "O";
  String slot3 = (s3 == HIGH) ? "E" : "O";

  int emptySlots = 0;
  if (s1 == HIGH) emptySlots++;
  if (s2 == HIGH) emptySlots++;
  if (s3 == HIGH) emptySlots++;

  // 📟 Display Line 1
  lcd.setCursor(0, 0);
  lcd.print("S1:");
  lcd.print(slot1);
  lcd.print(" S2:");
  lcd.print(slot2);
  lcd.print(" S3:");
  lcd.print(slot3);

  // 📟 Display Line 2
  lcd.setCursor(0, 1);

  if (emptySlots == 0) {
    lcd.print("Parking FULL   ");
  } else {
    lcd.print("Free:");
    lcd.print(emptySlots);
    lcd.print(" Slots     ");
  }

  // 🚗 Car Detection
  long distance = getDistance();

  if (distance > 0 && distance < 10) {

    if (emptySlots > 0) {
      lcd.setCursor(0, 1);
      lcd.print("Welcome        ");

      gateServo.write(90);
      delay(3000);
      gateServo.write(0);
    }
    else {
      lcd.setCursor(0, 1);
      lcd.print("No Space       ");
      delay(1500);
    }
  }

  delay(500);
}