#pragma once

#include "decl/data/declaration.hpp"
#include "expr/data/expression.hpp"
#include "interp/data/value.hpp"
#include "loader/data/node_ref.hpp"
#include "variable_kind.hpp"

namespace amelia {

struct GlobalVarDecl : Declaration {
  NodeRef node;
  Option<Flex<Expression>> initializer;
  Option<Flex<Value>> value;
  VariableKind kind = VariableKind::Let;
};

} // namespace amelia
