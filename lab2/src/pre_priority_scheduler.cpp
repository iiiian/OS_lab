#include "pre_priority_scheduler.hpp"

#include <cassert>
#include <iostream>
#include <sstream>

#include "helper.hpp"

PCB* PreempPriorityScheduler::fetch_next_active_pcb() {
  PCB* p_pcb = nullptr;
  // try get the idx of highest priority
  auto idx = active_queue_map.fft();
  if (idx) {
    auto& q = active_queue[*idx];
    p_pcb = q.front();
    q.pop();
    // if queue is empty, set bitmap to false
    if (q.empty()) {
      active_queue_map.set_bit(*idx, false);
    }
  }
  return p_pcb;
}

PreempPriorityScheduler::PreempPriorityScheduler(size_t quantum,
                                                 int max_priority)
    : quantum(quantum), max_priority(max_priority) {
  active_queue.resize(max_priority);
  expire_queue.resize(max_priority);

  active_queue_map.reset_and_resize(max_priority);
  expire_queue_map.reset_and_resize(max_priority);

  if (GLOBAL_LOG_LV > 0) {
    std::cout << "create scheduler " << info() << ", max_pri = " << max_priority
              << "\n";
  }
}

void PreempPriorityScheduler::send_to_ready(PCB* p_pcb) {
  // internally, we reverse the priority for convinient bitmap usage
  size_t rev_priority = 0;

  if (p_pcb->dyn_priority == -1) {
    p_pcb->dyn_priority = p_pcb->static_priority - 1;
    rev_priority = max_priority - p_pcb->dyn_priority - 1;
    expire_queue[rev_priority].push(p_pcb);
    expire_queue_map.set_bit(rev_priority, true);
    return;
  }

  rev_priority = max_priority - p_pcb->dyn_priority - 1;
  active_queue[rev_priority].push(p_pcb);
  active_queue_map.set_bit(rev_priority, true);
}

std::optional<Event> PreempPriorityScheduler::get_next_running() {
  if (GLOBAL_LOG_LV > 1) {
    std::cout << "Schedule:\nactive map:\n";
    active_queue_map.print();
    std::cout << "expire map:\n";
    expire_queue_map.print();
  }

  // first try to schedule process in the active queue
  if (auto p_pcb = fetch_next_active_pcb()) {
    return build_event_with_preemption(p_pcb, quantum);
  }

  // swap active and expire queue, try to schedule again
  std::swap(active_queue, expire_queue);
  std::swap(active_queue_map, expire_queue_map);
  if (auto p_pcb = fetch_next_active_pcb()) {
    return build_event_with_preemption(p_pcb, quantum);
  }

  // no process to schedule
  return std::nullopt;
}

std::string PreempPriorityScheduler::info() const {
  std::stringstream ss;
  ss << "PREPRIO " << quantum;
  return ss.str();
}

bool PreempPriorityScheduler::should_force_preempt(int current_dyn_priority) {
  if (GLOBAL_LOG_LV > 1) {
    std::cout << "before force preempt test:\n";
    active_queue_map.print();
  }

  auto idx = active_queue_map.fft();
  // active queue empty
  if (!idx) {
    return false;
  }

  // convert reverse priority back to true priority
  int priority = max_priority - *idx - 1;
  return (priority > current_dyn_priority);
}
