#pragma once
#include <cassert>
#include <cstdint>
#include <deque>
#include <vector>

struct FakeWire {
  std::deque<int> data;
  std::vector<uint8_t> writes;
  int writeBudget = 100;
  void begin() {}
  void beginTransmission(int addr) { assert(addr == 0x7c); }
  int write(uint8_t b) {
    if (writeBudget-- <= 0) return 0;
    writes.push_back(b);
    return 1;
  }
  int endTransmission(bool = true) { return 0; }
  int requestFrom(int addr, int n) {
    assert(addr == 0x7c);
    return int(data.size()) < n ? int(data.size()) : n;
  }
  int read() {
    if (data.empty()) return -1;
    int b = data.front();
    data.pop_front();
    return b;
  }
};
extern FakeWire Wire;
