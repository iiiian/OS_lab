#pragma once

#include <cstddef>
#include <string>

#include "helper.hpp"

struct InitParam {
  size_t frame_num = 0;
  PageReplacerType page_repl_algo = PageReplacerType::None;
  bool GenOut = false;
  bool GenPageTable = false;
  bool GenFrameTable = false;
  bool GenStatistic = false;
  bool DebugPageTable = false;
  bool DebugAllPageTable = false;
  bool DebugFrameTable = false;
  std::string input_file_path;
  std::string rand_file_path;
};

InitParam parse_cli_args(int argc, char **argv);
