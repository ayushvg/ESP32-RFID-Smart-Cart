# ESP32 smart shopping cart

`Embedded C++` · `ESP32` · `RFID` · `Firebase Realtime Database`

One ESP32 scans products and updates an OLED display. A second ESP32 reads a tag at the exit, looks for the item in the cart and checks a simulated payment flag. The prototype demonstrates how two devices coordinate through a shared database.

## Follow one scan

```mermaid
flowchart TD
    A["Cart RFID reader"] --> B["ESP32 A finds the product"]
    B --> C["OLED shows quantity and total"]
    B --> D["Firebase Cart_01"]
    E["Exit RFID reader"] --> F["ESP32 B reads item and status"]
    D --> F
    F --> G{"Item found and PAID?"}
    G -->|Yes| H["Write out flag and flash LED"]
    G -->|No| I["Sound buzzer"]
```

The payment flag is set externally for a bench demonstration. No payment gateway is included.

## Choose a sketch

| Sketch | Purpose |
| --- | --- |
| [ESP_A](ESP_A/ESP_A.ino) | Cart reader, OLED and running total |
| [ESP_B](ESP_B/ESP_B.ino) | Exit reader and payment check |
| [RFID](RFID/RFID.ino) | Standalone reader and LED test |
| [led](led/led.ino) | Standalone LED test |
| [RFID_sheets](RFID_sheets/RFID_sheets.ino) | Optional Google Sheets logging experiment |

Each folder contains a separate Arduino sketch. Only ESP_A and ESP_B are needed for the two-controller demo.

## Hardware and connections

| Component | Quantity for the demo | Pins used by the firmware |
| --- | ---: | --- |
| ESP32 development board | 2 | One per station |
| MFRC522 reader | 2 | SPI, chip select GPIO 5, reset GPIO 22 on each board |
| SSD1306 OLED, 128 × 64 | 1 | Cart only, SDA GPIO 21 and SCL GPIO 27 |
| Buzzer | 2 | GPIO 4 on each board |
| Indicator LED | 1 | Exit board GPIO 2 |
| Test tags | 2 or more | Use a registered and an unknown tag |

The sketches call `SPI.begin()`. Confirm your board's default SPI pins. The OLED clock uses GPIO 27 because GPIO 22 is assigned to RFID reset.

## Run a bench test

1. Install Arduino IDE with ESP32 board support, MFRC522, Adafruit SSD1306 and Adafruit GFX. WiFi, HTTPClient, Wire and SPI come with ESP32 support.
2. Open the RFID sketch first. Read a test tag's UID and use its uppercase hexadecimal value in the cart product table.
3. Work in a local copy. Replace the Wi-Fi placeholders and set the same `baseURL` on both boards, including its trailing slash. Keep connection details out of commits.
4. Use a controlled test backend with sample records. The supplied HTTP calls do not include authentication. Do not make a real database publicly writable. Configure authenticated access before any live integration.
5. Select the board and port for each controller. Verify and upload ESP_A to the cart and ESP_B to the exit. Start each test with a known cart state.

## Expected behavior

| Input | Expected indication |
| --- | --- |
| Scan sample shampoo and soap once each | Cart total Rs 160 using the supplied prices of 120 and 40 |
| Exit tag has no item record | Alarm |
| Item exists but the payment flag is not PAID | Alarm |
| Item exists and the flag is PAID | Three LED flashes and a request to set the item’s out flag |

These are checks derived from the firmware. The database paths are `Cart_01/items/<UID>`, `Cart_01/total` and `Cart_01/payment_status`. For the paid case, use the string `PAID`.

## Limitations and next steps

The total is stored in RAM and resets on restart. The exit sketch tests the response body without validating every HTTP response code. A network error can therefore be misinterpreted. The out flag is written but not checked to prevent repeated exits. Priority improvements are explicit error handling, restart recovery and repeat-scan tests.

## Project team

Assir Thota, Ayush Vaibhav Gond, Shreya Mohanty, Srijan Gupta and Vanshika Gupta · Gati Shakti Vishwavidyalaya

Adapted from the team Arduino archive. The public sketches use sample identifiers and connection settings.
