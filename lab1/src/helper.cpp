#include "helper.hpp"

#include <format>
#include <iostream>
#include <string>

void parse_error(ParseError err, size_t line_num, size_t line_offset) {
  std::string err_str = "";
  switch (err) {
    case ParseError::TOO_MANY_DEF_IN_MODULE:
      err_str = "TOO_MANY_DEF_IN_MODULE";
      break;
    case ParseError::TOO_MANY_USE_IN_MODULE:
      err_str = "TOO_MANY_USE_IN_MODULE";
      break;
    case ParseError::TOO_MANY_INSTR:
      err_str = "TOO_MANY_INSTR";
      break;
    case ParseError::NUM_EXPECTED:
      err_str = "NUM_EXPECTED";
      break;
    case ParseError::SYM_EXPECTED:
      err_str = "SYM_EXPECTED";
      break;
    case ParseError::MARIE_EXPECTED:
      err_str = "MARIE_EXPECTED";
      break;
    case ParseError::SYM_TOO_LONG:
      err_str = "SYM_TOO_LONG";
      break;
  }

  std::cout << std::format("Parse Error line {} offset {}: {}\n", line_num,
                           line_offset, err_str);
  exit(1);
}

void expect_sym_tok(Token tok) {
  if (tok.type != TokType::StrTok) {
    parse_error(ParseError::SYM_EXPECTED, tok.line_num, tok.line_offset);
  }

  if (tok.data.size() > 16) {
    parse_error(ParseError::SYM_TOO_LONG, tok.line_num, tok.line_offset);
  }
}

void expect_int_tok(Token tok) {
  if (tok.type != TokType::IntTok) {
    parse_error(ParseError::NUM_EXPECTED, tok.line_num, tok.line_offset);
  }

  size_t val = std::stoul(tok.data);
  if (val >= MAX_INT_TOK) {
    parse_error(ParseError::NUM_EXPECTED, tok.line_num, tok.line_offset);
  }
}

void expect_marie_tok(Token tok) {
  if (tok.data != "M" && tok.data != "A" && tok.data != "R" &&
      tok.data != "I" && tok.data != "E") {
    parse_error(ParseError::MARIE_EXPECTED, tok.line_num, tok.line_offset);
  }
}
