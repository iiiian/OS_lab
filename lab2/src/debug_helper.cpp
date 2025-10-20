#include "debug_helper.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

#include "bitmap.hpp"
#include "helper.hpp"

std::string to_string(const PCB& pcb) {
  std::stringstream ss;

  ss << "PCB:\n";
  ss << " arrival time = " << pcb.arrival_time << "\n";
  ss << " total cpu time = " << pcb.total_cpu_time << "\n";
  ss << " cpu burst = " << pcb.cpu_burst << "\n";
  ss << " io burst = " << pcb.io_burst << "\n";
  ss << " pid = " << pcb.pid << "\n";
  ss << " static priority = " << pcb.static_priority << "\n";
  ss << " finishing time = " << pcb.finishing_time << "\n";
  ss << " io time = " << pcb.io_time << "\n";
  ss << " cpu time left = " << pcb.cpu_time_left << "\n";
  ss << " dynamic priority = " << pcb.dyn_priority << "\n";
  ss << " cpu burst left = " << pcb.cpu_burst_left << "\n";

  return ss.str();
}

std::string to_compact_string(const PCB& pcb) {
  std::stringstream ss;

  ss << "{";
  ss << " pid=" << pcb.pid << " ";
  ss << " arr_t=" << pcb.arrival_time << " ";
  ss << " tot_ct=" << pcb.total_cpu_time << " ";
  ss << " c_bur=" << pcb.cpu_burst << " ";
  ss << " io_bur" << pcb.io_burst << " ";
  ss << " s_pri=" << pcb.static_priority << " ";
  ss << " ft= " << pcb.finishing_time << " ";
  ss << " io_t=" << pcb.io_time << " ";
  ss << " ct_left=" << pcb.cpu_time_left << " ";
  ss << " d_pri=" << pcb.dyn_priority << " ";
  ss << " c_bur_left= " << pcb.cpu_burst_left;
  ss << "}";
  return ss.str();
}

std::string to_string(const EventType& event_type) {
  switch (event_type) {
    case EventType::ProcessCreation:
      return "Process creation";
    case EventType::ProcessTermination:
      return "Process termination";
    case EventType::Preemption:
      return "Preemption";
    case EventType::CpuBurstFin:
      return "Cpu burst fin";
    case EventType::IOFin:
      return "IO fin";
    default:
      throw std::runtime_error("unknown event type, cant convert to string");
  }
}

std::string to_string(const Event& event) {
  std::stringstream ss;

  ss << event.time;
  if (GLOBAL_LOG_LV > 1) {
    ss << '(' << event.sub_time << ')';
  }

  ss << ": " << to_string(event.type);

  if (GLOBAL_LOG_LV > 1) {
    ss << "\n" << to_string(*event.p_pcb);
  } else {
    ss << ", " << to_compact_string(*event.p_pcb) << "\n";
  }

  return ss.str();
}

void bitmap_test() {
  BitMap map;

  map.reset_and_resize(128);
  map.print();

  map.set_bit(3, true);
  map.print();

  map.set_bit(64, true);
  map.print();

  map.set_bit(3, false);
  map.print();

  auto c = map.fft();
  std::cout << "idx of first true = " << *c << "\n";
}
