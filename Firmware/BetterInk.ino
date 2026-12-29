// BetterInk - shows the current time, nothing else.
// ESP32-S3FH4R2 + Sharp LS013B7DH06 (128x128 colour memory LCD)

#include <Arduino.h>
#include <SPI.h>
#include <WiFi.h>
#include <time.h>
#include "driver/gpio.h"
#include "esp_sleep.h"
#include "esp_sntp.h"
#include "esp_private/esp_clk.h"
#include "soc/rtc.h"

// ---------- Settings ----------
const char *WIFI_SSID = "YOUR_WIFI_NAME";
const char *WIFI_PASS = "YOUR_WIFI_PASSWORD";
const char *TIMEZONE  = "PST8PDT,M3.2.0,M11.1.0";  // US Pacific, automatic DST
const bool  USE_24_HOUR = false;
const bool  FLIP_SCREEN = false;                   // true if the time is upside down

// ---------- Pins (from the Watch schematic) ----------
const int PIN_SCK      = 47;
const int PIN_MOSI     = 48;
const int PIN_LCD_CS   = 38;  // active HIGH
const int PIN_LORA_NSS = 34;  // LoRa shares the LCD's SPI bus
const int PIN_VIB      = 17;
const int PIN_USB_DET  = 21;
const int PIN_GPS_RX   = 44;  // from GPS TXD
const int PIN_GPS_TX   = 43;  // to GPS RXD
const int PIN_GPS_INT  = 5;

// ---------- Display ----------
const int W = 128, H = 128;
const int LINE_BYTES = W * 3 / 8;            // 3 bits per pixel (R, G, B)
const uint8_t CMD_WRITE = 0x80;              // M0
const uint8_t BIT_VCOM  = 0x40;              // M1
const uint8_t CMD_CLEAR = 0x20;              // M2
const SPISettings LCD_SPI(1000000, MSBFIRST, SPI_MODE0);

uint8_t fb[H][LINE_BYTES];                   // 1 = white, 0 = black
bool vcom = false;

uint8_t reverseBits(uint8_t b) {
  uint8_t r = 0;
  for (int i = 0; i < 8; i++) if (b & (1 << i)) r |= 0x80 >> i;
  return r;
}

uint8_t nextVcom() {
  vcom = !vcom;
  return vcom ? BIT_VCOM : 0;
}

void lcdBegin() {
  SPI.beginTransaction(LCD_SPI);
  digitalWrite(PIN_LCD_CS, HIGH);
  delayMicroseconds(6);
}

void lcdEnd() {
  delayMicroseconds(3);
  digitalWrite(PIN_LCD_CS, LOW);
  delayMicroseconds(3);
  SPI.endTransaction();
}

// A two-byte command. With cmd = 0 it only flips VCOM, which the panel
// needs continuously so that no DC bias builds up in the liquid crystal.
void lcdCommand(uint8_t cmd) {
  lcdBegin();
  SPI.transfer(cmd | nextVcom());
  SPI.transfer(0);
  lcdEnd();
}

void lcdShow() {
  lcdBegin();
  for (int y = 0; y < H; y++) {
    SPI.transfer(y == 0 ? (CMD_WRITE | nextVcom()) : 0);
    SPI.transfer(reverseBits(y + 1));        // line address, LSB first
    SPI.writeBytes(fb[y], LINE_BYTES);
  }
  SPI.transfer(0);                           // 16 trailing clocks
  SPI.transfer(0);
  lcdEnd();
}

void blackPixel(int x, int y) {
  if (x < 0 || x >= W || y < 0 || y >= H) return;
  if (FLIP_SCREEN) { x = W - 1 - x; y = H - 1 - y; }
  for (int bit = x * 3; bit < x * 3 + 3; bit++)
    fb[y][bit / 8] &= ~(0x80 >> (bit % 8));
}

// ---------- Digits ----------
const int DIGIT_W = 25, DIGIT_H = 52, STROKE = 6;

