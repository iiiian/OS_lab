#include "helper.hpp"

#include <sstream>
#include <string>

bool get_valid_line(std::ifstream& stream, std::string& line) {
  // skip comment and empty line
  while (std::getline(stream, line)) {
    if ((!line.empty()) && line[0] != '#') {
      return true;
    }
  }

  return false;
}

void force_get_valid_line(std::ifstream& stream, std::string& line) {
  if (!get_valid_line(stream, line)) {
    throw std::runtime_error("can't get valid line");
  }
}

std::string page_table2str(const PageTable& page_table) {
  std::stringstream ss;
  for (size_t i = 0; i < page_table.size(); ++i) {
    const PTE& pte = page_table[i];

    if (pte.present) {
      ss << " " << i << ":";
      ss << ((pte.referenced) ? 'R' : '-');
      ss << ((pte.modified) ? 'M' : '-');
      ss << ((pte.paged_out) ? 'S' : '-');
    } else {
      ss << ((pte.paged_out) ? " #" : " *");
    }
  }

  return ss.str();
}

std::string frame_table2str(const FrameTable& frame_table) {
  std::stringstream ss;
  for (auto& fte : frame_table) {
    if (fte.is_used) {
      ss << " " << fte.pid << ":" << fte.vpage_idx;
    } else {
      ss << " *";
    }
  }

  return ss.str();
}
