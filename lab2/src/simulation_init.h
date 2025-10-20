
#pragma once

#include <vector>

#include "event_simulator.hpp"
#include "helper.hpp"
#include "scheduler_interface.hpp"

struct InitInfo {
  IScheduler* p_sch = nullptr;
  EventSimulator esim;
  std::vector<PCB> proccesses;
};

// parse cli arguments and setup simualtion
InitInfo simulation_init(int argc, char** argv);
