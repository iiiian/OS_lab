#include "helper.hpp"

#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>

std::string get_pcb_info(const PCB& pcb) {
  using std::setfill;
  using std::setw;

  size_t total_time = pcb.finishing_time - pcb.arrival_time;
  size_t wait_time = total_time - pcb.total_cpu_time - pcb.io_time;

  std::stringstream ss;
  ss << setw(4) << setfill('0') << pcb.pid << ":";
  ss << " " << setw(4) << setfill(' ') << pcb.arrival_time;
  ss << " " << setw(4) << pcb.total_cpu_time;
  ss << " " << setw(4) << pcb.cpu_burst;
  ss << " " << setw(4) << pcb.io_burst;
  ss << " " << setw(1) << pcb.static_priority;
  ss << " |";
  ss << " " << setw(5) << pcb.finishing_time;
  ss << " " << setw(5) << total_time;
  ss << " " << setw(5) << pcb.io_time;
  ss << " " << setw(5) << wait_time;

  return ss.str();
}

bool RandGenerator::is_initialized() const { return (!rand_vec.empty()); }

void RandGenerator::initialize(std::vector<int> rand_vec) {
  offset = 0;
  this->rand_vec = std::move(rand_vec);

  if (GLOBAL_LOG_LV > 1) {
    std::cout << "rand generator initialized:";
    std::cout << "size = " << this->rand_vec.size() << "\n";
    for (auto i : this->rand_vec) {
      std::cout << i << "\n";
    }
    std::cout << "rand vec end\n\n";
  }
}

int RandGenerator::gen(int max) {
  assert((!rand_vec.empty()) && "use rand generator before its inintialized");

  int result = 1 + (rand_vec[offset] % max);
  offset++;
  if (offset == rand_vec.size()) {
    offset = 0;
  }

  return result;
}

// global random generator
RandGenerator GLOBAL_RAND_GEN;

// global verbose level
int GLOBAL_LOG_LV = 0;

Event build_event(PCB* p_pcb) {
  assert((p_pcb) && "try to build event from nullptr");
  assert((p_pcb->cpu_burst_left == 0) &&
         "cpu burst left != 0 in when building event without preemption");
  size_t next_cpu_time = GLOBAL_RAND_GEN.gen(p_pcb->cpu_burst);
  next_cpu_time = std::min(next_cpu_time, p_pcb->cpu_time_left);

  // termination after cpu burst
  if (next_cpu_time == p_pcb->cpu_time_left) {
    p_pcb->cpu_time_left = 0;
    return Event{EventType::ProcessTermination, next_cpu_time, 0, p_pcb};
  }

  // IO burst after cpu burst
  p_pcb->cpu_time_left -= next_cpu_time;
  return Event{EventType::CpuBurstFin, next_cpu_time, 0, p_pcb};
}

Event build_event_with_preemption(PCB* p_pcb, size_t quantum) {
  assert((p_pcb) && "try to build event from nullptr");
  assert((quantum > 0) && "try to build event with illegal quantum");

  if (p_pcb->cpu_burst_left == 0) {
    p_pcb->cpu_burst_left = GLOBAL_RAND_GEN.gen(p_pcb->cpu_burst);
    p_pcb->cpu_burst_left =
        std::min(p_pcb->cpu_burst_left, p_pcb->cpu_time_left);
  }

  // preemption after cpu burst
  if (p_pcb->cpu_burst_left > quantum) {
    p_pcb->cpu_burst_left -= quantum;
    p_pcb->cpu_time_left -= quantum;
    return Event{EventType::Preemption, quantum, 0, p_pcb};
  }

  size_t next_cpu_time = p_pcb->cpu_burst_left;

  // termination after cpu burst
  if (next_cpu_time == p_pcb->cpu_time_left) {
    p_pcb->cpu_burst_left = 0;
    p_pcb->cpu_time_left = 0;
    return Event{EventType::ProcessTermination, next_cpu_time, 0, p_pcb};
  }

  // IO burst after cpu burst
  p_pcb->cpu_burst_left = 0;
  p_pcb->cpu_time_left -= next_cpu_time;
  return Event{EventType::CpuBurstFin, next_cpu_time, 0, p_pcb};
}
