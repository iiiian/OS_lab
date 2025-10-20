#include "clock_page_replacer.hpp"

#include <cassert>

ClockPageReplacer::ClockPageReplacer(FrameTable* p_frame_table)
    : total_frame_num(p_frame_table->size()), p_frame_table(p_frame_table) {
  assert((total_frame_num > 0) && "page replacer needs total frame num > 0");
}

void ClockPageReplacer::on_frame_map(size_t frame_idx) {}

size_t ClockPageReplacer::get_victim(size_t inst_idx) {
  while (p_frame_table->at(hand).p_pte->referenced) {
    p_frame_table->at(hand).p_pte->referenced = false;
    hand = (hand + 1 == total_frame_num) ? 0 : hand + 1;
  }

  size_t victim = hand;
  hand = (hand + 1 == total_frame_num) ? 0 : hand + 1;
  return victim;
}
