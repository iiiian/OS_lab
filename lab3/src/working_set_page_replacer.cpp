#include "working_set_page_replacer.hpp"

#include <cassert>
#include <cstdint>

size_t WorkingSetPageReplacer::next_hand(size_t current) {
  return (current + 1 == total_frame_num) ? 0 : current + 1;
}

WorkingSetPageReplacer::WorkingSetPageReplacer(FrameTable* p_frame_table)
    : total_frame_num(p_frame_table->size()), p_frame_table(p_frame_table) {
  assert((total_frame_num > 0) && "page replacer needs total frame num > 0");
};

void WorkingSetPageReplacer::on_frame_map(size_t frame_idx) {}

size_t WorkingSetPageReplacer::get_victim(size_t inst_idx) {
  size_t victim = 0;
  uint32_t min_time = static_cast<uint32_t>(inst_idx) + 1;
  size_t i = hand;

  do {
    FTE& fte = p_frame_table->at(i);
    if (inst_idx - fte.age >= 50 && (!fte.p_pte->referenced)) {
      victim = i;
      break;
    }

    if (fte.p_pte->referenced) {
      fte.p_pte->referenced = false;
      fte.age = static_cast<uint32_t>(inst_idx);
    }

    if (fte.age < min_time) {
      min_time = fte.age;
      victim = i;
    }

    i = next_hand(i);
  } while (i != hand);

  hand = next_hand(victim);
  return victim;
}
