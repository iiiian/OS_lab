#include <cassert>
#include <cstdio>
#include <cstring>
#include <deque>
#include <fstream>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

#include "aging_page_replacer.hpp"
#include "cli_parser.hpp"
#include "clock_page_replacer.hpp"
#include "fifo_page_replacer.hpp"
#include "instruction_reader.hpp"
#include "nru_page_replacer.hpp"
#include "page_replacer_interface.hpp"
#include "process_statistic.hpp"
#include "random_page_replacer.hpp"
#include "working_set_page_replacer.hpp"

ProcessTable parse_processes(std::ifstream& stream) {
  static std::string line;

  force_get_valid_line(stream, line);
  size_t process_num = 0;
  sscanf(line.c_str(), "%zu", &process_num);
  if (process_num == 0) {
    throw std::runtime_error("no process");
  }

  ProcessTable process_table(process_num);
  for (size_t i = 0; i < process_num; i++) {
    force_get_valid_line(stream, line);
    size_t seg_num = 0;
    sscanf(line.c_str(), "%zu", &seg_num);

    if (seg_num == 0) {
      throw std::runtime_error("no segmentation");
    }

    // read segments (VMA)
    process_table[i].segments.resize(seg_num);
    for (size_t j = 0; j < seg_num; ++j) {
      force_get_valid_line(stream, line);
      Segment seg;
      int t1, t2;
      sscanf(line.c_str(), "%zu %zu %i %i", &seg.start, &seg.end, &t1, &t2);
      seg.write_protected = static_cast<bool>(t1);
      seg.file_mapped = static_cast<bool>(t2);
      process_table[i].segments[j] = std::move(seg);
    }

    // init page table as 0
    PTE* page_table_ptr = process_table[i].page_table.data();
    memset(page_table_ptr, 0, sizeof(PageTable));
  }

  return process_table;
}

// the meta class that handles instructions
// it maintains process table, process statistics, frame table, and free frames
class Simulator {
  ProcessTable process_table;
  std::vector<ProcessStatistic> process_statistics;
  FrameTable frame_table;
  PageReplacerInterface* p_page_replacer = nullptr;
  std::deque<size_t> free_frames;

  size_t inst_idx = 0;
  size_t context_switch_counter = 0;
  size_t exit_counter = 0;

  std::optional<size_t> current_pid;
  ProcessStatistic* p_current_statistic = nullptr;
  PageTable* p_current_page_table = nullptr;

  void check_running_process_exists() {
    if (!(p_current_page_table && current_pid && p_current_statistic)) {
      throw std::runtime_error("no process currently running");
    }
  }

  // return ptr to segment if page is inside VMA
  // else return nullptr
  const Segment* get_segment_ptr(size_t page_idx, const Segments& segments) {
    for (auto& seg : segments) {
      if (page_idx >= seg.start && page_idx <= seg.end) {
        return &seg;
      }
    }
    return nullptr;
  }

  // map the page to frame, it will:
  // 1. update frame table entry
  // 2. update page table entry
  // 3. notify page replacer
  void map(size_t page_idx, size_t frame_idx) {
    PTE& pte = p_current_page_table->at(page_idx);

    // update frame table
    FTE& fte = frame_table[frame_idx];
    fte.is_used = true;
    fte.pid = *current_pid;
    fte.vpage_idx = page_idx;
    fte.p_pte = &pte;
    // in the case of working set algorithm, age is the time
    // if we are using aging algorithm, this will be set to 0 later
    fte.age = static_cast<uint32_t>(inst_idx);

    // update page table
    pte.present = true;
    pte.frame_idx = frame_idx;
    // load page
    if (pte.file_mapped) {
      std::cout << " FIN\n";
      p_current_statistic->on_fin();
    } else if (pte.paged_out) {
      std::cout << " IN\n";
      p_current_statistic->on_in();
    } else {
      std::cout << " ZERO\n";
      p_current_statistic->on_zero();
    }

    std::cout << " MAP " << frame_idx << "\n";
    p_current_statistic->on_map();

    // notify page replacer
    // in the case of aging algorithm, fte.age will be set to 0
    p_page_replacer->on_frame_map(frame_idx);
  }

