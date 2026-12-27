/*
  ===========================================================================
  Phone Draw (ESP32 + OLED): draw on your phone, the screen copies you
  by OLED Animator

  Website    : https://www.oledanimationmaker.com
  Free tools : make OLED animations, convert images and GIFs to Arduino code
  Instagram  : https://www.instagram.com/oled_animator
  YouTube    : https://www.youtube.com/@oled_animator
  Threads    : https://www.threads.net/@oled_animator
  Facebook   : https://www.facebook.com/profile.php?id=61592347571337
  GitHub     : https://github.com/AshishY794

  Built this? Tag @oled_animator, we would love to see it.
  ===========================================================================
*/

/*
  ============================================================
   PHONE DRAW - draw or write on your phone, the OLED shows it live
  ============================================================
   Wiring              normal ESP32      ESP32-C3 SuperMini
     OLED SDA            GPIO 21           GPIO 8
     OLED SCL            GPIO 22           GPIO 9
     OLED VCC -> 3V3, GND -> GND

   How to use
     1. Put your WiFi name and password in secrets.h, upload.
     2. The OLED shows an address. Open it on a phone on the same WiFi
        (http://phonedraw.local or the numbers).
     3. Draw, type, or send a photo: the OLED copies the phone.
        Sign = a message that scrolls by itself.  More = a clock.
     No home WiFi nearby? It makes its own WiFi "Phone Draw"; the password
     and address are on the OLED.

   The picture, the sign and the clock are remembered when the power goes off.
   Libraries: Adafruit SSD1306, Adafruit GFX.  Boards: "ESP32 Dev Module" or
   "ESP32C3 Dev Module" (USB CDC On Boot: Enabled).
  ============================================================
*/
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <LittleFS.h>
#include <sys/time.h>
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"
#include "page.h"

// =================== SETTINGS ===================
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
const char* HOSTNAME = "phonedraw";      // phone opens http://phonedraw.local
const char* AP_NAME = "Phone Draw";      // his own WiFi, when the home WiFi is not found
const char* AP_PASS = "draw1234";
const bool  FLIP_SCREEN = false;         // true = turn the picture 180 degrees
const bool  OLED_SH1106 = true;          // true = the screen's chip is an SH1106 (most 1.3 inch ones, some 0.96 inch)
                                         // false = SSD1306. Wrong choice = random dots on the screen
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
const int   OLED_SHIFT = 0;              // SH1106 only: picture moved sideways? try 0 or 2
const uint32_t INFO_MS = 10000;          // after power-on the address stays this long, then the saved picture comes

#if CONFIG_IDF_TARGET_ESP32C3
const int PIN_SDA = 8, PIN_SCL = 9;
#else
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
const int PIN_SDA = 21, PIN_SCL = 22;
#endif
// ================================================

const int PIC_BYTES = 128 * 64 / 8;      // 1 bit per dot, the same order as the screen's own memory
const int STRIP_MAX = 1024;              // the widest scrolling message, in dots
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
enum : uint8_t { M_PIC, M_SCROLL, M_CLOCK };

Adafruit_SSD1306 display(128, 64, &Wire, -1, 400000UL, 400000UL);
WebServer server(80);

struct Saved {                           // small things that are remembered
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  uint8_t mode = M_PIC, speed = 2, h12 = 1;
  int16_t stripW = 0, tzMin = 330;       // tzMin: minutes ahead of world time (India = 330)
} cfg;
uint8_t  pic[PIC_BYTES];                 // the picture from the phone
uint8_t  frame[PIC_BYTES];               // what is on the screen now (for the phone)
uint8_t  strip[STRIP_MAX * 8];           // the scrolling message: 8 bytes for every column
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
int32_t  scrollX = 0;
bool     screenOk = false, ownWifi = false, filesOk = false;
uint8_t  oledAddr = 0x3C;
bool     started = false;                // false = the address is still on the screen
bool     dirty = false, unsaved = false; // dirty: the screen must be drawn again
uint32_t changedAt = 0;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
uint32_t holdUntil = 0;                  // the address is shown again until then (0 = no)

static int hexVal(char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1; }
static uint8_t mirror(uint8_t b) { b = (b & 0xF0) >> 4 | (b & 0x0F) << 4; b = (b & 0xCC) >> 2 | (b & 0x33) << 2; return (b & 0xAA) >> 1 | (b & 0x55) << 1; }

