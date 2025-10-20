#pragma once

#include <stack>

#include "helper.hpp"
#include "scheduler_interface.hpp"

class LCFSScheduler : public IScheduler {
  std::stack<PCB*> ready_stack;

 public:
  void send_to_ready(PCB* p_pcb) override;
  std::optional<Event> get_next_running() override;
  std::string info() const override;
  bool should_force_preempt(int current_dyn_priority) override;
};
