#include <memory>
#include <string>

#include "logger.hpp"
#include "pass1_parser.hpp"
#include "pass2_parser.hpp"
#include "tokenizer.hpp"

std::string parse_cli(int argc, char *argv[]) {
  auto &lg = Logger::get();

  if (argc != 2) {
    lg.critical("argument number is not 2");
  }

  return std::string(argv[1]);
}

int main(int argc, char *argv[]) {
  Logger &lg = Logger::get();

  // parse cli args
  std::string in_path;
  try {
    in_path = parse_cli(argc, argv);
  } catch (const std::exception &e) {
    lg.critical(e);
  }

  // file io read
  std::ifstream in_file(in_path);
  if (!in_file.is_open()) {
    lg.critical("fail to open file");
  }

  auto ptokenizer = std::make_shared<Tokenizer>(std::move(in_file));

  Pass1Parser p1(ptokenizer);
  p1.parse();
  lg.info("pass 1 parsing complete\n\n");

  auto module_table = p1.get_module_table();
  auto symbol_table = p1.get_symbol_table();

  ptokenizer->reset();

  Pass2Parser p2(ptokenizer, module_table, symbol_table);
  p2.parse();
  lg.info("pass 2 parsing complete");

  return 0;
}
