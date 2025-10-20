#include "fifo_scheduler.hpp"

bool FIFOScheduer::is_empty() const { return queue.empty(); }

void FIFOScheduer::add_request(BIORequest request) {
  queue.emplace_back(std::move(request));
}

std::optional<BIORequest> FIFOScheduer::get_request(HeadInfo& head_info) {
  if (queue.empty()) {
    return std::nullopt;
  }

  auto request = queue.front();
  queue.pop_front();
  update_head_direction(request.track, head_info);

  return request;
}
