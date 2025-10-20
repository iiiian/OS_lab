#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <vector>

#include "cli_parser.hpp"
#include "clook_scheduler.hpp"
#include "fifo_scheduler.hpp"
#include "flook_scheduler.hpp"
#include "helper.hpp"
#include "look_scheduler.hpp"
#include "request_reader.hpp"
#include "scheduler_interface.hpp"
#include "sstf_scheduler.hpp"

int main(int argc, char** argv) {
  auto init_para = parse_cli_args(argc, argv);

  std::ifstream stream(init_para.input_file_path);
  if (!stream.is_open()) {
    throw std::runtime_error("can't open input file");
  }

  SchedulerInterface* p_sch = nullptr;
  switch (init_para.scheduler_type) {
    case SchedulerType::FIFO:
      p_sch = new FIFOScheduer();
      break;
    case SchedulerType::SSTF:
      p_sch = new SSTFScheduler();
      break;
    case SchedulerType::LOOK:
      p_sch = new LookScheduler();
      break;
    case SchedulerType::CLOOK:
      p_sch = new CLookScheduler();
      break;
    case SchedulerType::FLOOK:
      p_sch = new FLookScheduler();
      break;
  }

  auto reader = RequestReader(std::move(stream));
  auto requests = reader.get_all_requests();
  if (requests.empty()) {
    throw std::runtime_error("can't read any requests from file");
  }

  int time = 0;
  HeadInfo head_info = {0, true};
  std::optional<BIORequest> active_request = std::nullopt;
  std::vector<BIORequest> fin_requests(requests.size());

  // statistic
  int tot_num = requests.size();
  int tot_mov = 0;
  int tot_buzy_time = 0;
  int tot_turnaround_time = 0;
  int tot_wait_time = 0;
  int max_wait_time = 0;

  // simulation loop
  while (!(requests.empty() && p_sch->is_empty() && (!active_request))) {
    // check incoming reuqest
    if (time == requests.front().time) {
      p_sch->add_request(std::move(requests.front()));
      requests.pop_front();
    }

    // check if active request finishes
    if (active_request && head_info.track == active_request->track) {
      // update statistic
      active_request->end = time;
      int buzy = time - active_request->start;
      int turnaound = time - active_request->time;
      int wait = active_request->start - active_request->time;
      tot_buzy_time += buzy;
      tot_turnaround_time += turnaound;
      tot_wait_time += wait;
      max_wait_time = std::max(max_wait_time, wait);

      fin_requests[active_request->idx] = *active_request;
      active_request = std::nullopt;
    }

    // try schedule new active request
    if (!active_request) {
      active_request = p_sch->get_request(head_info);
      if (active_request) {
        active_request->start = time;
      }
    }

    // check if if newly scheduled request finishes instantly
    if (active_request && head_info.track == active_request->track) {
      continue;
    }

    // update time
    time++;

    // update head info
    if (!active_request) {
      continue;
    }
    if (head_info.head_positive) {
      head_info.track++;
      tot_mov++;
    } else if (head_info.track > 0) {
      head_info.track--;
      tot_mov++;
    }
  }

  // print all info
  for (const auto& r : fin_requests) {
    printf("%5d: %5d %5d %5d\n", r.idx, r.time, r.start, r.end);
  }

  int fin_time = time - 1;
  double io_utilization = double(tot_buzy_time) / fin_time;
  double avg_turnaround_time = double(tot_turnaround_time) / tot_num;
  double avg_wait_time = double(tot_wait_time) / tot_num;

  printf("SUM: %d %d %.4lf %.2lf %.2lf %d\n", fin_time, tot_mov, io_utilization,
         avg_turnaround_time, avg_wait_time, max_wait_time);

  // free resources
  delete p_sch;
}
