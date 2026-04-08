#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 9
#define SERVO_PIN 6
#define BUZZER_PIN A0
#define GREEN_LED A1
#define RED_LED A2

LiquidCrystal lcd(8, 7, 5, 4, 3, 2);
Servo doorServo;
MFRC522 rfid(SS_PIN, RST_PIN);

// Ajusta estos si tu servo abre/cierra al revés
const int CLOSED_ANGLE = 90;
const int OPEN_ANGLE = 0;

// Tu tarjeta válida
byte authorizedUID[] = {0x85, 0x9A, 0x25, 0xAE};
byte authorizedUIDLength = 4;

int failedAttempts = 0;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  lcd.begin(16, 2);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  doorServo.attach(SERVO_PIN);
  doorServo.write(CLOSED_ANGLE);

  lcd.clear();
  lcd.print("Scan Card");
  lcd.setCursor(0, 1);
  lcd.print("Door Closed");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  if (isAuthorizedCard()) {
    accessGranted();
  } else {
    accessDenied();
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(800);
}

bool isAuthorizedCard() {
  if (rfid.uid.size != authorizedUIDLength) return false;

  for (byte i = 0; i < authorizedUIDLength; i++) {
    if (rfid.uid.uidByte[i] != authorizedUID[i]) return false;
  }
  return true;
}

void accessGranted() {
  failedAttempts = 0;

  // Asegurar estado visual
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  lcd.clear();
  lcd.print("Access Granted");
  lcd.setCursor(0, 1);
  lcd.print("Door Opening");

  tone(BUZZER_PIN, 1500);
  delay(200);
  noTone(BUZZER_PIN);

  openDoor();

  delay(2000);   // abierta por 2 segundos

  lcd.clear();
  lcd.print("Door Closing");
  closeDoor();

  digitalWrite(GREEN_LED, LOW);

  delay(500);
  lcd.clear();
  lcd.print("Scan Card");
  lcd.setCursor(0, 1);
  lcd.print("Door Closed");
}

void accessDenied() {
  failedAttempts++;

  // Siempre mantener puerta cerrada
  doorServo.write(CLOSED_ANGLE);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  if (failedAttempts < 3) {
    lcd.clear();
    lcd.print("Access Denied");
    lcd.setCursor(0, 1);
    lcd.print("Try Again");

    tone(BUZZER_PIN, 700);
    delay(300);
    noTone(BUZZER_PIN);

    delay(1500);
    digitalWrite(RED_LED, LOW);
  } else {
    lcd.clear();
    lcd.print("Access Denied");
    lcd.setCursor(0, 1);
    lcd.print("Alarm Active");

    delay(2000);

    for (int i = 0; i < 8; i++) {
      digitalWrite(RED_LED, HIGH);
      tone(BUZZER_PIN, 1000);
      delay(150);

      digitalWrite(RED_LED, LOW);
      tone(BUZZER_PIN, 1400);
      delay(150);
    }
    noTone(BUZZER_PIN);

    // Dejar puerta cerrada
    doorServo.write(CLOSED_ANGLE);

    failedAttempts = 0;
  }

  lcd.clear();
  lcd.print("Scan Card");
  lcd.setCursor(0, 1);
  lcd.print("Door Closed");
}

void openDoor() {
  if (OPEN_ANGLE > CLOSED_ANGLE) {
    for (int pos = CLOSED_ANGLE; pos <= OPEN_ANGLE; pos++) {
      doorServo.write(pos);
      delay(10);
    }
  } else {
    for (int pos = CLOSED_ANGLE; pos >= OPEN_ANGLE; pos--) {
      doorServo.write(pos);
      delay(10);
    }
  }
}

void closeDoor() {
  if (CLOSED_ANGLE > OPEN_ANGLE) {
    for (int pos = OPEN_ANGLE; pos <= CLOSED_ANGLE; pos++) {
      doorServo.write(pos);
      delay(10);
    }
  } else {
    for (int pos = OPEN_ANGLE; pos >= CLOSED_ANGLE; pos--) {
      doorServo.write(pos);
      delay(10);
    }
  }
}