// fills out[] from hex letters; false = not hex
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
static bool fromHex(const String& h, uint8_t* out, int n) {
  for (int i = 0; i < n; i++) {
    int a = hexVal(h[i * 2]), b = hexVal(h[i * 2 + 1]);
    if (a < 0 || b < 0) return false;
    out[i] = a << 4 | b;
  }
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  return true;
}

// =================== REMEMBERING ===================
void saveFile(const char* path, const uint8_t* data, size_t n) {
  if (!filesOk) return;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  File f = LittleFS.open(path, "w");
  if (!f) return;
  f.write(data, n);
  f.close();
}
bool loadFile(const char* path, uint8_t* data, size_t n) {
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  if (!filesOk) return false;
  File f = LittleFS.open(path, "r");
  if (!f) return false;
  bool ok = (size_t)f.size() == n && f.read(data, n) == n;
  f.close();
  return ok;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
}
void saveCfg() { saveFile("/cfg", (const uint8_t*)&cfg, sizeof cfg); }

// =================== SCREEN ===================
static void oledCmd(std::initializer_list<uint8_t> c) {
  Wire.beginTransmission(oledAddr);
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  Wire.write((uint8_t)0x00);
  for (uint8_t v : c) Wire.write(v);
  Wire.endTransmission();
}

// an SH1106 takes the picture row by row (8 rows of 8 dots); on some its glass starts 2 dots in (OLED_SHIFT)
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
void sh1106Show() {
  const uint8_t* buf = display.getBuffer();
  Wire.setClock(400000);
  for (uint8_t page = 0; page < 8; page++) {
    oledCmd({(uint8_t)(0xB0 | page), (uint8_t)(OLED_SHIFT & 0x0F), 0x10});
    for (int x = 0; x < 128; x += 32) {
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
      Wire.beginTransmission(oledAddr);
      Wire.write((uint8_t)0x40);
      Wire.write(buf + page * 128 + x, 32);
      Wire.endTransmission();
    }
  }
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
}

// sends the screen's memory to the glass; frame[] keeps a copy the right way up
void present() {
  uint8_t* buf = display.getBuffer();
  if (!buf) return;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  memcpy(frame, buf, PIC_BYTES);
  if (!screenOk) return;                 // no glass: the phone still sees the picture
  if (FLIP_SCREEN) for (int i = 0; i < PIC_BYTES; i++) buf[i] = mirror(frame[PIC_BYTES - 1 - i]);
  if (OLED_SH1106) sh1106Show(); else display.display();
}

// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
void drawScroll() {                      // the message comes in from the right and leaves on the left
  uint8_t* buf = display.getBuffer();
  int total = cfg.stripW + 128;
  int off = scrollX % total;
  for (int x = 0; x < 128; x++) {
    int c = off + x - 128;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    bool in = c >= 0 && c < cfg.stripW;
    for (int p = 0; p < 8; p++) buf[p * 128 + x] = in ? strip[c * 8 + p] : 0;
  }
  scrollX = (scrollX + cfg.speed) % total;
}

// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
static void centered(const char* s, int y, int size) {
  display.setTextSize(size);
  display.setCursor((128 - (int)strlen(s) * 6 * size + size) / 2, y);
  display.print(s);
}

// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
void drawClock() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  time_t t = time(nullptr);
  if (t < 1600000000) {                  // no phone and no internet told him the time yet
    centered("--:--", 10, 4);
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    centered("open the page once", 50, 1);
    return;
  }
  t += cfg.tzMin * 60L;
  struct tm tmv;
  gmtime_r(&t, &tmv);
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  char b[24];
  int h = cfg.h12 ? (tmv.tm_hour % 12 ? tmv.tm_hour % 12 : 12) : tmv.tm_hour;
  snprintf(b, sizeof b, cfg.h12 ? "%d%c%02d" : "%02d%c%02d", h, tmv.tm_sec % 2 ? ' ' : ':', tmv.tm_min);
  centered(b, 8, 4);
  strftime(b, sizeof b, cfg.h12 ? "%a %d %b  %p" : "%a %d %b", &tmv);
  centered(b, 46, 1);
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  display.fillRect(4, 59, 120 * tmv.tm_sec / 59, 2, SSD1306_WHITE);
}

