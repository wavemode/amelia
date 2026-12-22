#include "build.hpp"

#include "expr/data/expression.hpp"
#include "literal/logic/build.hpp"

#include "expr/data/identifier_expr.hpp"
#include "loader/data/node_ref.hpp"
#include "sema/data/declaration.hpp"
#include "sema/logic/scopes.hpp"

namespace amelia {

namespace {

Flex<Expression> build_identifier_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  auto name = String(node);
  auto &decl = lookup_decl(ctx, scope, name);
  auto result = emplace_flex<IdentifierExpr>();
  result->type = decl.type.value()->value().weak();
  result->name = move(name);
  return result;
}

} // namespace

Flex<Expression> build_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  switch (node.type()) {
  case NodeType::StringLiteralNode:
  case NodeType::NumberLiteralNode:
  case NodeType::CharLiteralNode:
  case NodeType::BooleanLiteralNode:
    return build_literal_expr(node);
  case NodeType::IdentifierNode:
    return build_identifier_expression(ctx, scope, node);
  default:
    throw_not_implemented();
  }
}

} // namespace amelia
