#pragma once

#include <deque>

#include "helper.hpp"
#include "scheduler_interface.hpp"

class CLookScheduler : public SchedulerInterface {
  std::deque<BIORequest> queue;

 public:
  bool is_empty() const override;
  void add_request(BIORequest request) override;
  std::optional<BIORequest> get_request(HeadInfo& head_info) override;
};
