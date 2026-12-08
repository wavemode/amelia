#pragma once

#include "loader/data/loaded_declaration_visibility.hpp"
#include "util/data/utility.hpp"

namespace amelia {

using NodeId = int32_t;

struct LoadedTopLevelDecl : public Dynamic {
  LoadedTopLevelDecl(
      List<NodeId> &&annotations, LoadedDeclarationVisibility &&visibility, NodeId node_id
  )
      : annotations(move(annotations)), visibility(move(visibility)), node_id(node_id) {}

  List<NodeId> annotations;
  LoadedDeclarationVisibility visibility;
  NodeId node_id;
};

} // namespace amelia
