#pragma once

#include "loader/data/loaded_module_body.hpp"
#include "loader/data/loaded_module_name_decl.hpp"
#include "util/data/option.hpp"

namespace amelia {

struct LoadedTopLevelModuleBody : LoadedModuleBody {
  LoadedTopLevelModuleBody(LoadedModuleBody &&base, Option<Box<LoadedModuleNameDecl>> &&name_decl)
      : LoadedModuleBody(move(base)), name_decl(move(name_decl)) {}

  Option<Box<LoadedModuleNameDecl>> name_decl;
};

} // namespace amelia
