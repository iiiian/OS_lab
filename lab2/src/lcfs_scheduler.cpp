#include "lcfs_scheduler.hpp"

#include <cassert>
#include <sstream>

#include "helper.hpp"

void LCFSScheduler::send_to_ready(PCB* p_pcb) {
  if (p_pcb->dyn_priority == -1) {
    p_pcb->dyn_priority = p_pcb->static_priority - 1;
  }
  ready_stack.push(p_pcb);
}

std::optional<Event> LCFSScheduler::get_next_running() {
  if (ready_stack.empty()) {
    return std::nullopt;
  }

  PCB* p_pcb = ready_stack.top();
  ready_stack.pop();

  return build_event(p_pcb);
}

std::string LCFSScheduler::info() const {
  std::stringstream ss;
  ss << "LCFS";

  return ss.str();
}

bool LCFSScheduler::should_force_preempt(int current_dyn_priority) {
  return false;
}
