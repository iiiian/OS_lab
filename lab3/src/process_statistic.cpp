#include "process_statistic.hpp"

#include <sstream>

void ProcessStatistic::on_read() { read += 1; }

void ProcessStatistic::on_write() { write += 1; }

void ProcessStatistic::on_context_switch() { context_switch += 1; }

void ProcessStatistic::on_exit() { exit += 1; }

void ProcessStatistic::on_map() { map += 1; }

void ProcessStatistic::on_unmap() { unmap += 1; }

void ProcessStatistic::on_in() { in += 1; }

void ProcessStatistic::on_fin() { fin += 1; }

void ProcessStatistic::on_out() { out += 1; }

void ProcessStatistic::on_fout() { fout += 1; }

void ProcessStatistic::on_zero() { zero += 1; }

void ProcessStatistic::on_segv() { segv += 1; }

void ProcessStatistic::on_segprot() { segprot += 1; }

std::string ProcessStatistic::to_str() const {
  std::stringstream ss;

  ss << " U=" << static_cast<unsigned long>(unmap)
     << " M=" << static_cast<unsigned long>(map)
     << " I=" << static_cast<unsigned long>(in)
     << " O=" << static_cast<unsigned long>(out)
     << " FI=" << static_cast<unsigned long>(fin)
     << " FO=" << static_cast<unsigned long>(fout)
     << " Z=" << static_cast<unsigned long>(zero)
     << " SV=" << static_cast<unsigned long>(segv)
     << " SP=" << static_cast<unsigned long>(segprot);

  return ss.str();
}

size_t ProcessStatistic::calc_cost() const {
  size_t ans = 0;

  ans += read;
  ans += write;
  ans += context_switch * 130;
  ans += exit * 1230;
  ans += map * 350;
  ans += unmap * 410;
  ans += in * 3200;
  ans += out * 2750;
  ans += fin * 2350;
  ans += fout * 2800;
  ans += zero * 150;
  ans += segv * 440;
  ans += segprot * 410;

  return ans;
}
