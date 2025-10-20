#include "fifo_page_replacer.hpp"

#include <cassert>

FIFOPageReplacer::FIFOPageReplacer(FrameTable* p_frame_table)
    : total_frame_num(p_frame_table->size()), p_frame_table(p_frame_table) {
  assert((total_frame_num > 0) && "page replacer needs total frame num > 0");
}

void FIFOPageReplacer::on_frame_map(size_t frame_idx) {}

size_t FIFOPageReplacer::get_victim(size_t inst_idx) {
  size_t victim = hand;
  if (hand == total_frame_num - 1) {
    hand = 0;
  } else {
    hand++;
  }

  return victim;
}
