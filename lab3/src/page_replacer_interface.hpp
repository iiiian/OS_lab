#pragma once

#include <cstdlib>

class PageReplacerInterface {
 public:
  virtual ~PageReplacerInterface() = default;

  virtual void on_frame_map(size_t frame_idx) = 0;
  virtual size_t get_victim(size_t inst_idx) = 0;
};
