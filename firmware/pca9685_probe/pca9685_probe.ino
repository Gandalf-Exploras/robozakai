#include <Wire.h>

// One board, address straps open. Leave servo power and servos disconnected.
constexpr uint8_t address = 0x40;

bool readRegister(uint8_t reg, uint8_t &value) {
  Wire.beginTransmission(address);
  Wire.write(reg);  // Select the register without writing any register data.
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(address, 1) != 1) {
    return false;
  }
  value = Wire.read();
  return true;
}

void setup() {
  Serial.begin(115200);
  if (!Wire.begin(21, 22, 100000)) {
    while (true) {
      Serial.println("I2C_INIT_FAILED");
      delay(2000);
    }
  }
}

void loop() {
  uint8_t mode1, mode2, prescale;
  if (readRegister(0x00, mode1) && readRegister(0x01, mode2) &&
      readRegister(0xFE, prescale)) {
    Serial.printf("0x40 MODE1=%02X MODE2=%02X PRE_SCALE=%02X\n",
                  mode1, mode2, prescale);
  } else {
    Serial.println("0x40 READ_FAILED");
  }
  delay(2000);
}
