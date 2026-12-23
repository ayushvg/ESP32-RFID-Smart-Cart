#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5
#define RST_PIN 22
#define LED_PIN 2

MFRC522 rfid(SS_PIN, RST_PIN);

String uid1 = "DEAD0001";
String uid2 = "DEAD0002";

void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";  // Fix single digit
    uid += String(rfid.uid.uidByte[i], HEX);
  }

  uid.toUpperCase();

  Serial.print("UID: ");
  Serial.println(uid);

  if (uid == uid1) {
    Serial.println("Welcome DIYA ✅");
    blinkLED();
  }
  else if (uid == uid2) {
    Serial.println("Welcome ASSIR ✅");
    blinkLED();
  }
  else {
    Serial.println("Unknown Card ❌");
  }

  rfid.PICC_HaltA();
}

void blinkLED() {
  digitalWrite(LED_PIN, HIGH);
  delay(1000);
  digitalWrite(LED_PIN, LOW);
}
