#pragma once

#include "helper.hpp"
#include "page_replacer_interface.hpp"

class FIFOPageReplacer : public PageReplacerInterface {
  size_t hand = 0;
  size_t total_frame_num = 0;
  FrameTable* p_frame_table = nullptr;

 public:
  FIFOPageReplacer(FrameTable* p_frame_table);

  void on_frame_map(size_t frame_idx) override;
  size_t get_victim(size_t inst_idx) override;
};
