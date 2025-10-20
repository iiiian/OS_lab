#pragma once

#include <cstdlib>
#include <string>

// statistic of a process
class ProcessStatistic {
  size_t read = 0;
  size_t write = 0;
  size_t context_switch = 0;
  size_t exit = 0;
  size_t map = 0;
  size_t unmap = 0;
  size_t in = 0;
  size_t fin = 0;
  size_t out = 0;
  size_t fout = 0;
  size_t zero = 0;
  size_t segv = 0;
  size_t segprot = 0;

 public:
  void on_read();
  void on_write();
  void on_context_switch();
  void on_exit();
  void on_map();
  void on_unmap();
  void on_in();
  void on_fin();
  void on_out();
  void on_fout();
  void on_zero();
  void on_segv();
  void on_segprot();

  std::string to_str() const;
  size_t calc_cost() const;
};
