#pragma once

#include <queue>
#include <vector>

#include "bitmap.hpp"
#include "helper.hpp"
#include "scheduler_interface.hpp"

// to work with bitmap, the queue and queue map are indexed by reversed priority
// where reverse priority = max priority - dynamic priority - 1
// That is, smaller reverse priority will be scheduled first
class PreempPriorityScheduler : public IScheduler {
  size_t quantum;
  int max_priority;
  std::vector<std::queue<PCB*>> active_queue;
  BitMap active_queue_map;
  std::vector<std::queue<PCB*>> expire_queue;
  BitMap expire_queue_map;

  // try fetch ptr to next running pcb from active queue
  // if non is available, return nullptr
  PCB* fetch_next_active_pcb();

 public:
  PreempPriorityScheduler(size_t quantum, int max_priority);

  void send_to_ready(PCB* p_pcb) override;
  std::optional<Event> get_next_running() override;
  std::string info() const override;
  bool should_force_preempt(int current_dyn_priority) override;
};
