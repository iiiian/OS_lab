#include "srtf_scheduler.hpp"

#include <cassert>
#include <sstream>

#include "helper.hpp"

bool CompSRFTEntry::operator()(const SRFTEntry& e1, const SRFTEntry& e2) {
  if (e1.fin_time == e2.fin_time) {
    return (e1.sub_time > e2.sub_time);
  }
  return (e1.fin_time > e2.fin_time);
}

void SRTFScheduler::send_to_ready(PCB* p_pcb) {
  static size_t sub_time = 0;

  if (p_pcb->dyn_priority == -1) {
    p_pcb->dyn_priority = p_pcb->static_priority - 1;
  }

  SRFTEntry entry = {p_pcb->cpu_time_left, sub_time, p_pcb};
  sub_time++;
  ready_queue.push(std::move(entry));
}

std::optional<Event> SRTFScheduler::get_next_running() {
  if (ready_queue.empty()) {
    return std::nullopt;
  }

  SRFTEntry entry = ready_queue.top();
  ready_queue.pop();

  PCB* p_pcb = entry.p_pcb;
  return build_event(p_pcb);
}

std::string SRTFScheduler::info() const {
  std::stringstream ss;
  ss << "SRTF";

  return ss.str();
}

bool SRTFScheduler::should_force_preempt(int current_dyn_priority) {
  return false;
}
