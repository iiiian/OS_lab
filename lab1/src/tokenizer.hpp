#pragma once

#include <fstream>
#include <string>

#include "helper.hpp"

class Tokenizer {
  std::ifstream stream;
  size_t buf_size = 128;
  std::string buf;
  char end_char = ' ';
  // both line num and line offset start from 1
  size_t line_num = 1;
  long long int line_offset = 0;
  long long int end_line_offset = 0;

  bool is_strtok(const std::string &tok) const;
  bool is_inttok(const std::string &tok) const;

 public:
  Tokenizer(std::ifstream stream);

  void reset();
  Token get_token();
};