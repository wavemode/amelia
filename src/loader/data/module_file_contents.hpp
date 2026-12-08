#pragma once

#include "lexer/data/lexer_result.hpp"
#include "parser/data/parser_result.hpp"

namespace amelia {

struct ModuleFileContents {
  ModuleFileContents(String &&text_contents, LexerResult &&tokens, ParserResult &&ast)
      : text_contents(move(text_contents)), tokens(move(tokens)), ast(move(ast)) {}

  String text_contents;
  LexerResult tokens;
  ParserResult ast;
};

} // namespace amelia
