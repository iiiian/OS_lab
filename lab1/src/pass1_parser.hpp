#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "helper.hpp"
#include "tokenizer.hpp"

class Pass1Parser {
  std::shared_ptr<Tokenizer> ptokenizer;
  ModuleTable module_table;
  SymbolTable symbol_table;
  std::vector<std::pair<std::string, SymbolInfo>> local_symbols;
  std::ostream& output = std::cout;
  bool finished_parsing = false;

  void parse_def_pair();
  void parse_def_pairs(size_t pair_num);
  void parse_def_list();
  void parse_use_symbols(size_t symbol_num);
  void parse_use_list();
  void parse_code_pair();
  void parse_code_pairs(size_t code_count);
  void parse_program_text();

 public:
  Pass1Parser(std::shared_ptr<Tokenizer> ptokenizer);

  void parse();
  const ModuleTable& get_module_table();
  const SymbolTable& get_symbol_table();
};