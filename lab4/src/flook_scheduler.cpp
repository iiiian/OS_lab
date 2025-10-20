
#include "flook_scheduler.hpp"

bool FLookScheduler::is_empty() const {
  return queue.empty() && add_queue.empty();
}

void FLookScheduler::add_request(BIORequest request) {
  auto pos = add_queue.end();
  // make sure the queue is sorted
  for (auto it = add_queue.begin(); it != add_queue.end(); it++) {
    if (it->track > request.track) {
      pos = it;
      break;
    }

    if (it->track == request.track && it->idx > request.idx) {
      pos = it;
      break;
    }
  }

  add_queue.emplace(pos, std::move(request));
}

BIORequest FLookScheduler::schedule_postive(HeadInfo& head_info) {
  auto pos = queue.end();
  for (auto it = queue.begin(); it != queue.end(); it++) {
    if (it->track >= head_info.track) {
      pos = it;
      break;
    }
  }

  // reach end, return
  if (pos == queue.end()) {
    pos--;
    // check if there are multiple pending requests with the same track
    // if so, choose the one with the smallest index
    int target_track = pos->track;
    while (pos != queue.begin() && (pos - 1)->track == target_track) {
      pos--;
    }

    BIORequest request = *pos;
    queue.erase(pos);
    head_info.head_positive = false;
    return request;
  }

  BIORequest request = *pos;
  queue.erase(pos);
  return request;
}

BIORequest FLookScheduler::schedule_negative(HeadInfo& head_info) {
  auto pos = queue.rend();
  for (auto it = queue.rbegin(); it != queue.rend(); it++) {
    if (it->track <= head_info.track) {
      pos = it;
      break;
    }
  }

  // reach end, return
  if (pos == queue.rend()) {
    BIORequest request = queue.front();
    queue.pop_front();
    head_info.head_positive = true;
    return request;
  }

  // check if there are multiple pending requests with the same track
  // if so, choose the one with the smallest index
  int target_track = pos->track;
  while ((pos + 1) != queue.rend() && (pos + 1)->track == target_track) {
    pos++;
  }

  BIORequest request = *pos;
  // to convert reverse iterator back to normal iterator
  // the reverse iterator needs to + 1
  queue.erase((pos + 1).base());
  return request;
}

std::optional<BIORequest> FLookScheduler::get_request(HeadInfo& head_info) {
  if (queue.empty() && add_queue.empty()) {
    return std::nullopt;
  }

  // active queue empty, swap with add queue
  if (queue.empty()) {
    std::swap(queue, add_queue);
    head_info.head_positive = true;
  }

  if (head_info.head_positive) {
    return schedule_postive(head_info);
  } else {
    return schedule_negative(head_info);
  }
}
