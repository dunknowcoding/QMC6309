#include "QMC6309.h"
FakeWire Wire;

int main() {
  QMC6309 sensor;
  Wire.data = {0xff};
  assert(!sensor.begin());
  Wire = FakeWire{};
  Wire.data = {0x90};
  Wire.writeBudget = 2;
  assert(!sensor.begin());
  Wire = FakeWire{};
  Wire.data = {0x90};
  assert(sensor.begin());
  assert((Wire.writes == std::vector<uint8_t>{0, 0x0a, 0x21}));

  int16_t x = 1, y = 2, z = 3;
  for (auto frame : std::vector<std::deque<int>>{
           {0}, {3, 1, 2, 3, 4, 5, 6}, {1, 1, 2, 3, 4, 5},
           {1, 1, 2, 3, 4, 5, -1}}) {
    Wire.data = frame;
    assert(!sensor.readData(x, y, z));
    assert(x == 1 && y == 2 && z == 3);
  }
  Wire.data = {1, 0x34, 0x12, 0xfe, 0xff, 0, 0};
  Wire.writeBudget = 1;
  assert(!sensor.readData(x, y, z));
  assert(x == 1 && y == 2 && z == 3);
  Wire = FakeWire{};
  Wire.data = {1, 0x34, 0x12, 0xfe, 0xff, 0, 0};
  assert(sensor.readData(x, y, z));
  assert(x == 0x1234 && y == -2 && z == 0);
  assert((Wire.writes == std::vector<uint8_t>{9, 1}));
}
