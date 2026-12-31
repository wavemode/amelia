#include "main.hpp"

#include "bitint/data/bitint_type.hpp"
#include "builtin/data/builtin_type.hpp"
#include "builtin/logic/main.hpp"
#include "const/data/constant_type.hpp"
#include "const/logic/main.hpp"
#include "decl/data/declaration.hpp"
#include "decl/data/module_analysis_context.hpp"
#include "decl/logic/main.hpp"
#include "expr/data/identifier_expr.hpp"
#include "expr/logic/operators.hpp"
#include "expr/logic/types.hpp"
#include "literal/logic/build.hpp"
#include "loader/data/node_ref.hpp"
#include "parser/data/node_type.hpp"
#include "sema/data/sema_context.hpp"
#include "sema/data/type_error.hpp"
#include "type/data/type_type.hpp"
#include "type/logic/main.hpp"
#include "util/data/flex.hpp"
#include "util/data/serialize.hpp"

namespace amelia {

namespace {

Flex<Expression> build_identifier_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  String name(node);
  auto found_decl = lookup_decl(ctx, scope, name);
  if (!found_decl.has_value()) {
    // TODO: error message
    throw_unreachable();
  }
  auto &decl = *found_decl.value();
  auto result = emplace_flex<IdentifierExpr>();
  result->type = decl.type.value()->value().weak();
  result->name = move(name);
  result->node = node;
  return result;
}

Flex<Expression> build_as_expr(SemaContext &ctx, Scope &scope, NodeRef node) {
  throw_not_implemented();
}

} // namespace

Option<Flex<Expression>> try_coerce(Flex<Expression> expr, Type &from, Flex<Type> to) {
  if (unify_types(from, to)) {
    return expr;
  }

  if (from.is<ConstantType>()) {
    return try_coerce_const_type(move(expr), from.as<ConstantType>(), move(to));
  }

  if (from.is<BuiltinType>() || from.is<BitintType>()) {
    return try_coerce_builtin(move(expr), from, move(to));
  }

  throw_not_implemented();
}

Option<Flex<Expression>> try_coerce(Flex<Expression> expr, Flex<Type> to) {
  auto &expr_type = expr->type;
  return try_coerce(move(expr), expr_type, move(to));
}

Flex<Expression> require_coerce(Flex<Expression> expr, Flex<Type> target) {
  auto result = try_coerce(expr, target);
  if (result.has_value()) {
    return move(result.value());
  }

  const auto &error_location = expr->node.location();
  String error_message("Could not coerce expression of type '");
  expr->type->serialize().to_string(error_message);
  error_message.append("' to expected type '");
  target->serialize().to_string(error_message);
  error_message.append('\'');
  throw TypeError(error_location, move(error_message));
}

Flex<Expression> build_type_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  auto result = build_expression(ctx, scope, node);
  if (!result->type->is<TypeType>()) {
    // TODO: error message
    throw_unreachable();
  }
  return result;
}

Flex<Expression> build_expression(SemaContext &ctx, Scope &scope, NodeRef node) {
  switch (node.type()) {
  case NodeType::StringLiteralNode:
  case NodeType::NumberLiteralNode:
  case NodeType::CharLiteralNode:
  case NodeType::BooleanLiteralNode:
    return build_literal_expr(node);
  case NodeType::IdentifierNode:
    return build_identifier_expression(ctx, scope, node);
  case NodeType::BuiltinTypeNode:
    return build_builtin_type_expression(node);
  case NodeType::NegateExprNode:
    return build_unary_op_expression(ctx, scope, node);
  default:
    throw_not_implemented();
  }
}

} // namespace amelia