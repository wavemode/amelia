#pragma once

#include "lexer/data/lexer_result.hpp"
#include "loader/data/loaded_module_layout.hpp"
#include "parser/data/parser_result.hpp"
#include "util/data/file_path.hpp"
#include "util/data/string.hpp"

namespace amelia {

struct LoadedModuleFile {
  FilePath path;
  String contents;
  LexerResult tokens;
  ParserResult ast;
  LoadedModuleLayout layout;
};

} // namespace amelia
