#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>

// RC522 pins
#define SS_PIN 5
#define RST_PIN 22
#define LED_PIN 2 // Built-in LED

MFRC522 rfid(SS_PIN, RST_PIN);

// WiFi credentials
const char* ssid = "YOUR_WIFI_NAME";         // Replace with your WiFi name
const char* password = "YOUR_WIFI_PASSWORD";   // Replace with your WiFi password

// Google Apps Script Web App URL
const char* serverUrl = "https://script.google.com/macros/s/YOUR_DEPLOYMENT_ID/exec";

// Authorized cards (UID → Name)
struct Card {
  String uid;
  String name;
};

Card authorizedCards[] = {
  {"DEAD0001", "Test user 1"},
  {"DEAD0002", "Test user 2"}
};
const int numCards = sizeof(authorizedCards) / sizeof(authorizedCards[0]);

void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  Serial.println("Scan RFID card...");
}

void loop() {
  // Check for new card
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  // Read UID
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0"; // leading zero
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  Serial.println("UID: " + uid);

  // Match UID with authorized cards
  String name = "Unknown";
  for (int i = 0; i < numCards; i++) {
    if (uid == authorizedCards[i].uid) {
      name = authorizedCards[i].name;
      break;
    }
  }

  // Blink built-in LED
  blinkLED();

  // Upload to Google Sheet
  uploadData(uid, name);

  rfid.PICC_HaltA(); // Stop reading
}

// Blink LED once
void blinkLED() {
  digitalWrite(LED_PIN, HIGH);
  delay(500);
  digitalWrite(LED_PIN, LOW);
}

// Upload data to Google Sheets
void uploadData(String uid, String name) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    String json = "{\"uid\":\"" + uid + "\",\"name\":\"" + name + "\"}";
    int httpResponseCode = http.POST(json);
    String response = http.getString();

    if (httpResponseCode > 0) {
      Serial.println("Data uploaded: " + String(httpResponseCode) + " | Response: " + response);
    } else {
      Serial.println("Error uploading: " + http.errorToString(httpResponseCode));
    }
    http.end();
  } else {
    Serial.println("WiFi not connected");
  }
}
