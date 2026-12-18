#include "builder.hpp"

#include "expr/data/expression.hpp"
#include "literal/logic/builder.hpp"
#include "loader/data/node_ref.hpp"

namespace amelia {

Flex<Expression> build_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  switch (node.type()) {
  case NodeType::StringLiteralNode:
  case NodeType::NumberLiteralNode:
  case NodeType::CharLiteralNode:
  case NodeType::BooleanLiteralNode:
    return build_literal_expr(node);
  default:
    throw_not_implemented();
  }
}

} // namespace amelia
