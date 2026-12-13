#include "QMC6309.h"

bool QMC6309::begin() {
  Wire.begin();
  Wire.beginTransmission(QMC6309_ADDRESS);
  if (Wire.write(uint8_t(0x00)) != 1 || Wire.endTransmission(false) != 0 ||
      Wire.requestFrom(QMC6309_ADDRESS, 1) != 1 || Wire.read() != 0x90) {
    return false;
  }
  Wire.beginTransmission(QMC6309_ADDRESS);
  // QST 13-52-22 Rev C, table 15. MODE=01 selects normal mode.
  return Wire.write(QMC6309_CONTROL_1) == 1 && Wire.write(0x21) == 1 &&
         Wire.endTransmission() == 0;
}

bool QMC6309::readData(int16_t &x, int16_t &y, int16_t &z) {
  // Check if data is ready
  Wire.beginTransmission(QMC6309_ADDRESS);
  if (Wire.write(QMC6309_STATUS) != 1 || Wire.endTransmission() != 0 ||
      Wire.requestFrom(QMC6309_ADDRESS, 1) != 1) {
    return false; // I2C transmission error
  }
  const int status = Wire.read();
  if (status < 0 || (status & QMC6309_STATUS_DRDY) == 0 || (status & QMC6309_STATUS_OVFL)) {
    return false; // Data not ready
  }

  // Read data
  Wire.beginTransmission(QMC6309_ADDRESS);
  if (Wire.write(QMC6309_X_LSB) != 1 || Wire.endTransmission() != 0 ||
      Wire.requestFrom(QMC6309_ADDRESS, 6) != 6) {
    return false; // I2C transmission error
  }
  int16_t axes[3];
  for (int axis = 0; axis < 3; ++axis) {
    const int lo = Wire.read();
    const int hi = Wire.read();
    if (lo < 0 || hi < 0) return false;
    axes[axis] = static_cast<int16_t>((uint16_t(hi) << 8) | uint16_t(lo));
  }
  x = axes[0];
  y = axes[1];
  z = axes[2];
  return true;
}
