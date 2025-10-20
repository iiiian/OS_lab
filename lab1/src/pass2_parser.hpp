#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "helper.hpp"
#include "tokenizer.hpp"

struct ExternalSym {
  std::string name = "";
  bool used = false;
};

class Pass2Parser {
  std::shared_ptr<Tokenizer> ptokenizer;
  ModuleTable module_table;
  SymbolTable symbol_table;
  std::vector<ExternalSym> local_use_list;
  std::ostream& output = std::cout;
  int current_module = -1;
  bool finished_parsing = false;

  void parse_def_pair();
  void parse_def_pairs(size_t pair_num);
  void parse_def_list();
  void parse_use_symbols(size_t symbol_num);
  void parse_use_list();
  void parse_code_pair(size_t current_address);
  void parse_code_pairs(size_t code_count);
  void parse_program_text();

 public:
  Pass2Parser(std::shared_ptr<Tokenizer> ptokenizer,
              const ModuleTable& module_table, const SymbolTable& symbol_table);

  void parse();
};