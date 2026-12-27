# I draw on my phone and this tiny OLED copies me live (ESP32)

Draw or type on your phone and a small OLED copies it live. The ESP32 hosts the web page, so there is no app to install.

- Watch it: https://youtube.com/shorts/ve155lOELp4
- Full build guide: https://www.oledanimationmaker.com/blog/esp32-oled-display-project.html
- Free OLED tools: https://www.oledanimationmaker.com

![ESP32 and OLED wiring diagram](circuit-diagram.png)

## Parts

- ESP32 dev board
- 0.96 inch OLED, 128x64, I2C, SH1106 or SSD1306
- 4 jumper wires
- Breadboard
- Micro USB or USB-C data cable for your board

## Wiring

| OLED | ESP32 dev board | ESP32-C3 Super Mini |
|---|---|---|
| VCC | 3V3 | 3V3 |
| GND | GND | GND |
| SDA | GPIO 21 | GPIO 8 |
| SCL | GPIO 22 | GPIO 9 |

## Upload

1. Arduino IDE > Boards Manager > install "esp32" by Espressif Systems.
2. Library Manager > install "Adafruit SSD1306" (say yes to Adafruit GFX too).
3. Open `phone_draw/phone_draw.ino` and type your WiFi name and password in `secrets.h` (2.4 GHz only).
4. SSD1306 display? Set `OLED_SH1106` to `false`. The code comes set for an SH1106.
5. Tools > Board > "ESP32 Dev Module", pick the port and click Upload.

## Use

Open the address on the OLED in the browser of a phone on the same WiFi. If your WiFi isn't found, the ESP32 makes its own network, "Phone Draw" (password `draw1234`), and the page is at 192.168.4.1. The page has no login, so anyone on the same WiFi can draw.

## If the screen looks wrong

| Problem | Fix |
|---|---|
| Random dots | Change `OLED_SH1106` |
| Picture two dots to the side | Set `OLED_SHIFT` to 2 (or 0) |
| Upside down | Set `FLIP_SCREEN` to `true` |

Don't upload your own `secrets.h` anywhere public once your WiFi password is in it.

By Ashish, OLED Animator: [Instagram](https://www.instagram.com/oled_animator) and [YouTube](https://www.youtube.com/@oled_animator)
