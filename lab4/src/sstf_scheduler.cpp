#include "sstf_scheduler.hpp"

bool SSTFScheduler::is_empty() const { return queue.empty(); }

void SSTFScheduler::add_request(BIORequest request) {
  queue.emplace_back(std::move(request));
}

std::optional<BIORequest> SSTFScheduler::get_request(HeadInfo& head_info) {
  if (queue.empty()) {
    return std::nullopt;
  }

  auto min_it = queue.begin();
  int min_dist = abs(min_it->track - head_info.track);
  for (auto it = queue.begin() + 1; it != queue.end(); it++) {
    int dist = abs(it->track - head_info.track);
    if (dist > min_dist) {
      continue;
    }

    // if seek distance is the same,
    // first come first serve
    if (dist == min_dist && it->idx > min_it->idx) {
      continue;
    }

    min_dist = dist;
    min_it = it;
  }

  BIORequest request = *min_it;
  queue.erase(min_it);
  update_head_direction(request.track, head_info);

  return request;
}
