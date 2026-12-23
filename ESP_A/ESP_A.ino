#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SS_PIN 5
#define RST_PIN 22
#define BUZZER 4

MFRC522 rfid(SS_PIN, RST_PIN);

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

String baseURL = "https://YOUR_PROJECT.firebaseio.com/";

struct Product {
  String uid;
  String name;
  int price;
};

Product products[] = {
  {"DEAD0001", "Shampoo", 120},
  {"DEAD0002", "Soap", 40},
  {"DEAD0003", "Biscuit", 30},
  {"DEAD0004", "Milk", 60},
  {"DEAD0005", "Chips", 50}
};

int total = 0;
unsigned long lastScan = 0;

void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(BUZZER, OUTPUT);

  Wire.begin(21, 27);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  showMessage("Connected");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  if (millis() - lastScan < 2000) return;
  lastScan = millis();

  String uid = getUID();
  Serial.println(uid);

  for (auto &p : products) {
    if (uid == p.uid) {

      int qty = addToFirebase(p.uid, p.name, p.price);  // 🔥 updated

      total += p.price;
      updateTotal();

      showItem(p.name, p.price, qty);  // 🔥 updated
      beep();
      break;
    }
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

// 🔥 UPDATED FUNCTION (QTY + TIME)
int addToFirebase(String uid, String name, int price) {
  HTTPClient http;

  String url = baseURL + "Cart_01/items/" + uid + ".json";

  // GET existing data
  http.begin(url);
  http.GET();
  String response = http.getString();
  http.end();

  int quantity = 1;

  if (response != "null") {
    int qIndex = response.indexOf("\"quantity\":");
    if (qIndex != -1) {
      int start = response.indexOf(":", qIndex) + 1;
      int end = response.indexOf(",", start);
      if (end == -1) end = response.indexOf("}", start);
      quantity = response.substring(start, end).toInt() + 1;
    }
  }

  // 🔥 TIME (simple runtime clock)
  unsigned long t = millis() / 1000;
  String timeStr = String((t/3600)%24) + ":" + String((t/60)%60) + ":" + String(t%60);

  // 🔥 JSON UPDATE
  String json = "{";
  json += "\"name\":\"" + name + "\",";
  json += "\"price\":" + String(price) + ",";
  json += "\"quantity\":" + String(quantity) + ",";
  json += "\"time\":\"" + timeStr + "\"";
  json += "}";

  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.PUT(json);
  http.end();

  return quantity;
}

void updateTotal() {
  HTTPClient http;

  String url = baseURL + "Cart_01/total.json";
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.PUT(String(total));
  http.end();
}

// 🔥 UPDATED OLED
void showItem(String name, int price, int qty) {
  display.clearDisplay();
  display.setCursor(0,0);

  display.println("Item: " + name);
  display.println("Price: Rs " + String(price));
  display.println("Qty: " + String(qty));
  display.println("----------------");
  display.println("Total: Rs " + String(total));

  display.display();
}

void showMessage(String msg) {
  display.clearDisplay();
  display.setCursor(0,20);
  display.println(msg);
  display.display();
}

void beep() {
  digitalWrite(BUZZER, HIGH);
  delay(150);
  digitalWrite(BUZZER, LOW);
}
