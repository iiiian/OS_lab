#pragma once

#include <queue>

#include "helper.hpp"
#include "scheduler_interface.hpp"

class RoundRobinScheduler : public IScheduler {
  size_t quantum;
  std::queue<PCB*> ready_queue;

 public:
  RoundRobinScheduler(size_t quantum);

  void send_to_ready(PCB* p_pcb) override;

  std::optional<Event> get_next_running() override;
  std::string info() const override;
  bool should_force_preempt(int current_dyn_priority) override;
};
