#include "round_robin_scheduler.hpp"

#include <iostream>
#include <sstream>

#include "helper.hpp"

RoundRobinScheduler::RoundRobinScheduler(size_t quantum) : quantum(quantum) {
  if (GLOBAL_LOG_LV > 0) {
    std::cout << "create scheduler " << info() << "\n";
  }
}

void RoundRobinScheduler::send_to_ready(PCB* p_pcb) {
  if (p_pcb->dyn_priority == -1) {
    p_pcb->dyn_priority = p_pcb->static_priority - 1;
  }

  ready_queue.push(p_pcb);
}

std::optional<Event> RoundRobinScheduler::get_next_running() {
  if (ready_queue.empty()) {
    return std::nullopt;
  }

  PCB* p_pcb = ready_queue.front();
  ready_queue.pop();

  return build_event_with_preemption(p_pcb, quantum);
}

std::string RoundRobinScheduler::info() const {
  std::stringstream ss;
  ss << "RR " << quantum;

  return ss.str();
}

bool RoundRobinScheduler::should_force_preempt(int current_dyn_priority) {
  return false;
}
