#pragma once

#include <string>

#include "helper.hpp"

struct InitParam {
  SchedulerType scheduler_type = SchedulerType::FIFO;
  std::string input_file_path;
  bool verbose = false;
  bool debug_queue = false;
  bool debug_flook = false;
};

InitParam parse_cli_args(int argc, char **argv);
