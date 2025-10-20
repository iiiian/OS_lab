#include "debug_helper.hpp"

#include <format>

std::string format_token(const Token &tok) {
  std::string tok_type_name;
  switch (tok.type) {
    case TokType::Eof:
      tok_type_name = "Eof";
      break;
    case TokType::StrTok:
      tok_type_name = "StrTok";
      break;
    case TokType::IntTok:
      tok_type_name = "IntTok";
      break;
    case TokType::Unknown:
      tok_type_name = "Unknown";
  }

  return std::format(
      "Token (type = {}, data = {}, line num = {}, line offset = {})",
      tok_type_name, tok.data, tok.line_num, tok.line_offset);
}