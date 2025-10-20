#pragma once

#include <deque>

#include "helper.hpp"
#include "scheduler_interface.hpp"

class LookScheduler : public SchedulerInterface {
  std::deque<BIORequest> queue;
  BIORequest schedule_postive(HeadInfo& head_info);
  BIORequest schedule_negative(HeadInfo& head_info);

 public:
  bool is_empty() const override;
  void add_request(BIORequest request) override;
  std::optional<BIORequest> get_request(HeadInfo& head_info) override;
};
