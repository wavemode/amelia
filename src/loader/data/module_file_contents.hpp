#pragma once

#include "lexer/data/lexer_result.hpp"
#include "parser/data/parser_result.hpp"
#include "source/data/module_name.hpp"
#include "util/data/string.hpp"

namespace amelia {

struct ModuleFileContents {
  ModuleName module_name;
  String text_contents;
  LexerResult tokens;
  ParserResult ast;
};

} // namespace amelia
