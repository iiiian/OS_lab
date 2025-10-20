#pragma once

#include <string>
#include <vector>

#include "helper.hpp"
#include "page_replacer_interface.hpp"

class RandomPageReplacer : public PageReplacerInterface {
  size_t total_frame_num = 0;
  size_t offset = 0;
  std::vector<int> rand_vec;

 public:
  RandomPageReplacer(FrameTable* p_frame_table,
                     const std::string& rand_file_path);

  void on_frame_map(size_t frame_idx) override;
  size_t get_victim(size_t inst_idx) override;
};
