#include "clook_scheduler.hpp"

#include <cassert>

bool CLookScheduler::is_empty() const { return queue.empty(); }

void CLookScheduler::add_request(BIORequest request) {
  auto pos = queue.end();
  // make sure the queue is sorted
  for (auto it = queue.begin(); it != queue.end(); it++) {
    if (it->track > request.track) {
      pos = it;
      break;
    }

    if (it->track == request.track && it->idx > request.idx) {
      pos = it;
      break;
    }
  }

  queue.emplace(pos, std::move(request));
}

std::optional<BIORequest> CLookScheduler::get_request(HeadInfo& head_info) {
  if (queue.empty()) {
    return std::nullopt;
  }

  head_info.head_positive = true;

  auto pos = queue.end();
  for (auto it = queue.begin(); it != queue.end(); it++) {
    if (it->track >= head_info.track) {
      pos = it;
      break;
    }
  }

  // reach end, return
  if (pos == queue.end()) {
    BIORequest request = queue.front();
    queue.pop_front();
    head_info.head_positive = false;
    return request;
  }

  BIORequest request = *pos;
  queue.erase(pos);
  return request;
}
