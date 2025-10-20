#pragma once

#include <queue>
#include <vector>

#include "helper.hpp"
#include "scheduler_interface.hpp"

struct SRFTEntry {
  size_t fin_time = 0;
  // automatic counter to ensure FIFO
  size_t sub_time = 0;
  PCB* p_pcb = nullptr;
};

// order SRFT entry based on time left and subtime
class CompSRFTEntry {
 public:
  inline bool operator()(const SRFTEntry& e1, const SRFTEntry& e2);
};

class SRTFScheduler : public IScheduler {
  std::priority_queue<SRFTEntry, std::vector<SRFTEntry>, CompSRFTEntry>
      ready_queue;

 public:
  void send_to_ready(PCB* p_pcb) override;
  std::optional<Event> get_next_running() override;
  std::string info() const override;
  bool should_force_preempt(int current_dyn_priority) override;
};
