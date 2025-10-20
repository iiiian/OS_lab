#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <vector>

enum class TokType { StrTok, IntTok, Eof, Unknown };

struct Token {
  TokType type;
  std::string data;
  size_t line_num;
  size_t line_offset;
};

// range [min, max)
struct Range {
  size_t min = 0;
  size_t max = 0;
};

enum class SymbolError {
  NoError,
  MultiDefined,
};

struct SymbolInfo {
  size_t addr = 0;
  size_t module = 0;
  SymbolError err = SymbolError::NoError;
  bool used = false;
};

using ModuleTable = std::vector<Range>;
using SymbolTable = std::map<std::string, SymbolInfo>;

const size_t MACHINE_ADDR_SIZE = 512;
const size_t MAX_INT_TOK = 1073741824;  // 2^30

enum class ParseError {
  TOO_MANY_DEF_IN_MODULE,
  TOO_MANY_USE_IN_MODULE,
  TOO_MANY_INSTR,
  NUM_EXPECTED,
  SYM_EXPECTED,
  MARIE_EXPECTED,
  SYM_TOO_LONG
};

void parse_error(ParseError err, size_t line_num, size_t line_offset);
void expect_sym_tok(Token tok);
void expect_int_tok(Token tok);
void expect_marie_tok(Token tok);
