
#include "simulation_init.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "fcfs_scheduler.hpp"
#include "helper.hpp"
#include "lcfs_scheduler.hpp"
#include "pre_priority_scheduler.hpp"
#include "priority_scheduler.hpp"
#include "round_robin_scheduler.hpp"
#include "scheduler_interface.hpp"
#include "srtf_scheduler.hpp"

// return ptr to scheduler and max priority
std::pair<IScheduler*, int> construct_scheduler(const std::string& spec) {
  char mode;
  size_t quantum = 0;
  int max_prio = 4;
  IScheduler* p_sch = nullptr;

  std::stringstream ss(spec);
  ss >> mode;

  switch (mode) {
    case 'F':
      p_sch = new FCFSScheduler();
      break;
    case 'L':
      p_sch = new LCFSScheduler();
      break;
    case 'S':
      p_sch = new SRTFScheduler();
      break;
    case 'R':
      ss >> quantum;
      p_sch = new RoundRobinScheduler(quantum);
      break;
    case 'P':
      ss >> quantum;
      ss.get();
      ss >> max_prio;
      p_sch = new PriorityScheduler(quantum, max_prio);
      break;
    case 'E':
      ss >> quantum;
      ss.get();
      ss >> max_prio;
      p_sch = new PreempPriorityScheduler(quantum, max_prio);
      break;
    default:
      throw std::runtime_error("unknown scheduler");
  }

  return std::make_pair(p_sch, max_prio);
}

void initialize_rand_generator(const std::string& rand_file_path) {
  if (GLOBAL_LOG_LV) {
    std::cout << "rand file = " << rand_file_path << "\n";
  }
  std::ifstream rand_file_in(rand_file_path);
  if (!rand_file_in.is_open()) {
    throw std::runtime_error("fail to open random file");
  }

  std::vector<int> rand_vec;
  int temp_int;
  // ignore first line
  rand_file_in >> temp_int;
  while (rand_file_in) {
    rand_file_in >> temp_int;
    if (!rand_file_in.eof()) {
      rand_vec.push_back(temp_int);
    }
  }

  if (rand_vec.empty()) {
    throw std::runtime_error("random vector read from file is empty");
  }
  GLOBAL_RAND_GEN.initialize(rand_vec);
}

// read events from file and assign pid
std::vector<PCB> construct_pcb_vec(const std::string& file_path,
                                   int max_priority) {
  std::ifstream file_in(file_path);
  if (!file_in.is_open()) {
    throw std::runtime_error("fail to open input file");
  }
  std::vector<PCB> processes;
  size_t pid_counter = 0;
  PCB temp_pcb;
  while (file_in) {
    file_in >> temp_pcb.arrival_time;
    file_in >> temp_pcb.total_cpu_time;
    file_in >> temp_pcb.cpu_burst;
    file_in >> temp_pcb.io_burst;

    if (!file_in.eof()) {
      temp_pcb.pid = pid_counter;
      temp_pcb.cpu_time_left = temp_pcb.total_cpu_time;
      temp_pcb.static_priority = GLOBAL_RAND_GEN.gen(max_priority);
      temp_pcb.dyn_priority = temp_pcb.static_priority - 1;
      processes.push_back(temp_pcb);
    }

    pid_counter++;
  }

  return processes;
}

InitInfo simulation_init(int argc, char** argv) {
  // my janky cli arg parser
  std::string scheduler_spec;
  std::string input_file_path;
  std::string rand_file_path;
  for (int i = 1; i < argc; ++i) {
    char* c_str = argv[i];
    // log level
    if (c_str[0] == '-' && c_str[1] == 'l') {
      GLOBAL_LOG_LV = atoi(c_str + 2);
    }
    // scheduler spec
    else if (c_str[0] == '-' && c_str[1] == 's') {
      scheduler_spec = std::string(c_str + 2);
    }
    // input file
    else if (input_file_path.empty()) {
      input_file_path = std::string(c_str);
    }
    // rand file
    else if (rand_file_path.empty()) {
      rand_file_path = std::string(c_str);
    }
    // too many cli args
    else {
      throw std::runtime_error("unknown cli arg");
    }
  }

  // missing cli args
  if (scheduler_spec.empty() || input_file_path.empty() ||
      rand_file_path.empty()) {
    throw std::runtime_error("cli arguments missing");
  }

  // construct scheduler
  auto [p_sch, max_priority] = construct_scheduler(scheduler_spec);

  // initialize randomizer
  initialize_rand_generator(rand_file_path);

  // read all processes from file
  auto processes = construct_pcb_vec(input_file_path, max_priority);
  if (processes.empty()) {
    throw std::runtime_error("no process creation from file, quit");
  }

  // load process creations into event simulator
  EventSimulator esim;
  for (auto& pcb : processes) {
    esim.insert_event(
        Event{EventType::ProcessCreation, pcb.arrival_time, 0, &pcb});
  }
  if (GLOBAL_LOG_LV > 0) {
    esim.print_queue();
  }

  return InitInfo{p_sch, std::move(esim), std::move(processes)};
}
