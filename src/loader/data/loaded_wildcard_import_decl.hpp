#pragma once

#include "loader/data/loaded_import_decl.hpp"
#include "util/data/option.hpp"

namespace amelia {

struct LoadedWildcardImportDecl : LoadedImportDecl {
  LoadedWildcardImportDecl(LoadedImportDecl &&base, List<String> &&hidden_items)
      : LoadedImportDecl(move(base)), hidden_items(move(hidden_items)) {}

  List<String> hidden_items;
};
} // namespace amelia
