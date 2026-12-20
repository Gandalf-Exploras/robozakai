#include <Arduino.h>
#include <WiFi.h>
#include <Preferences.h>
#include <Update.h>
#include <Wire.h>
#include "servo_channels.h"

#ifdef RZ_SG90_SINGLE
#include "sg90_single.h"
constexpr char VERSION[] = "sg90-single-v5";
#else
constexpr char VERSION[] = "bench-3";
#endif
constexpr char SSID[] = "RoboZakBench-9B62";
constexpr uint32_t WINDOW_MS = 180000;
NetworkServer server(38473);
Preferences prefs;
String key;
bool active = false;
uint32_t opened, lastReport;
bool busReady;

void reportDriver(Print &out, uint8_t address) {
  out.printf(" 0x%02X ", address);
  Wire.beginTransmission(address);
  const uint8_t status = Wire.endTransmission();
  if (status != 0) {
    out.print(status == 2 ? "NO_ACK" : "BUS_ERROR");
    return;
  }
  uint8_t values[3];
  const uint8_t regs[] = {0, 1, 0xFE};
  for (int i = 0; i < 3; ++i) {
    Wire.beginTransmission(address);
    Wire.write(regs[i]);
    if (Wire.endTransmission(false) || Wire.requestFrom(address, 1) != 1) {
      out.print("READ_FAILED");
      return;
    }
    values[i] = Wire.read();
  }
  out.printf("MODE1=%02X MODE2=%02X PRE_SCALE=%02X", values[0], values[1], values[2]);
}

void report(Print &out) {
  out.printf("ROBOZAK %s", VERSION);
  if (!busReady) {
    out.println(" I2C_INIT_FAILED");
    return;
  }
  for (uint8_t address : servo::addresses) reportDriver(out, address);
  out.println();
}

void startAP() {
  IPAddress ip(192, 168, 47, 1);
  if (!WiFi.mode(WIFI_AP) || !WiFi.softAPConfig(ip, ip, IPAddress(255,255,255,0)) ||
      !WiFi.softAP(SSID, key.substring(0, 32).c_str(), 6, 0, 1)) {
    WiFi.mode(WIFI_OFF);
    Serial.println("AP_FAILED");
    return;
  }
  server.begin();
  opened = millis();
  active = true;
  Serial.println("AP_READY");
}

// Fixed header: 32-byte token, 4-byte big-endian size, 64 hex SHA-256 digits.
bool receiveExact(NetworkClient &c, uint8_t *dst, size_t count, uint32_t start) {
  uint32_t last = millis();
  while (count) {
    if (millis() - start > 120000 || millis() - last > 5000) return false;
    int n = c.read(dst, count);
    if (n <= 0) {
      if (!c.connected()) return false;
      delay(2);
      continue;
    }
    dst += n;
    count -= n;
    last = millis();
  }
  return true;
}

bool handleClient(NetworkClient &c) {
  uint32_t start = millis();
  uint8_t header[101] = {};
  if (!receiveExact(c, header, 32, start)) return false;
  if (memcmp(header, key.c_str() + 32, 32)) {
    c.println("DENIED");
    return false;
  }
  report(c);
  if (!receiveExact(c, header + 32, 68, start)) return false;
  uint32_t size = 0;
  for (int i = 32; i < 36; ++i) size = (size << 8) | header[i];
#ifdef RZ_SG90_SINGLE
  const bool fast = !strcmp((char *)header + 36, "SG90 SINGLE 0x40 CH0 FAST");
  const bool sweep = fast || !strcmp((char *)header + 36, "SG90 SINGLE 0x40 CH0 FIVE");
  if (!size && busReady && (sweep || !strcmp((char *)header + 36, "SG90 SINGLE 0x40 CH0 ONCE"))) {
    runOnce(c, sweep, fast);
    return false;
  }
#endif
  if (!size) return false;
  if (size > ESP.getFreeSketchSpace() || !Update.begin(size, U_FLASH)) return false;
  if (!Update.setSHA256((char *)header + 36)) {
    Update.abort();
    return false;
  }
  c.println("READY");
  static uint8_t data[4096];
  while (size) {
    size_t n = min(size_t(size), sizeof(data));
    if (!receiveExact(c, data, n, start) || Update.write(data, n) != n) {
      Update.abort();
      return false;
    }
    size -= n;
  }
  if (!Update.end()) {
    c.println("REJECTED");
    return false;
  }
  c.println("OK");
  return true;
}

void setup() {
  Serial.begin(115200);
  WiFi.persistent(false);
  busReady = Wire.begin(21, 22, 100000);
#ifdef RZ_SG90_SINGLE
  if (busReady) writeReg(0xFD, 0x10);
#endif
  if (!prefs.begin("rz-ota", false)) return;
  key = prefs.getString("key", "");
  if (key.length() == 64) startAP();
}

void loop() {
  if (key.isEmpty() && Serial.available()) {
    String line = Serial.readStringUntil('\n');
    if (line.startsWith("PAIR ") && line.length() == 69 &&
        strspn(line.c_str()+5, "0123456789abcdef") == 64 &&
        prefs.putString("key", line.substring(5))) {
      key = line.substring(5);
      startAP();
    }
  }
#ifndef RZ_SG90_SINGLE
  if (active && millis() - opened >= WINDOW_MS) {
    server.end();
    WiFi.mode(WIFI_OFF);
    active = false;
    Serial.println("AP_CLOSED");
  }
#endif
  if (active) {
    NetworkClient client = server.accept();
    if (client) {
      bool reboot = handleClient(client);
      if (reboot) delay(300);
      client.stop();
      if (reboot) ESP.restart();
    }
  }
  if (millis() - lastReport >= 2000) {
    lastReport = millis();
    report(Serial);
  }
  delay(10);
}
