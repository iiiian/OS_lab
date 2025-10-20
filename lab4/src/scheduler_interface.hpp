#pragma once

#include <optional>

#include "helper.hpp"

class SchedulerInterface {
 public:
  virtual ~SchedulerInterface() = default;

  virtual bool is_empty() const = 0;
  virtual void add_request(BIORequest request) = 0;
  virtual std::optional<BIORequest> get_request(HeadInfo& head_info) = 0;
};
