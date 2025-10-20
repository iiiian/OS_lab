#include "bitmap.hpp"

#include <bitset>
#include <cassert>
#include <iostream>

long long BitMap::set_bit_true(unsigned long bits, size_t idx) {
  assert((idx < block_size) &&
         "idx exceed the size of long long, can't set bit");
  return bits | (((long long)1) << idx);
}

long long BitMap::set_bit_false(unsigned long bits, size_t idx) {
  assert((idx < block_size) &&
         "idx exceed the size of long long, can't set bit");
  return bits & ~(((long long)1) << idx);
}

void BitMap::reset_and_resize(size_t size) {
  bit_blocks.clear();
  size_t min_block = size / block_size + 1;
  bit_blocks.resize(min_block, 0);
  map_size = min_block * block_size;
}

void BitMap::set_bit(size_t idx, bool value) {
  size_t block_idx = idx / block_size;
  size_t bit_idx = idx % block_size;

  if (value) {
    bit_blocks[block_idx] = set_bit_true(bit_blocks[block_idx], bit_idx);
  } else {
    bit_blocks[block_idx] = set_bit_false(bit_blocks[block_idx], bit_idx);
  }
}

void BitMap::set_bit_backward(size_t idx, bool value) {
  idx = map_size - idx - 1;
  size_t block_idx = idx / block_size;
  size_t bit_idx = idx % block_size;

  if (value) {
    bit_blocks[block_idx] = set_bit_true(bit_blocks[block_idx], bit_idx);
  } else {
    bit_blocks[block_idx] = set_bit_false(bit_blocks[block_idx], bit_idx);
  }
}

std::optional<size_t> BitMap::fft() {
  int bit_idx = 0;
  for (size_t block_idx = 0; block_idx < bit_blocks.size(); block_idx++) {
    bit_idx = __builtin_ffsll(bit_blocks[block_idx]);
    if (bit_idx != 0) {
      return block_idx * block_size + bit_idx - 1;
    }
  }

  return std::nullopt;
}

void BitMap::print() {
  std::cout << "BitMap: ";
  for (auto block : bit_blocks) {
    std::cout << std::bitset<block_size>(block);
  }
  std::cout << "\n";
}
