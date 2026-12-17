#pragma once

#include "decl/data/declaration.hpp"

namespace amelia {

using NodeId = int32_t;

struct VariableDecl : Declaration {
  explicit VariableDecl(NodeId node_id) : node_id(node_id) {}

  NodeId node_id;
};

} // namespace amelia
