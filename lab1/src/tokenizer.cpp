#include "tokenizer.hpp"

#include <cstddef>
#include <fstream>

#include "helper.hpp"
#include "logger.hpp"

bool Tokenizer::is_strtok(const std::string &tok) const {
  if (tok.empty()) {
    return false;
  }

  if (!isalpha(tok[0])) {
    return false;
  }

  return true;
}

bool Tokenizer::is_inttok(const std::string &tok) const {
  if (tok.empty()) {
    return false;
  }

  for (auto c : tok) {
    if (!isdigit(c)) {
      return false;
    }
  }

  return true;
}

Tokenizer::Tokenizer(std::ifstream stream) : stream(std::move(stream)) {
  buf.reserve(buf_size);
}

void Tokenizer::reset() {
  stream.clear();
  stream.seekg(0, std::ios::beg);
  buf.clear();
  line_num = 1;
  line_offset = 0;
}

Token Tokenizer::get_token() {
  auto &lg = Logger::get();

  buf.clear();
  size_t tok_line_offset = 0;
  size_t tok_line_num = 0;
  // try extracting token from the stream
  while (stream.get(end_char)) {
    line_offset++;
    end_line_offset = line_offset;

    // new line
    if (end_char == '\n') {
      line_num++;
      line_offset = 0;
      lg.debug("new line discovered, current line = {}", line_num);
    }

    // delimiter
    if (end_char == '\n' || end_char == ' ' || end_char == '\t') {
      if (buf.empty()) {
        continue;
      }
      break;
    }

    // token char
    if (isalnum(end_char)) {
      if (buf.empty()) {
        tok_line_offset = line_offset;
        tok_line_num = line_num;
      }
      buf.push_back(end_char);
    }
  }

  // io error
  if ((!stream.eof()) && stream.fail()) {
    lg.critical("io error");
  }

  TokType tok_type;
  // no token left, reach eof
  if (buf.empty()) {
    tok_type = TokType::Eof;
    tok_line_num = (end_char == '\n') ? line_num - 1 : line_num;
    tok_line_offset = (end_char == '\n') ? end_line_offset : line_offset;
  }
  // string token
  else if (is_strtok(buf)) {
    tok_type = TokType::StrTok;
  }
  // int token
  else if (is_inttok(buf)) {
    tok_type = TokType::IntTok;
  }
  // unknown token type
  else {
    tok_type = TokType::Unknown;
    lg.error("token is neither a str tok nor a int tok");
  }

  return {tok_type, buf, tok_line_num, tok_line_offset};
}