  // unmap the page, it will:
  // 1. update frame table entry (if is_process_exit)
  // 2. update free frames (if is_process_exit)
  // 3. update page table entry
  // 4. write dirty page
  void unmap(size_t page_idx, size_t pid, bool is_process_exit = false) {
    PTE& pte = process_table[pid].page_table[page_idx];
    assert((pte.present) && "can't unmap page not in memories");
    auto& statistic = process_statistics[pid];

    std::cout << " UNMAP " << pid << ":" << page_idx << "\n";
    statistic.on_unmap();

    // if this isn't process exit, frame will not be remapped instantly
    // 1. update free frames
    // 2. update frame talbe entry
    // 3. set page out to false
    if (is_process_exit) {
      size_t frame_idx = pte.frame_idx;
      free_frames.push_back(frame_idx);
      pte.paged_out = false;
      // update frame table
      FTE& fte = frame_table[pte.frame_idx];
      fte.is_used = false;
      fte.pid = 0;
      fte.vpage_idx = 0;
      fte.p_pte = nullptr;
      fte.age = 0;
    }

    // update page table entry
    pte.present = false;
    pte.referenced = false;

    // decide if write back is required
    if (!pte.modified) {
      return;
    }

    pte.modified = false;
    if (pte.file_mapped) {
      std::cout << " FOUT\n";
      statistic.on_fout();
    } else if (!is_process_exit) {
      pte.paged_out = true;
      std::cout << " OUT\n";
      statistic.on_out();
    }
  }

  // try to load page in memory
  // return true if succeed, else return false
  bool make_page_ready(size_t page_idx) {
    PTE& pte = p_current_page_table->at(page_idx);

    // page is never used
    // initialize the page table entry
    if (!pte.used) {
      if (auto p_seg =
              get_segment_ptr(page_idx, process_table[*current_pid].segments)) {
        pte.in_vma = true;
        pte.write_protected = p_seg->write_protected;
        pte.file_mapped = p_seg->file_mapped;
        pte.used = true;
      }
    }

    // page not in segments
    if (!pte.in_vma) {
      std::cout << " SEGV" << "\n";
      p_current_statistic->on_segv();
      return false;
    }

    // page already in memory
    if (pte.present) {
      return true;
    }

    // page not in memory but free frame exists
    if (!free_frames.empty()) {
      size_t frame_idx = free_frames.front();
      free_frames.pop_front();
      map(page_idx, frame_idx);
      return true;
    }

    // page not in memory and no free frame exists
    size_t frame_idx = p_page_replacer->get_victim(inst_idx);
    FTE& fte = frame_table[frame_idx];
    unmap(fte.vpage_idx, fte.pid, false);
    map(page_idx, frame_idx);
    return true;
  }

  void on_context_switch(size_t pid) {
    context_switch_counter++;

    current_pid = pid;
    p_current_statistic = &process_statistics[pid];
    p_current_page_table = &process_table[pid].page_table;

    p_current_statistic->on_context_switch();
  }

  void on_read(size_t page_idx) {
    check_running_process_exists();
    p_current_statistic->on_read();

    if (!make_page_ready(page_idx)) {
      return;
    }
    auto& pte = p_current_page_table->at(page_idx);
    pte.referenced = true;

    if (debug_all_page_table) {
      print_all_process_table();
    } else if (debug_page_table) {
      print_process_table(*current_pid);
    }
    if (debug_frame_table) {
      print_frame_table();
    }
  }

  void on_write(size_t page_idx) {
    check_running_process_exists();
    p_current_statistic->on_write();

    if (!make_page_ready(page_idx)) {
      return;
    }
    auto& pte = p_current_page_table->at(page_idx);
    pte.referenced = true;
    if (pte.write_protected) {
      std::cout << " SEGPROT\n";
      p_current_statistic->on_segprot();
    } else {
      pte.modified = true;
    }

    if (debug_all_page_table) {
      print_all_process_table();
    } else if (debug_page_table) {
      print_process_table(*current_pid);
    }
    if (debug_frame_table) {
      print_frame_table();
    }
  }

  void on_exit() {
    check_running_process_exists();
    exit_counter++;
    p_current_statistic->on_exit();

    std::cout << "EXIT current process " << *current_pid << "\n";

    // unmap all pages
    for (size_t i = 0; i < MAX_VPAGES; ++i) {
      PTE& pte = p_current_page_table->at(i);
      if (pte.present) {
        unmap(i, *current_pid, true);
      } else {
        pte.paged_out = false;
      }
    }

    current_pid = std::nullopt;
    p_current_statistic = nullptr;
    p_current_page_table = nullptr;
  }

 public:
  // the -ox flag
  bool debug_page_table = false;
  // the -oy flag
  bool debug_all_page_table = false;
  // the -of flag
  bool debug_frame_table = false;

