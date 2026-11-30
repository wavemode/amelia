#pragma once

#include "loaded_module_import_decl.hpp"
#include "loaded_module_item_def.hpp"
#include "loaded_module_name_decl.hpp"
#include "source/data/module_name.hpp"
#include "util/data/box.hpp"
#include "util/data/option.hpp"

namespace amelia {

struct LoadedModuleLayout {
  ModuleName name;
  Option<Box<LoadedModuleNameDecl>> name_decl;
  List<Box<LoadedModuleImportDecl>> imports;
  List<Box<LoadedModuleItemDef>> items;
};

} // namespace amelia
