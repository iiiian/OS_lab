#include "cli_parser.hpp"

#include <unistd.h>

#include <stdexcept>

SchedulerType parse_scheduler_type(const char *para) {
  switch (*para) {
    case 'N':
      return SchedulerType::FIFO;
    case 'S':
      return SchedulerType::SSTF;
    case 'L':
      return SchedulerType::LOOK;
    case 'C':
      return SchedulerType::CLOOK;
    case 'F':
      return SchedulerType::FLOOK;
    default:
      throw std::runtime_error("unknown scheduler arg");
  }
}

InitParam parse_cli_args(int argc, char **argv) {
  InitParam init_para;

  // parse optional args
  int c;
  while ((c = getopt(argc, argv, "s:v:q:f:")) != -1) {
    switch (c) {
      case 's':
        init_para.scheduler_type = parse_scheduler_type(optarg);
        break;
      case 'v':
        init_para.verbose = true;
        break;
      case 'q':
        init_para.debug_queue = true;
        break;
      case 'f':
        init_para.debug_flook = true;
        break;
      default:
        throw std::runtime_error("unknown cli optional arg");
    }
  }

  // parse positional args
  if (argc - optind != 1) {
    throw std::runtime_error("program requires 1 positional args");
  }
  init_para.input_file_path = std::string(argv[optind]);

  return init_para;
}
