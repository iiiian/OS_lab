#include "pass2_parser.hpp"

#include <format>

#include "helper.hpp"
#include "logger.hpp"
#include "tokenizer.hpp"

Pass2Parser::Pass2Parser(std::shared_ptr<Tokenizer> ptokenizer,
                         const ModuleTable& module_table,
                         const SymbolTable& symbol_table)
    : ptokenizer(ptokenizer),
      module_table(module_table),
      symbol_table(symbol_table) {}

void Pass2Parser::parse_def_pair() {
  ptokenizer->get_token();
  ptokenizer->get_token();
}

void Pass2Parser::parse_def_pairs(size_t pair_num) {
  for (size_t i = 0; i < pair_num; ++i) {
    parse_def_pair();
  }
}

void Pass2Parser::parse_def_list() {
  auto tok = ptokenizer->get_token();
  if (tok.type == TokType::Eof) {
    finished_parsing = true;
    return;
  }

  current_module++;

  // Some hack here
  // On x86-64 platform, size_t is 64 bit unsign int
  // which is the same as unsigned long on x86-64
  size_t def_count = std::stoul(tok.data);
  parse_def_pairs(def_count);
}

void Pass2Parser::parse_use_symbols(size_t symbol_num) {
  for (size_t i = 0; i < symbol_num; ++i) {
    auto tok = ptokenizer->get_token();
    local_use_list.emplace_back(tok.data, false);
  }
}

void Pass2Parser::parse_use_list() {
  local_use_list.clear();

  auto tok = ptokenizer->get_token();
  size_t use_count = std::stoul(tok.data);

  local_use_list.reserve(use_count);
  parse_use_symbols(use_count);
}

void Pass2Parser::parse_code_pair(size_t current_address) {
  auto& lg = Logger::get();

  // get instruction mode
  auto tok = ptokenizer->get_token();
  char ins_mode = tok.data[0];

  // decode opcode and operand
  tok = ptokenizer->get_token();
  size_t tok_len = tok.data.size();
  unsigned int opcode;
  unsigned int operand;
  std::string err_message = "";

  // read opcode and operand from token
  // as demonstrated in test 19, if opcode is illegal, skip the ins mode
  // based operand processing part.

  // illegal opcode
  if (tok_len > 4) {
    opcode = 9;
    operand = 999;
    err_message = "Error: Illegal opcode; treated as 9999";
    output << std::format("{:03d}: {:04d} {}\n", current_address,
                          1000 * opcode + operand, err_message);
    return;
  } else if (tok_len < 4) {
    opcode = 0;
    operand = atoi(tok.data.c_str());
  } else {
    opcode = atoi(tok.data.substr(0, 1).c_str());
    operand = atoi(tok.data.substr(1, 3).c_str());
  }
  // illegal operand
  if (operand >= 900) {
    operand = 999;
    err_message = "Error: Illegal immediate operand; treated as 999";
  }

  // process operand based on instruction mode
  switch (ins_mode) {
    case 'M':
      if (operand >= module_table.size()) {
        operand = 0;
        err_message = "Error: Illegal module operand ; treated as module=0";
      }
      operand = module_table[operand].min;
      break;
    case 'A':
      if (operand >= MACHINE_ADDR_SIZE) {
        operand = 0;
        err_message = "Error: Absolute address exceeds machine size; zero used";
      }
      break;
    case 'R':
      if (operand >= (module_table[current_module].max -
                      module_table[current_module].min)) {
        operand = 0;
        err_message =
            "Error: Relative address exceeds module size; relative zero used";
      }
      operand += module_table[current_module].min;
      break;
    case 'I':
      break;
    case 'E': {
      // find symbol name from local use list
      if (operand >= local_use_list.size()) {
        operand = module_table[current_module].min;
        err_message =
            "Error: External operand exceeds length of uselist; treated as "
            "relative=0";
        break;
      }

      local_use_list[operand].used = true;
      auto& symbol_name = local_use_list[operand].name;

      // get symbol addr from symbol table
      if (symbol_table.contains(symbol_name)) {
        auto& symbol_info = symbol_table[symbol_name];
        operand = symbol_info.addr;
        symbol_info.used = true;
      } else {
        operand = 0;
        err_message =
            std::format("Error: {} is not defined; zero used", symbol_name);
      }
    } break;
    default:
      lg.critical("unknown instruction mode in pass2");
  }

  output << std::format("{:03d}: {:04d}", current_address,
                        1000 * opcode + operand);

  if (!err_message.empty()) {
    output << " " << err_message;
  }
  output << "\n";
}

void Pass2Parser::parse_code_pairs(size_t pair_num) {
  size_t base_address = module_table[current_module].min;
  for (size_t i = 0; i < pair_num; ++i) {
    parse_code_pair(base_address + i);
  }
}

void Pass2Parser::parse_program_text() {
  auto tok = ptokenizer->get_token();
  size_t code_count = std::stoul(tok.data);

  // parse code pairs
  parse_code_pairs(code_count);
}

void Pass2Parser::parse() {
  // print symbol table
  output << "Symbol Table\n";
  for (auto& [name, info] : symbol_table) {
    output << name << "=" << info.addr;

    if (info.err == SymbolError::MultiDefined) {
      output << " Error: This variable is multiple times defined; first value "
                "used";
    }

    output << "\n";
  }

  // print memory map
  output << "\nMemory Map\n";

  // parse
  while (true) {
    parse_def_list();
    if (finished_parsing) {
      break;
    }
    parse_use_list();
    parse_program_text();

    for (size_t i = 0; i < local_use_list.size(); ++i) {
      auto& ext_sym = local_use_list[i];
      if (!ext_sym.used) {
        output << std::format(
            "Warning: Module {:d}: uselist[{:d}]={} was not used\n",
            current_module, i, ext_sym.name);
      }
    }
  }

  // print warnings
  for (auto& [name, info] : symbol_table) {
    if (!info.used) {
      output << std::format(
          "Warning: Module {:d}: {:s} was defined but never used\n",
          info.module, name);
    }
  }
}