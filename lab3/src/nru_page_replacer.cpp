#include "nru_page_replacer.hpp"

#include <cassert>

size_t NRUPageReplacer::next_hand(size_t current) {
  return (current + 1 == total_frame_num) ? 0 : current + 1;
}

int NRUPageReplacer::get_class_num(const PTE& pte) {
  if (pte.referenced) {
    if (pte.modified) {
      return 3;
    } else {
      return 2;
    }
  } else {
    if (pte.modified) {
      return 1;
    } else {
      return 0;
    }
  }
}

bool NRUPageReplacer::update_min_class_num(const PTE& pte, int& min_class_num) {
  if (min_class_num == 0) {
    return false;
  }

  int class_num = get_class_num(pte);
  if (class_num < min_class_num) {
    min_class_num = class_num;
    return true;
  }
  return false;
}

NRUPageReplacer::NRUPageReplacer(FrameTable* p_frame_table)
    : total_frame_num(p_frame_table->size()), p_frame_table(p_frame_table) {
  assert((total_frame_num > 0) && "page replacer needs total frame num > 0");
}

void NRUPageReplacer::on_frame_map(size_t frame_idx) {}

size_t NRUPageReplacer::get_victim(size_t inst_idx) {
  // if last_reset_idx == 0, it means there are no reset at all
  // hence count from inst_idx = -1
  bool reset = (last_reset_idx == 0) ? (inst_idx - last_reset_idx >= 47)
                                     : (inst_idx - last_reset_idx >= 48);
  if (reset) {
    last_reset_idx = inst_idx;
  }

  int min_class_num = 4;
  size_t victim = 0;
  size_t i = hand;

  do {
    PTE& pte = *(p_frame_table->at(i).p_pte);

    if (update_min_class_num(pte, min_class_num)) {
      victim = i;
    }

    if (min_class_num == 0 && (!reset)) {
      break;
    }

    if (reset) {
      pte.referenced = false;
    }

    i = next_hand(i);
  } while (i != hand);

  hand = next_hand(victim);
  return victim;
}
