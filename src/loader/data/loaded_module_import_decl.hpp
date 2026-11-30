#pragma once

#include "loader/data/loaded_declaration_visibility.hpp"
#include "loader/data/loaded_module_import_item.hpp"
#include "parser/interfaces/abstract_node_repository.hpp"
#include "util/data/box.hpp"
#include "util/data/option.hpp"

namespace amelia {

struct LoadedModuleImportDecl {
  ModuleName module_name;
  Option<List<Box<LoadedModuleImportItem>>> items;
  Option<String> alias;
  LoadedDeclarationVisibility visibility;
  List<NodeId> annotations;
};

} // namespace amelia
