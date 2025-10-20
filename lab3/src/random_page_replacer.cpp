#include "random_page_replacer.hpp"

#include <cassert>
#include <fstream>

RandomPageReplacer::RandomPageReplacer(FrameTable* p_frame_table,
                                       const std::string& rand_file_path)
    : total_frame_num(p_frame_table->size()) {
  assert((total_frame_num > 0) && "page replacer needs total frame num > 0");

  std::ifstream rand_file_in(rand_file_path);
  if (!rand_file_in.is_open()) {
    throw std::runtime_error("fail to open random file");
  }

  int temp_int;
  // ignore first line
  rand_file_in >> temp_int;
  while (rand_file_in) {
    rand_file_in >> temp_int;
    if (!rand_file_in.eof()) {
      rand_vec.push_back(temp_int);
    }
  }

  if (rand_vec.empty()) {
    throw std::runtime_error("random vector read from file is empty");
  }
}

void RandomPageReplacer::on_frame_map(size_t frame_idx) {}

size_t RandomPageReplacer::get_victim(size_t inst_idx) {
  size_t victim = static_cast<size_t>(rand_vec[offset]) % total_frame_num;
  offset = (offset + 1 == rand_vec.size()) ? 0 : offset + 1;
  return victim;
}
