#pragma once

#include <deque>
#include <fstream>
#include <optional>
#include <string>

#include "helper.hpp"

class RequestReader {
  std::ifstream stream;

 public:
  RequestReader(std::ifstream stream);
  std::optional<BIORequest> get_request();
  std::deque<BIORequest> get_all_requests();
};

bool get_valid_line(std::ifstream &stream, std::string &line);
