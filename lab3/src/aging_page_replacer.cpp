#include "aging_page_replacer.hpp"

#include <cstdint>

size_t AgingPageReplacer::next_hand(size_t current) {
  return (current + 1 == total_frame_num) ? 0 : current + 1;
}

AgingPageReplacer::AgingPageReplacer(FrameTable* p_frame_table)
    : total_frame_num(p_frame_table->size()), p_frame_table(p_frame_table) {};

void AgingPageReplacer::on_frame_map(size_t frame_idx) {
  p_frame_table->at(frame_idx).age = 0;
}

size_t AgingPageReplacer::get_victim(size_t inst_idx) {
  size_t victim = 0;
  uint32_t min_age = 0xFFFFFFFF;
  size_t i = hand;

  do {
    FTE& fte = p_frame_table->at(i);
    fte.age = fte.age >> 1;
    if (fte.p_pte->referenced) {
      fte.age = fte.age | 0x80000000;
      fte.p_pte->referenced = false;
    }

    if (fte.age < min_age) {
      victim = i;
      min_age = fte.age;
    }

    i = next_hand(i);
  } while (i != hand);

  hand = next_hand(victim);
  return victim;
}
