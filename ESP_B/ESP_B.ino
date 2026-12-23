#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5
#define RST_PIN 22
#define BUZZER 4
#define LED_PIN 2   // 🔥 built-in LED

MFRC522 rfid(SS_PIN, RST_PIN);

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

String baseURL = "https://YOUR_PROJECT.firebaseio.com/";

void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(BUZZER, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String uid = getUID();

  if (!isItemPresent(uid)) {
    Serial.println("THEFT");
    alarm();
  } 
  else if (!isPaid()) {
    Serial.println("NOT PAID");
    alarm();
  } 
  else {
    Serial.println("PAID - EXIT OK");
    markOut(uid);
    successBlink();   // 🔥 LED blink
  }

  rfid.PICC_HaltA();
}

String getUID() {
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  return uid;
}

bool isItemPresent(String uid) {
  HTTPClient http;

  String url = baseURL + "Cart_01/items/" + uid + ".json";
  http.begin(url);
  http.GET();
  String response = http.getString();
  http.end();

  return (response != "null");
}

bool isPaid() {
  HTTPClient http;

  String url = baseURL + "Cart_01/payment_status.json";
  http.begin(url);
  http.GET();
  String response = http.getString();
  http.end();

  return (response == "\"PAID\"");
}

void markOut(String uid) {
  HTTPClient http;

  String url = baseURL + "Cart_01/items/" + uid + "/out.json";
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.PUT("true");
  http.end();
}

// 🔴 ERROR (THEFT / NOT PAID)
void alarm() {
  digitalWrite(BUZZER, HIGH);
  delay(1200);
  digitalWrite(BUZZER, LOW);
}

// 🟢 SUCCESS (PAID)
void successBlink() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
}
