#include "operators.hpp"

#include "bitint/data/bitint_type.hpp"
#include "builtin/data/builtin_type.hpp"
#include "builtin/logic/main.hpp"
#include "const/data/constant_type.hpp"
#include "const/logic/main.hpp"
#include "expr/data/unary_op_expr.hpp"
#include "expr/data/unary_op_kind.hpp"
#include "expr/logic/main.hpp"
#include "loader/data/node_ref.hpp"
#include "util/data/flex.hpp"

namespace amelia {

namespace {

Flex<Expression> build_unary_op_expression(
    SemaContext &ctx, Scope &scope, NodeRef op_node, NodeRef expr_node, UnaryOperatorKind op_kind
) {
  auto expr = build_expression(ctx, scope, expr_node);
  auto result_type = apply_unary_op(expr->type, op_kind);

  if (!result_type.has_value()) {
    // TODO: error message
    throw_unreachable();
  }

  auto result = emplace_flex<UnaryOperatorExpr>();
  result->expr = move(expr);
  result->type = move(result_type.value());
  result->node = op_node;
  result->kind = op_kind;
  return result;
}

} // namespace

Option<Flex<Type>> apply_unary_op(Flex<Type> type, UnaryOperatorKind op_kind) {
  if (type->is<BuiltinType>() || type->is<BitintType>()) {
    if (can_apply_unary_op_to_builtin(type, op_kind)) {
      return type;
    }
    return {};
  }

  if (type->is<ConstantType>()) {
    return apply_unary_op_to_const(move(type), op_kind);
  }

  return {};
}

Flex<Expression> build_unary_op_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  switch (node.type()) {
  case NodeType::NegateExprNode:
    return build_unary_op_expression(
        ctx, scope, node, node.get(node.as<NegateExprNode>().expr), UnaryOperatorKind::Negate
    );
  default:
    throw_unreachable();
  }
}

} // namespace amelia
