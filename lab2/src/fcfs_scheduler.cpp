#include "fcfs_scheduler.hpp"

#include <cassert>
#include <sstream>

#include "helper.hpp"

void FCFSScheduler::send_to_ready(PCB* p_pcb) {
  if (p_pcb->dyn_priority == -1) {
    p_pcb->dyn_priority = p_pcb->static_priority - 1;
  }

  ready_queue.push(p_pcb);
}

std::optional<Event> FCFSScheduler::get_next_running() {
  if (ready_queue.empty()) {
    return std::nullopt;
  }

  PCB* p_pcb = ready_queue.front();
  ready_queue.pop();

  return build_event(p_pcb);
}

std::string FCFSScheduler::info() const {
  std::stringstream ss;
  ss << "FCFS";

  return ss.str();
}

bool FCFSScheduler::should_force_preempt(int current_dyn_priority) {
  return false;
}