void drawInfo() {                        // where the phone has to go
  display.clearDisplay();
  display.setTextSize(1);
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  display.fillRect(0, 0, 128, 11, SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);
  display.setCursor(34, 2);
  display.print("PHONE DRAW");
  display.setTextColor(SSD1306_WHITE);
  if (ownWifi) {
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    display.setCursor(0, 15); display.print("Join WiFi: "); display.print(AP_NAME);
    display.setCursor(0, 27); display.print("Password: "); display.print(AP_PASS);
    display.setCursor(0, 39); display.print("Then open in browser:");
    display.setCursor(0, 51); display.print(WiFi.softAPIP());
  } else {
    display.setCursor(0, 15); display.print("Open on your phone:");
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    display.setCursor(0, 27); display.print(HOSTNAME); display.print(".local");
    display.setCursor(0, 39); display.print("or");
    display.setCursor(0, 51); display.print(WiFi.localIP());
  }
  present();
}
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com

static void note(const char* a, const char* b) {
  if (!screenOk) return;
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  display.setCursor(0, 20); display.print(a);
  display.setCursor(0, 32); display.print(b);
  present();
}

// =================== WIFI ===================
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
void wifiBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(HOSTNAME);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
#if CONFIG_IDF_TARGET_ESP32C3
  WiFi.setTxPower(WIFI_POWER_8_5dBm);    // small C3 boards connect better with less power
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
#endif
  note("Joining WiFi", WIFI_SSID);
  for (int i = 0; i < 60 && WiFi.status() != WL_CONNECTED; i++) delay(250);     // 15 seconds
  if (WiFi.status() != WL_CONNECTED) {   // not found: his own WiFi, and he keeps looking for home
    WiFi.mode(WIFI_AP_STA);
    ownWifi = WiFi.softAP(AP_NAME, AP_PASS);
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
#if CONFIG_IDF_TARGET_ESP32C3
    WiFi.setTxPower(WIFI_POWER_8_5dBm);
#endif
    Serial.printf("Home WiFi not found. Own WiFi \"%s\", password %s, page at %s\n", AP_NAME, AP_PASS, WiFi.softAPIP().toString().c_str());
  } else {
    Serial.printf("WiFi OK: http://%s.local or http://%s\n", HOSTNAME, WiFi.localIP().toString().c_str());
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  }
  MDNS.begin(HOSTNAME);
  MDNS.addService("http", "tcp", 80);
  configTime(0, 0, "pool.ntp.org", "time.google.com");       // world time; the phone tells him the zone
}

// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
// =================== THE PHONE ===================
static void setMode(uint8_t m) {
  if (cfg.mode != m) { cfg.mode = m; saveCfg(); }
  started = dirty = true;
  holdUntil = 0;
}
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com

void webBegin() {
  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html", PAGE); });
  server.on("/state", HTTP_GET, []() {                       // mode, and where the scrolling message is
    if (!started) started = dirty = true;
    IPAddress ip = WiFi.status() == WL_CONNECTED ? WiFi.localIP() : WiFi.softAPIP();
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    server.send(200, "application/json", String("{\"mode\":") + cfg.mode + ",\"w\":" + cfg.stripW + ",\"x\":" + scrollX +
                ",\"ip\":\"" + ip.toString() + "\",\"name\":\"" + HOSTNAME + "\"}");
  });
  server.on("/fb", HTTP_GET, []() {                          // the saved picture, so the page starts with it
    server.send_P(200, "application/octet-stream", (PGM_P)pic, PIC_BYTES);
  });
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  server.on("/screen", HTTP_GET, []() {                      // what the screen shows right now
    server.send_P(200, "application/octet-stream", (PGM_P)frame, PIC_BYTES);
  });
  server.on("/fb", HTTP_POST, []() {                         // a new picture: 2048 hex letters
    const String& h = server.arg("plain");
    static uint8_t in[PIC_BYTES];
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    if ((int)h.length() != PIC_BYTES * 2 || !fromHex(h, in, PIC_BYTES)) { server.send(400, "text/plain", "Not a picture"); return; }
    if (memcmp(in, pic, PIC_BYTES)) { memcpy(pic, in, PIC_BYTES); unsaved = true; }
    changedAt = millis();
    setMode(M_PIC);
    server.send(200, "text/plain", "");
  });
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  server.on("/info", HTTP_POST, []() {                       // the address on the screen again, for 15 seconds
    drawInfo();
    holdUntil = millis() + 15000;
    if (!holdUntil) holdUntil = 1;
    server.send(200, "text/plain", "");
  });
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  server.on("/scroll", HTTP_POST, []() {                     // w = columns, speed = dots a step; body: 16 hex letters a column
    int w = server.arg("w").toInt();
    const String& h = server.arg("plain");
    if (w < 1 || w > STRIP_MAX || (int)h.length() != w * 16) { server.send(400, "text/plain", "Wrong size"); return; }
    if (!fromHex(h, strip, w * 8)) { server.send(400, "text/plain", "Not a message"); return; }
    cfg.stripW = w;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    cfg.speed = constrain((int)server.arg("speed").toInt(), 1, 6);
    cfg.mode = M_SCROLL;
    scrollX = 0;
    holdUntil = 0;
    saveFile("/strip", strip, w * 8);
    saveCfg();
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    started = true;
    server.send(200, "text/plain", "");
  });
  server.on("/clock", HTTP_POST, []() {                      // t = the phone's time, tz = its minutes ahead of world time
    long t = server.arg("t").toInt();
    if (t > 1600000000) { timeval tv = {(time_t)t, 0}; settimeofday(&tv, nullptr); }
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    if (server.hasArg("tz")) cfg.tzMin = constrain((int)server.arg("tz").toInt(), -720, 840);
    cfg.h12 = server.arg("h12") != "0";
    cfg.mode = M_CLOCK;
    holdUntil = 0;
    saveCfg();
    started = true;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    server.send(200, "text/plain", "");
  });
  server.onNotFound([]() { server.sendHeader("Location", "/"); server.send(302, "text/plain", ""); });
  server.begin();
}

// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
// =================== SETUP / LOOP ===================
void setup() {
  Serial.begin(115200);
#if CONFIG_IDF_TARGET_ESP32C3
  Serial.setTxTimeoutMs(0);                                  // never wait for a PC that is not listening
#endif
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  Wire.begin(PIN_SDA, PIN_SCL);
  delay(100);                                                // the screen needs a moment after power-on
  for (uint8_t addr : {0x3C, 0x3D}) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) { oledAddr = addr; screenOk = display.begin(SSD1306_SWITCHCAPVCC, addr, true, false); break; }
  }
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  if (!screenOk && !display.getBuffer()) display.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false);   // no screen: still a place to draw in
  if (screenOk && OLED_SH1106) oledCmd({0xAD, 0x8B, 0xAF});  // its own way to switch the power for the glass on
  Serial.printf("\nPHONE DRAW  screen=%s\n", screenOk ? "OK" : "missing (check SDA, SCL, VCC, GND)");
  if (screenOk) display.setTextWrap(false);

  note("Getting ready...", "(the first time: 1 min)");       // a new chip makes its file space first
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  filesOk = LittleFS.begin(true);
  if (!filesOk) Serial.println("No file space: nothing is remembered after power off");
  Saved was;
  if (loadFile("/cfg", (uint8_t*)&was, sizeof was)) cfg = was;
  if (!loadFile("/pic", pic, PIC_BYTES)) memset(pic, 0, PIC_BYTES);
  if (cfg.stripW < 1 || cfg.stripW > STRIP_MAX || !loadFile("/strip", strip, cfg.stripW * 8)) {
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    cfg.stripW = 0;
    if (cfg.mode == M_SCROLL) cfg.mode = M_PIC;
  }

  wifiBegin();
  webBegin();
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  drawInfo();
}

void loop() {
  static bool wasHome = WiFi.status() == WL_CONNECTED;
  static uint32_t lastFrame = 0;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  server.handleClient();
  uint32_t now = millis();

  bool home = WiFi.status() == WL_CONNECTED;                 // home WiFi came or went: show the right address
  if (home != wasHome) {
    wasHome = home;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    if (home) { ownWifi = false; Serial.printf("WiFi OK: http://%s\n", WiFi.localIP().toString().c_str()); }
    if (home && !started) drawInfo();
  }

  if (!started && now > INFO_MS) {                           // nobody opened the page: carry on with what was saved
    bool blank = true;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    for (int i = 0; i < PIC_BYTES && blank; i++) blank = !pic[i];
    if (cfg.mode != M_PIC || !blank) started = dirty = true;
  }

  bool hold = holdUntil && (int32_t)(holdUntil - now) > 0;
  if (holdUntil && !hold) { holdUntil = 0; dirty = true; }   // the address was shown long enough
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
  if (started && !hold) {
    if (cfg.mode == M_PIC) {
      if (dirty) { dirty = false; memcpy(display.getBuffer(), pic, PIC_BYTES); present(); }
    } else if (now - lastFrame >= (cfg.mode == M_SCROLL ? 30UL : 250UL)) {
      lastFrame = now;
      if (cfg.mode == M_SCROLL) drawScroll(); else drawClock();
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
      present();
    }
  }

  if (unsaved && now - changedAt > 5000) {                   // remembered 5 seconds after the last stroke
    unsaved = false;
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
    saveFile("/pic", pic, PIC_BYTES);
  }
  delay(1);
}
