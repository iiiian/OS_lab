#pragma once

#include <fstream>

#include "helper.hpp"

class InstReader {
  std::ifstream stream;

 public:
  InstReader(std::ifstream stream);
  size_t get_instruction(std::vector<Instruction>& inst_buffer);
};
