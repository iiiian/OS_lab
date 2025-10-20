#include "instruction_reader.hpp"

#include <cstdio>
#include <string>

#include "helper.hpp"

InstReader::InstReader(std::ifstream stream) {
  this->stream = std::move(stream);
}

size_t InstReader::get_instruction(std::vector<Instruction>& inst_buffer) {
  static std::string line;
  size_t inst_counter = 0;

  for (auto& inst : inst_buffer) {
    if (!get_valid_line(stream, line)) {
      break;
    }
    sscanf(line.c_str(), "%c %zu", &inst.type, &inst.data);
    inst_counter++;
  }

  return inst_counter;
}
