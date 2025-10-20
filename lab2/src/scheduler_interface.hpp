#pragma once
#include <optional>
#include <string>

#include "helper.hpp"

class IScheduler {
 public:
  IScheduler() = default;
  virtual ~IScheduler() = default;
  IScheduler(const IScheduler&) = delete;
  IScheduler(IScheduler&&) = delete;
  IScheduler& operator=(const IScheduler&) = delete;
  IScheduler& operator=(IScheduler&&) = delete;

  // send process to ready state
  virtual void send_to_ready(PCB* p_pcb) = 0;

  // get the process that should run next and generate corresponding event
  // the time in the event is the duration, not absolute time
  virtual std::optional<Event> get_next_running() = 0;

  // format scheduler info for formal output
  virtual std::string info() const = 0;

  // return true if preempt running process
  virtual bool should_force_preempt(int current_dyn_priority) = 0;
};