// A bar with pointed ends, from (x, y), len long and STROKE thick
void bar(int x, int y, int len, bool vertical) {
  for (int t = 0; t < STROKE; t++) {
    int inset = max(STROKE / 2 - 1 - t, t - STROKE / 2);
    for (int i = inset; i < len - inset; i++)
      vertical ? blackPixel(x + t, y + i) : blackPixel(x + i, y + t);
  }
}

void drawDigit(int x, int y, int d) {        // d = 0..9, or -1 for a dash
  //                         gfedcba
  static const uint8_t SEG[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66,
                                0x6D, 0x7D, 0x07, 0x7F, 0x6F};
  uint8_t s = d < 0 ? 0x40 : SEG[d];
  int half = (DIGIT_H - STROKE) / 2;
  int hx = x + STROKE / 2, hl = DIGIT_W - STROKE;
  int vy = y + STROKE / 2, vl = half;
  int right = x + DIGIT_W - STROKE;
  if (s & 0x01) bar(hx, y, hl, false);
  if (s & 0x02) bar(right, vy, vl, true);
  if (s & 0x04) bar(right, vy + half, vl, true);
  if (s & 0x08) bar(hx, y + 2 * half, hl, false);
  if (s & 0x10) bar(x, vy + half, vl, true);
  if (s & 0x20) bar(x, vy, vl, true);
  if (s & 0x40) bar(hx, y + half, hl, false);
}

void drawTime(int hour, int minute) {        // hour = -1 draws --:--
  memset(fb, 0xFF, sizeof(fb));
  const int GAP = 4, COLON = 6;
  bool dashes = hour < 0;
  bool twoDigits = dashes || USE_24_HOUR || hour >= 10;

  int width = (twoDigits ? 4 : 3) * DIGIT_W + COLON + (twoDigits ? 4 : 3) * GAP;
  // A leading 1 only uses the right edge of its cell, so shift to stay centred
  int spare = (!dashes && hour / 10 == 1) ? DIGIT_W - STROKE : 0;
  int x = (W - width - spare) / 2, y = (H - DIGIT_H) / 2;

  if (twoDigits) {
    drawDigit(x, y, dashes ? -1 : hour / 10);
    x += DIGIT_W + GAP;
  }
  drawDigit(x, y, dashes ? -1 : hour % 10);
  x += DIGIT_W + GAP;
  for (int i = 0; i < COLON; i++)
    for (int j = 0; j < COLON; j++) {
      blackPixel(x + i, y + 15 + j);
      blackPixel(x + i, y + DIGIT_H - 15 - COLON + j);
    }
  x += COLON + GAP;
  drawDigit(x, y, dashes ? -1 : minute / 10);
  x += DIGIT_W + GAP;
  drawDigit(x, y, dashes ? -1 : minute % 10);
  lcdShow();
}

// ---------- Time ----------
const uint32_t RESYNC_SECONDS = 24 * 3600;
const uint32_t RETRY_SECONDS  = 10 * 60;

volatile bool ntpDone = false;
bool   timeValid = false;
time_t nextSync  = 0;

void onNtp(struct timeval *) { ntpDone = true; }

bool waitFor(bool (*done)(), uint32_t ms) {  // keeps VCOM alive while waiting
  uint32_t start = millis();
  while (!done()) {
    if (millis() - start > ms) return false;
    lcdCommand(0);
    delay(250);
  }
  return true;
}

void syncTime() {
  ntpDone = false;
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  if (waitFor([] { return WiFi.status() == WL_CONNECTED; }, 15000)) {
    sntp_set_time_sync_notification_cb(onNtp);
    configTzTime(TIMEZONE, "pool.ntp.org", "time.google.com");
    waitFor([] { return (bool)ntpDone; }, 15000);
    esp_sntp_stop();
  }
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  if (ntpDone) timeValid = true;
  nextSync = time(nullptr) + (ntpDone ? RESYNC_SECONDS : RETRY_SECONDS);
}

