#include <cassert>
#include <iomanip>
#include <iostream>
#include <unordered_set>
#include <vector>

#include "debug_helper.hpp"
#include "event_simulator.hpp"
#include "scheduler_interface.hpp"
#include "simulation_init.h"

// handle event based on event type
void handle_event(EventSimulator& esim, IScheduler* p_sch, Event& event,
                  bool& is_cpu_empty, size_t& io_fin_time,
                  size_t& io_free_time) {
  PCB* p_pcb = event.p_pcb;
  switch (event.type) {
    case EventType::ProcessCreation:
      p_sch->send_to_ready(p_pcb);
      break;
    case EventType::ProcessTermination:
      is_cpu_empty = true;
      p_pcb->finishing_time = event.time;
      break;
    case EventType::Preemption:
      is_cpu_empty = true;
      p_pcb->dyn_priority--;
      p_sch->send_to_ready(p_pcb);
      break;
    // enter IO burst
    case EventType::CpuBurstFin: {
      is_cpu_empty = true;
      size_t rand_io_time = GLOBAL_RAND_GEN.gen(p_pcb->io_burst);
      p_pcb->io_time += rand_io_time;
      size_t new_io_fin_time = event.time + rand_io_time;

      // update total io time
      if (io_fin_time < event.time) {
        io_free_time += event.time - io_fin_time;
        if (GLOBAL_LOG_LV > 1) {
          std::cout << "io free += " << (event.time - io_fin_time)
                    << ", current = " << event.time
                    << ", io fin = " << io_fin_time << "\n";
        }
      }
      io_fin_time = std::max(io_fin_time, new_io_fin_time);
      if (GLOBAL_LOG_LV > 1) {
        std::cout << "update io fin = " << io_fin_time << "\n";
      }

      esim.insert_event(Event{EventType::IOFin, new_io_fin_time, 0, p_pcb});
      break;
    }
    case EventType::IOFin:
      p_pcb->dyn_priority = p_pcb->static_priority - 1;
      p_sch->send_to_ready(p_pcb);
      break;
    default:
      throw std::runtime_error("unknown event, bailing out");
  }
}

// io_free_time = time without IO
// last_time = time when the simulation finished
void summarize_simulation(const std::vector<PCB>& processes,
                          IScheduler* p_scheduler, size_t io_free_time,
                          size_t last_time) {
  // total occupied cpu time
  size_t total_cpu_time = 0;
  // total time a process is stuck in ready state
  size_t total_wait_time = 0;
  // total time a process is in the OS (enter to terminate)
  size_t total_turn_around_time = 0;

  // print scheduler info
  std::cout << p_scheduler->info() << "\n";

  if (GLOBAL_LOG_LV > 0) {
    std::cout << "pid : arri totc cpub  iob p |   fin  turn    io  wait\n";
  }

  for (auto& pcb : processes) {
    // print process info
    std::cout << get_pcb_info(pcb) << "\n";

    size_t run_time = pcb.finishing_time - pcb.arrival_time;
    size_t wait_time = run_time - pcb.total_cpu_time - pcb.io_time;

    total_cpu_time += pcb.total_cpu_time;
    total_wait_time += wait_time;
    total_turn_around_time += run_time;
  }

  size_t n = processes.size();
  double cpu_utilization = double(total_cpu_time) / double(last_time) * 100;
  double io_utilization =
      double(last_time - io_free_time) / double(last_time) * 100;
  double avg_turn_around_time = double(total_turn_around_time) / double(n);
  double avg_wait_time = double(total_wait_time) / double(n);
  double through_put = double(n) / double(last_time) * 100;

  using std::fixed;
  using std::setprecision;

  // print summary
  std::cout << "SUM: " << last_time;
  std::cout << " " << fixed << setprecision(2) << cpu_utilization;
  std::cout << " " << fixed << setprecision(2) << io_utilization;
  std::cout << " " << fixed << setprecision(2) << avg_turn_around_time;
  std::cout << " " << fixed << setprecision(2) << avg_wait_time;
  std::cout << " " << fixed << setprecision(3) << through_put;
  std::cout << "\n";
}

int main(int argc, char** argv) {
  // parse cli args and initilize the simulation
  auto [p_sch, esim, processes] = simulation_init(argc, argv);

  // start simulation
  if (GLOBAL_LOG_LV > 0) {
    std::cout << "\n\nSimulation start!!\n\n";
  }

  bool is_cpu_empty = true;
  // the time longest IO finishes
  size_t io_fin_time = 0;
  // total time without IO
  size_t io_free_time = 0;
  size_t current_time = 0;
  // future event of currently running process
  Event future_of_running;
  // events with subtime in this set is ignored
  // solely for PREPRIO scheduler
  std::unordered_set<size_t> ignored_subtimes;
  while (auto event = esim.get_event()) {
    // ignore this event since the source process is forced preempted by PREPRIO
    // scheduler
    if (ignored_subtimes.count(event->sub_time) != 0) {
      if (GLOBAL_LOG_LV > 0) {
        std::cout << "ignore " << to_string(*event) << "\n";
      }
      ignored_subtimes.erase(event->sub_time);
    }
    // handle event normally
    else {
      current_time = event->time;
      handle_event(esim, p_sch, *event, is_cpu_empty, io_fin_time,
                   io_free_time);
    }

    // if this is not the last event of current time, continue
    bool is_last_in_event_time =
        (esim.is_empty() || *esim.peek_event_time() != event->time);
    if (!(event->time == current_time && is_last_in_event_time)) {
      continue;
    }

    // no running process, schedule normally
    if (is_cpu_empty) {
      auto future_event = p_sch->get_next_running();
      if (future_event) {
        future_event->time += current_time;
        future_of_running = *future_event;
        future_of_running.sub_time =
            esim.insert_event(std::move(*future_event));
        is_cpu_empty = false;
      }
      continue;
    }

    // running process exists, test if force preemption is required
    if (p_sch->should_force_preempt(future_of_running.p_pcb->dyn_priority)) {
      if (GLOBAL_LOG_LV > 0) {
        std::cout << "force preemption: " << to_string(future_of_running)
                  << "\n";
      }

      // record data of old process
      assert((future_of_running.time > current_time));
      size_t delta = future_of_running.time - current_time;
      PCB* p_pcb = future_of_running.p_pcb;
      ignored_subtimes.insert(future_of_running.sub_time);

      // schedule new process
      auto future_event = p_sch->get_next_running();
      assert((future_event) && "fail to get new event in force preemption");
      future_event->time += current_time;
      future_of_running = *future_event;
      future_of_running.sub_time = esim.insert_event(std::move(*future_event));

      // preempt old process
      p_pcb->cpu_time_left += delta;
      p_pcb->cpu_burst_left += delta;
      p_pcb->dyn_priority--;
      p_sch->send_to_ready(p_pcb);
    }
  }

  size_t last_time = current_time;

  // calculate tail io free time
  if (io_fin_time < last_time) {
    io_free_time += last_time - io_fin_time;
  }

  // simulation finished
  summarize_simulation(processes, p_sch, io_free_time, last_time);
  delete p_sch;
  return 0;
}
