#pragma once

#include <cstdlib>
#include <fstream>
#include <string>

enum class SchedulerType { FIFO, SSTF, LOOK, CLOOK, FLOOK };

struct BIORequest {
  int idx = 0;
  // arrival time
  int time = 0;
  int track = 0;
  // start time
  int start = 0;
  // end time
  int end = 0;
};

struct HeadInfo {
  int track = 0;
  bool head_positive = true;
};

// get non empty, non comment line
bool get_valid_line(std::ifstream& stream, std::string& line);

// update head direction based on the next request
void update_head_direction(int target_track, HeadInfo& head_info);
