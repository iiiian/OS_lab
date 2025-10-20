#pragma once

#include <optional>
#include <vector>

class BitMap {
  static constexpr size_t block_size = sizeof(long long);
  std::vector<long long> bit_blocks;
  size_t map_size = 0;

  inline long long set_bit_true(unsigned long bits, size_t idx);
  inline long long set_bit_false(unsigned long bits, size_t idx);

 public:
  // resize the bitmap and reset all value to false
  void reset_and_resize(size_t size);
  void set_bit(size_t idx, bool value);
  // count idx from the back
  void set_bit_backward(size_t idx, bool value);
  // return index of first true
  std::optional<size_t> fft();
  void print();
};