  Simulator(ProcessTable process_table, size_t frame_num,
            PageReplacerType page_replacer_type,
            const std::string& rand_file_path) {
    this->process_table = std::move(process_table);
    process_statistics.resize(this->process_table.size());
    frame_table = FrameTable(frame_num);

    // init free frames
    for (size_t i = 0; i < frame_num; ++i) {
      free_frames.push_back(i);
    }

    // create page replacer algorithm
    switch (page_replacer_type) {
      case PageReplacerType::FIFO:
        p_page_replacer = new FIFOPageReplacer(&frame_table);
        break;
      case PageReplacerType::Clock:
        p_page_replacer = new ClockPageReplacer(&frame_table);
        break;
      case PageReplacerType::NRU:
        p_page_replacer = new NRUPageReplacer(&frame_table);
        break;
      case PageReplacerType::Aging:
        p_page_replacer = new AgingPageReplacer(&frame_table);
        break;
      case PageReplacerType::WorkingSet:
        p_page_replacer = new WorkingSetPageReplacer(&frame_table);
        break;
      case PageReplacerType::Random:
        p_page_replacer = new RandomPageReplacer(&frame_table, rand_file_path);
        break;
      default:
        throw std::runtime_error("unknown page replacement algorithm type");
    }
  }

  ~Simulator() { delete p_page_replacer; }

  void handle_inst(const Instruction& inst) {
    switch (inst.type) {
      case 'c':
        on_context_switch(inst.data);
        break;
      case 'r':
        on_read(inst.data);
        break;
      case 'w':
        on_write(inst.data);
        break;
      case 'e':
        on_exit();
        break;
      default:
        throw std::runtime_error("Simulator get unknown instruction type");
    }

    inst_idx++;
  }

  void print_process_table(size_t pid) {
    std::cout << "PT[" << pid << "]:";
    std::cout << page_table2str(process_table[pid].page_table);
    std::cout << "\n";
  }

  void print_all_process_table() {
    for (size_t i = 0; i < process_table.size(); ++i) {
      print_process_table(i);
    }
  }

  void print_frame_table() {
    std::cout << "FT:";
    std::cout << frame_table2str(frame_table);
    std::cout << "\n";
  }

  void print_process_statistics() {
    for (size_t i = 0; i < process_statistics.size(); ++i) {
      std::cout << "PROC[" << i << "]:";
      std::cout << process_statistics[i].to_str();
      std::cout << "\n";
    }
  }

  void print_cost_statistic() {
    size_t cost = 0;
    for (auto& statistic : process_statistics) {
      cost += statistic.calc_cost();
    }

    std::cout << "TOTALCOST";
    std::cout << " " << inst_idx;
    std::cout << " " << context_switch_counter;
    std::cout << " " << exit_counter;
    std::cout << " " << cost;
    std::cout << " " << sizeof(std::declval<PTE>());
    std::cout << "\n";
  }
};

int main(int argc, char** argv) {
  std::ios_base::sync_with_stdio(false);

  auto init_para = parse_cli_args(argc, argv);
  std::ifstream in_file(init_para.input_file_path);
  auto process_table = parse_processes(in_file);
  auto inst_reader = InstReader(std::move(in_file));
  auto simulator =
      Simulator(std::move(process_table), init_para.frame_num,
                init_para.page_repl_algo, init_para.rand_file_path);

  simulator.debug_page_table = init_para.DebugPageTable;
  simulator.debug_all_page_table = init_para.DebugAllPageTable;
  simulator.debug_frame_table = init_para.DebugFrameTable;

  size_t inst_counter = 0;
  size_t inst_buffer_fill = 0;
  std::vector<Instruction> inst_buffer(INST_BUFFER_SIZE);

  do {
    inst_buffer_fill = inst_reader.get_instruction(inst_buffer);
    for (size_t i = 0; i < inst_buffer_fill; ++i) {
      auto& inst = inst_buffer[i];
      std::cout << inst_counter << ": ==> ";
      std::cout << inst.type << " " << inst.data << "\n";
      simulator.handle_inst(inst);

      inst_counter++;
    }
  } while (inst_buffer_fill != 0);

  if (init_para.GenPageTable) {
    simulator.print_all_process_table();
  }

  if (init_para.GenFrameTable) {
    simulator.print_frame_table();
  }

  if (init_para.GenStatistic) {
    simulator.print_process_statistics();
    simulator.print_cost_statistic();
  }

  return 0;
}
