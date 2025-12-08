#include "QMC6309.h"

bool QMC6309::begin() {
  Wire.begin();
  Wire.beginTransmission(QMC6309_ADDRESS);
  Wire.write(QMC6309_CONTROL_1);
  Wire.write(0x63); // Set mode to continuous, OSR1=8, OSR2=8
  return (Wire.endTransmission() == 0); // Return true if transmission was successful
}

bool QMC6309::readData(int16_t &x, int16_t &y, int16_t &z) {
  // Check if data is ready
  Wire.beginTransmission(QMC6309_ADDRESS);
  Wire.write(QMC6309_STATUS);
  if (Wire.endTransmission() != 0 || Wire.requestFrom(QMC6309_ADDRESS, 1) != 1) {
    return false; // I2C transmission error
  }
  if ((Wire.read() & QMC6309_STATUS_DRDY) == 0) {
    return false; // Data not ready
  }

  // Read data
  Wire.beginTransmission(QMC6309_ADDRESS);
  Wire.write(QMC6309_X_LSB);
  if (Wire.endTransmission() != 0 || Wire.requestFrom(QMC6309_ADDRESS, 6) != 6) {
    return false; // I2C transmission error
  }
  x = Wire.read() | Wire.read() << 8;
  y = Wire.read() | Wire.read() << 8;
  z = Wire.read() | Wire.read() << 8;

  // Check if data is within expected range
  if (x < -32768 || x > 32767 || y < -32768 || y > 32767 || z < -32768 || z > 32767) {
    return false; // Data out of range
  }

  return true; // Data read successfully
}
