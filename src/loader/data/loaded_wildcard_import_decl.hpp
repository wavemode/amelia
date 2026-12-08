#pragma once

#include "loader/data/loaded_import_decl.hpp"
#include "util/data/set.hpp"

namespace amelia {

struct LoadedWildcardImportDecl : LoadedImportDecl {
  LoadedWildcardImportDecl(LoadedImportDecl &&base, Set<String> &&hidden_items)
      : LoadedImportDecl(move(base)), hidden_items(move(hidden_items)) {}

  Set<String> hidden_items;
};
} // namespace amelia
