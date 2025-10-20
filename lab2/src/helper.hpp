#pragma once
#include <cstddef>
#include <string>
#include <vector>

// process control block
struct PCB {
  // static properties

  // arrival time
  size_t arrival_time = 0;
  // total cpu time
  int total_cpu_time = 0;
  // cpu burst
  int cpu_burst = 0;
  // io burst
  int io_burst = 0;
  // pid
  size_t pid = 0;
  // static priority
  int static_priority = 0;

  // dynamic properties

  // finishing time
  size_t finishing_time = 0;
  // io time
  size_t io_time = 0;
  // cpu time left
  size_t cpu_time_left = 0;
  // dynamic priority
  int dyn_priority = 0;
  // cpu burst left
  size_t cpu_burst_left = 0;
};

// format and print formal pcb info for output
std::string get_pcb_info(const PCB& pcb);

enum class EventType {
  ProcessCreation,
  ProcessTermination,
  Preemption,
  CpuBurstFin,
  IOFin,
  Nothing,
};

struct Event {
  EventType type = EventType::Nothing;
  size_t time = 0;
  // an automatic counter to ensure FIFO given the same event time
  size_t sub_time = 0;
  PCB* p_pcb = nullptr;
};

// order event based on event time and subtime
class CompEvent {
 public:
  inline bool operator()(const Event& e1, const Event& e2) const;
};

class RandGenerator {
  std::vector<int> rand_vec;
  size_t offset = 0;

 public:
  bool is_initialized() const;
  void initialize(std::vector<int> rand_vec);
  int gen(int max);
};

// global random generator
extern RandGenerator GLOBAL_RAND_GEN;
// global verbose level
extern int GLOBAL_LOG_LV;

// build next event based on pcb
Event build_event(PCB* p_pcb);

// build next event with preemption based on pcb
Event build_event_with_preemption(PCB* p_pcb, size_t quantum);
