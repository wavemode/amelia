#pragma once

#include "loader/data/loaded_declaration_visibility.hpp"
#include "util/data/box.hpp"
#include "util/data/list.hpp"
#include "util/data/option.hpp"
#include "util/data/string.hpp"

namespace amelia {

using NodeId = int32_t;

struct LoadedModuleLayout;

struct LoadedModuleItemDef {
  List<String> names;
  Option<NodeId> node_id;
  Option<LoadedDeclarationVisibility> visibility;
  List<NodeId> annotations;
  Option<Box<LoadedModuleLayout>> submodule;

  ~LoadedModuleItemDef();
};

} // namespace amelia