// Keep time from the 32.768 kHz crystal instead of the internal RC oscillator.
void useCrystal() {
  rtc_clk_32k_enable(true);
  for (int i = 0; i < 10; i++) {
    delay(200);
    uint32_t cal = rtc_clk_cal(RTC_CAL_32K_XTAL, 1024);
    if (cal) {
      rtc_clk_slow_src_set(SOC_RTC_SLOW_CLK_SRC_XTAL32K);
      delay(1);
      esp_clk_slowclk_cal_set(cal);
      return;
    }
  }
  rtc_clk_32k_enable(false);                 // not running: stay on the RC clock
}

// ---------- Put unused parts to sleep ----------
void sleepLora() {
  SPI.beginTransaction(LCD_SPI);
  digitalWrite(PIN_LORA_NSS, LOW);
  delayMicroseconds(200);
  SPI.transfer(0x84);                        // SX1262 SetSleep, cold start
  SPI.transfer(0x00);
  digitalWrite(PIN_LORA_NSS, HIGH);
  SPI.endTransaction();
}

void sleepGps() {                            // UBX-RXM-PMREQ: backup until EXTINT
  uint8_t m[] = {0xB5, 0x62, 0x02, 0x41, 16, 0,
                 0, 0, 0, 0,   0, 0, 0, 0,   0x06, 0, 0, 0,   0x20, 0, 0, 0,
                 0, 0};
  uint8_t a = 0, b = 0;
  for (size_t i = 2; i < sizeof(m) - 2; i++) { a += m[i]; b += a; }
  m[sizeof(m) - 2] = a;
  m[sizeof(m) - 1] = b;
  Serial1.begin(9600, SERIAL_8N1, PIN_GPS_RX, PIN_GPS_TX);
  delay(50);
  Serial1.write(m, sizeof(m));
  Serial1.flush();
  Serial1.end();
}

// ---------- Main ----------
void setup() {
  setCpuFrequencyMhz(80);

  const int lows[] = {PIN_LCD_CS, PIN_VIB, PIN_GPS_INT};
  for (int p : lows) { digitalWrite(p, LOW); pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(PIN_LORA_NSS, OUTPUT);
  digitalWrite(PIN_LORA_NSS, HIGH);
  pinMode(PIN_USB_DET, INPUT);

  SPI.begin(PIN_SCK, -1, PIN_MOSI, -1);
  delay(20);                                 // let the 5 V boost settle
  lcdCommand(CMD_CLEAR);
  drawTime(-1, 0);

  // Hold these pins steady during light sleep
  const int held[] = {PIN_SCK, PIN_MOSI, PIN_LCD_CS, PIN_LORA_NSS, PIN_VIB, PIN_GPS_INT};
  for (int p : held) gpio_sleep_sel_dis((gpio_num_t)p);

  useCrystal();
  sleepLora();
  sleepGps();

  setenv("TZ", TIMEZONE, 1);
  tzset();
  syncTime();
}

void loop() {
  static int shownMinute = -1;

  time_t now = time(nullptr);
  if (now >= nextSync) {
    syncTime();
    now = time(nullptr);
  }

  struct tm t;
  localtime_r(&now, &t);
  int minuteOfDay = t.tm_hour * 60 + t.tm_min;
  if (timeValid && minuteOfDay != shownMinute) {
    int h = t.tm_hour;
    if (!USE_24_HOUR) h = (h + 11) % 12 + 1;
    drawTime(h, t.tm_min);
    shownMinute = minuteOfDay;
  } else {
    lcdCommand(0);
  }

  // Light sleep on battery; stay awake on USB so the port keeps working.
  if (digitalRead(PIN_USB_DET)) {
    delay(500);
  } else {
    esp_sleep_enable_timer_wakeup(500000);
    esp_light_sleep_start();
  }
}
