#include "pass1_parser.hpp"

#include <cstddef>
#include <format>
#include <string>

#include "debug_helper.hpp"
#include "helper.hpp"
#include "logger.hpp"

void Pass1Parser::parse_def_pair() {
  auto& lg = Logger::get();

  auto tok = ptokenizer->get_token();
  lg.debug("expect def pair symbol, {}", format_token(tok));
  expect_sym_tok(tok);
  std::string symbol = tok.data;

  tok = ptokenizer->get_token();
  lg.debug("expect def pair address, {}", format_token(tok));
  expect_int_tok(tok);
  size_t addr = std::stoul(tok.data);

  // record symbol address
  local_symbols.push_back(
      std::make_pair(symbol, SymbolInfo{addr, 0, SymbolError::NoError, false}));
}

void Pass1Parser::parse_def_pairs(size_t pair_num) {
  auto& lg = Logger::get();

  lg.debug("start parsing {} def pairs", pair_num);
  for (size_t i = 0; i < pair_num; ++i) {
    lg.debug("pair number {}", i);
    parse_def_pair();
  }
}

void Pass1Parser::parse_def_list() {
  auto& lg = Logger::get();

  local_symbols.clear();

  auto tok = ptokenizer->get_token();
  if (tok.type == TokType::Eof) {
    finished_parsing = true;
    return;
  }

  lg.debug("expect def count, {}", format_token(tok));
  expect_int_tok(tok);

  // Some hack here
  // On x86-64 platform, size_t is 64 bit unsign int
  // which is the same as unsigned long on x86-64
  size_t def_count = std::stoul(tok.data);
  if (def_count > 16) {
    parse_error(ParseError::TOO_MANY_DEF_IN_MODULE, tok.line_num,
                tok.line_offset);
  }
  parse_def_pairs(def_count);
}

void Pass1Parser::parse_use_symbols(size_t symbol_num) {
  auto& lg = Logger::get();

  lg.debug("start parsing {} use symbol", symbol_num);
  for (size_t i = 0; i < symbol_num; ++i) {
    auto tok = ptokenizer->get_token();
    lg.debug("expect use symbol {}, {}", i, format_token(tok));
    expect_sym_tok(tok);
  }
}

void Pass1Parser::parse_use_list() {
  auto& lg = Logger::get();

  auto tok = ptokenizer->get_token();
  lg.debug("expect use count, {}", format_token(tok));
  expect_int_tok(tok);

  size_t use_count = std::stoul(tok.data);
  if (use_count > 16) {
    parse_error(ParseError::TOO_MANY_USE_IN_MODULE, tok.line_num,
                tok.line_offset);
  }
  parse_use_symbols(use_count);
}

void Pass1Parser::parse_code_pair() {
  auto& lg = Logger::get();

  auto tok = ptokenizer->get_token();
  lg.debug("expect instruction mode, {}", format_token(tok));
  expect_marie_tok(tok);

  tok = ptokenizer->get_token();
  lg.debug("expect instruction, {}", format_token(tok));
  expect_int_tok(tok);
}

void Pass1Parser::parse_code_pairs(size_t pair_num) {
  auto& lg = Logger::get();

  lg.debug("start parsing {} code pairs", pair_num);
  for (size_t i = 0; i < pair_num; ++i) {
    lg.debug("pair number {}", pair_num);
    parse_code_pair();
  }
}

void Pass1Parser::parse_program_text() {
  auto& lg = Logger::get();

  auto tok = ptokenizer->get_token();
  lg.debug("expect code count, {}", format_token(tok));
  expect_int_tok(tok);

  size_t code_count = std::stoul(tok.data);
  // record module address range
  size_t module_addr_min = module_table.empty() ? 0 : module_table.back().max;
  Range m_addr_range = {module_addr_min, module_addr_min + code_count};
  module_table.push_back(m_addr_range);

  // check max addr is inside machine limit
  if (m_addr_range.max >= MACHINE_ADDR_SIZE) {
    parse_error(ParseError::TOO_MANY_INSTR, tok.line_num, tok.line_offset);
  }

  // validate module symbol
  for (auto& [name, info] : local_symbols) {
    // calc absolute addr
    info.addr += m_addr_range.min;
    info.module = module_table.size() - 1;

    // symbol already defined in another module
    if (symbol_table.contains(name)) {
      info.err = SymbolError::MultiDefined;
    }

    // relative symbol address exceed module
    if (info.addr >= m_addr_range.max) {
      if (info.err == SymbolError::MultiDefined) {
        output << std::format("Warning: Module {}: {} redefinition ignored\n",
                              module_table.size() - 1, name);
      } else {
        output << std::format(
            "Warning: Module {}: {}={} valid=[0..{}] assume zero relative\n",
            module_table.size() - 1, name, info.addr - m_addr_range.min,
            code_count - 1);
      }

      info.addr = m_addr_range.min;
    }

    // merge symbol to main table
    if (symbol_table.contains(name)) {
      // preserve the value of first definition in another module
      symbol_table[name].err = SymbolError::MultiDefined;
    } else {
      symbol_table[name] = info;
    }
  }

  // parse code pairs
  parse_code_pairs(code_count);
}

Pass1Parser::Pass1Parser(std::shared_ptr<Tokenizer> ptokenizer)
    : ptokenizer(ptokenizer) {}

void Pass1Parser::parse() {
  auto& lg = Logger::get();

  while (true) {
    lg.info("start parsing def list");
    parse_def_list();
    if (finished_parsing) {
      break;
    }
    lg.info("start parsing use list");
    parse_use_list();
    lg.info("start parsing program text");
    parse_program_text();
  }

  // std::cout << "--------------------module addr--------------------\n";
  // for (auto& r : module_table) {
  //   std::cout << "( " << r.min << ", " << r.max << " )\n";
  // }
  // std::cout << "--------------------symbol addr--------------------\n";
  // for (auto& p : symbol_table) {
  //   std::cout << std::format("{}: adddr = {}, err = {}", p.first,
  //   p.second.addr,
  //                            int(p.second.err))
  //             << "\n";
  // }
}

const ModuleTable& Pass1Parser::get_module_table() { return module_table; }

const SymbolTable& Pass1Parser::get_symbol_table() { return symbol_table; }