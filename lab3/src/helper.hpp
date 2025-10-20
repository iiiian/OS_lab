#pragma once

#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <vector>

const size_t MAX_FRAMES = 128;
const size_t MAX_VPAGES = 64;
const size_t INST_BUFFER_SIZE = 100;

enum class PageReplacerType {
  FIFO,
  Random,
  Clock,
  NRU,
  Aging,
  WorkingSet,
  None
};

struct Instruction {
  // default none type
  char type = 'n';
  size_t data = 0;
};

// bitfield initialization is a C++20 feature, which is unavailable on linserver
// better assumes these fields are initialized with random value
struct PTE {
  bool present : 1;
  bool referenced : 1;
  bool modified : 1;
  bool write_protected : 1;
  bool paged_out : 1;
  // if used = false, this pte needs initialization
  bool used : 1;
  bool in_vma : 1;
  bool file_mapped : 1;
  unsigned int frame_idx : 7;
};

using PageTable = std::array<PTE, MAX_VPAGES>;

struct FTE {
  bool is_used = false;
  size_t pid = 0;
  size_t vpage_idx = 0;
  PTE* p_pte = nullptr;
  // for aging page replacer, this is the age
  // for working set page replacer, this is the time
  uint32_t age = 0;
};

using FrameTable = std::vector<FTE>;

struct Segment {
  size_t start = 0;
  size_t end = 0;
  bool write_protected = false;
  bool file_mapped = false;
};

using Segments = std::vector<Segment>;

struct PCB {
  Segments segments;
  PageTable page_table;
};

using ProcessTable = std::vector<PCB>;

// try to read a line that's not comment
bool get_valid_line(std::ifstream& stream, std::string& line);

// read a line that's not comment, throw error if fail
void force_get_valid_line(std::ifstream& stream, std::string& line);

std::string page_table2str(const PageTable& page_table);
std::string frame_table2str(const FrameTable& frame_table);
