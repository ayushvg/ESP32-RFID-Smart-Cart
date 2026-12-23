# ESP32 smart shopping cart

A team prototype for RFID checkout. One ESP32 reads product tags, displays item details and updates a cart in Firebase. A second ESP32 checks the payment flag at the exit and signals the result with an LED or buzzer.

## Firmware

| Sketch | Purpose |
| --- | --- |
| [ESP_A.ino](ESP_A.ino) | Cart reader, OLED and running total |
| [ESP_B.ino](ESP_B.ino) | Exit reader and payment status check |
| [RFID.ino](RFID.ino) | Standalone reader and LED test |
| [led.ino](led.ino) | LED test |
| [RFID_sheets.ino](RFID_sheets.ino) | Separate Google Sheets logging experiment |

## Bench setup

1. Open each sketch separately in Arduino IDE. Let the IDE create a matching folder for each one. Select your ESP32 board and port.
2. Install MFRC522, Adafruit GFX and Adafruit SSD1306. The ESP32 board package provides WiFi, HTTPClient, Wire and SPI.
3. Check the sketch pin definitions against your wiring. The cart firmware uses GPIO 5 for chip select, 22 for RFID reset, 4 for the buzzer and 21/27 for OLED SDA/SCL. The exit LED uses GPIO 2.
4. Replace sample tag IDs and connection placeholders in a local copy. Keep the trailing slash on the database URL. Use an isolated test backend and sample data. Configure authentication before connecting to a live service.
5. Run the reader test first. Then check the cart total after a scan and test both payment states at the exit.

## Scope and credits

Gati Shakti Vishwavidyalaya team project by Assir Thota, Ayush Vaibhav Gond, Shreya Mohanty, Srijan Gupta and Vanshika Gupta. Firmware adapted from the team's Arduino archive. This public copy uses example identifiers and connection settings. The payment flag simulates checkout. No live payment gateway is included.
