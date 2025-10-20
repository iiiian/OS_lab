#include "helper.hpp"

bool get_valid_line(std::ifstream& stream, std::string& line) {
  // skip comment and empty line
  while (std::getline(stream, line)) {
    if ((!line.empty()) && line[0] != '#') {
      return true;
    }
  }

  return false;
}

void update_head_direction(int target_track, HeadInfo& head_info) {
  if (head_info.track < target_track && head_info.head_positive == false) {
    head_info.head_positive = true;
  }
  if (head_info.track > target_track && head_info.head_positive == true) {
    head_info.head_positive = false;
  }
}
