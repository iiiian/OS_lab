#include "request_reader.hpp"

#include <cstdio>
#include <string>

#include "helper.hpp"

RequestReader::RequestReader(std::ifstream stream) {
  this->stream = std::move(stream);
}

std::optional<BIORequest> RequestReader::get_request() {
  static int idx = 0;
  static std::string line;

  if (!get_valid_line(stream, line)) {
    return std::nullopt;
  }

  BIORequest request;
  sscanf(line.c_str(), "%u %u", &request.time, &request.track);
  request.idx = idx;
  idx++;
  return request;
}

std::deque<BIORequest> RequestReader::get_all_requests() {
  std::deque<BIORequest> requests;
  while (auto req = get_request()) {
    requests.emplace_back(std::move(*req));
  }

  return requests;
}
