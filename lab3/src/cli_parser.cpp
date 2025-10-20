#include "cli_parser.hpp"

#include <unistd.h>

#include <cstdlib>
#include <iostream>
#include <stdexcept>

PageReplacerType parse_algo(const char *para) {
  switch (*para) {
    case 'f':
      return PageReplacerType::FIFO;
    case 'r':
      return PageReplacerType::Random;
    case 'c':
      return PageReplacerType::Clock;
    case 'e':
      return PageReplacerType::NRU;
    case 'a':
      return PageReplacerType::Aging;
    case 'w':
      return PageReplacerType::WorkingSet;
    default:
      throw std::runtime_error("unknown page replacement algorithm arg");
  }
}

void parse_option(const char *para, InitParam &init_para) {
  for (auto pc = para; *pc != '\0'; pc++) {
    switch (*pc) {
      case 'O':
        init_para.GenOut = true;
        break;
      case 'P':
        init_para.GenPageTable = true;
        break;
      case 'F':
        init_para.GenFrameTable = true;
        break;
      case 'S':
        init_para.GenStatistic = true;
        break;
      case 'x':
        init_para.DebugPageTable = true;
        break;
      case 'y':
        init_para.DebugAllPageTable = true;
        break;
      case 'f':
        init_para.DebugFrameTable = true;
        break;
      default:
        std::cout << "arg " << *pc << "\n";
        throw std::runtime_error("unknown option arg");
    }
  }
}

InitParam parse_cli_args(int argc, char **argv) {
  InitParam init_para;

  // parse optional args
  int c;
  while ((c = getopt(argc, argv, "f:a:o:")) != -1) {
    switch (c) {
      case 'f':
        init_para.frame_num = atol(optarg);
        break;
      case 'a':
        init_para.page_repl_algo = parse_algo(optarg);
        break;
      case 'o':
        parse_option(optarg, init_para);
        break;
      default:
        throw std::runtime_error("unknown cli optional arg");
    }
  }

  // parse positional args
  if (argc - optind != 2) {
    throw std::runtime_error("program requires 2 positional args");
  }
  init_para.input_file_path = std::string(argv[optind + 0]);
  init_para.rand_file_path = std::string(argv[optind + 1]);

  return init_para;
}
