#pragma once

#include "loader/data/loaded_declaration_visibility.hpp"
#include "util/data/list.hpp"

namespace amelia {

using NodeId = int32_t;

struct LoadedModuleNameDecl {
  LoadedDeclarationVisibility visibility;
  List<NodeId> annotations;
};

} // namespace amelia
