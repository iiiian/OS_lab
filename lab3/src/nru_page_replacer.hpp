#pragma once

#include "helper.hpp"
#include "page_replacer_interface.hpp"

class NRUPageReplacer : public PageReplacerInterface {
  size_t hand = 0;
  size_t total_frame_num = 0;
  size_t last_reset_idx = 0;
  FrameTable* p_frame_table = nullptr;

  size_t next_hand(size_t current);
  int get_class_num(const PTE& pte);
  // try to update min class num
  // return true if success
  bool update_min_class_num(const PTE& pte, int& min_class_num);

 public:
  NRUPageReplacer(FrameTable* p_frame_table);

  void on_frame_map(size_t frame_idx) override;
  size_t get_victim(size_t inst_idx) override;
};
