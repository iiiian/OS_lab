#pragma once

#include <optional>
#include <queue>
#include <vector>

#include "helper.hpp"

// the discrete event simulator
class EventSimulator {
  std::priority_queue<Event, std::vector<Event>, CompEvent> events;

 public:
  std::optional<Event> get_event();
  // get the next event time
  std::optional<size_t> peek_event_time() const;
  // return sub time
  size_t insert_event(Event event);
  void print_queue();
  size_t event_count() const;
  bool is_empty() const;
};
