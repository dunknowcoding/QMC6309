#include <QMC6309.h>
QMC6309 sensor;
bool ready;
void setup() {
  Serial.begin(115200);
  ready = sensor.begin();
  if (!ready) Serial.println(F("QMC6309 ID mismatch or missing at address 0x7C"));
}
void loop() {
  int16_t x, y, z;
  if (ready && sensor.readData(x, y, z)) {
    Serial.print(x); Serial.print(',');
    Serial.print(y); Serial.print(',');
    Serial.println(z);
  }
  delay(50);
}
