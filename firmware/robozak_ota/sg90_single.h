#include <Arduino.h>
#include <Wire.h>

// Dedicated isolated bench only. No robot servos attached.
constexpr uint8_t driver = 0x40;

bool used = false;

bool writeReg(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(driver);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool isolated() {
  Wire.beginTransmission(0x41);
  return Wire.endTransmission() == 2;
}

bool prepareDriver() {
  if (!isolated() || !writeReg(0xFD, 0x10)) return false; // ALL_LED_OFF_H
  // Sleep, nominal 50 Hz at 25 MHz, push-pull, wake.
  if (!writeReg(0, 0x10) || !writeReg(0xFE, 121) ||
      !writeReg(1, 4) || !writeReg(0, 0)) return false;
  delay(2);
  return writeReg(6, 0) && writeReg(7, 0);
}

void runOnce(NetworkClient &client, bool sweep, bool fast) {
  if (used) {
    client.println("LOCKED");
    return;
  }
  used = true;
  if (!prepareDriver()) {
    client.println("CHECK BUS - DISCONNECT V+");
    return;
  }
  // Keep the high byte fixed at 1. Only CH0's low byte changes during motion.
  bool ok = writeReg(8, 307 & 255) && writeReg(9, 1);
  if (ok) delay(350);
  for (int cycle = 0; ok && cycle < (fast ? 25 : sweep ? 5 : 1); ++cycle) {
    if (sweep) {
      // 80 small steps over 2.4 or 1.2 s, centre -> +20 -> -20 -> centre.
      for (int i = 1; ok && i <= 80; ++i) {
        int offset = i <= 20 ? i : (i <= 60 ? 40 - i : i - 80);
        ok = client.connected() && writeReg(8, (307 + offset) & 255);
        if (ok) delay(fast ? 15 : 30);
      }
    } else {
      for (int ticks : {317, 307}) {
        ok = writeReg(8, ticks & 255);
        if (!ok) break;
        delay(350);
      }
    }
  }
  if (!writeReg(0xFD, 0x10)) client.println("PWM OFF FAILED - DISCONNECT V+");
  else client.println(ok ? "DONE PWM OFF" : "ABORT PWM OFF");
}
