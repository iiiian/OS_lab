#include "event_simulator.hpp"

#include <iostream>

#include "debug_helper.hpp"
#include "helper.hpp"

inline bool CompEvent::operator()(const Event& e1, const Event& e2) const {
  if (e1.time == e2.time) {
    return (e1.sub_time > e2.sub_time);
  }
  return (e1.time > e2.time);
}

std::optional<Event> EventSimulator::get_event() {
  if (events.empty()) {
    return std::nullopt;
  }
  Event event = events.top();
  events.pop();

  if (GLOBAL_LOG_LV > 0) {
    std::cout << "event ot " << to_string(event);
  }

  return event;
}

std::optional<size_t> EventSimulator::peek_event_time() const {
  if (events.empty()) {
    return std::nullopt;
  }
  return events.top().time;
}

size_t EventSimulator::insert_event(Event event) {
  static size_t sub_time = 0;

  event.sub_time = sub_time;
  sub_time++;

  if (GLOBAL_LOG_LV > 0) {
    std::cout << "event in " << to_string(event);
  }

  events.emplace(std::move(event));
  return sub_time - 1;
}

void EventSimulator::print_queue() {
  std::cout << "\nEvent queue:\n";
  auto event_copy = events;

  while (!events.empty()) {
    std::cout << to_string(events.top());
    events.pop();
  }

  events = event_copy;
}

size_t EventSimulator::event_count() const { return events.size(); }

bool EventSimulator::is_empty() const { return events.empty(); }
