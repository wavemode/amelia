#include "eval.hpp"

#include "builtin/data/builtin_coerce_expr.hpp"
#include "const/data/const_coerce_expr.hpp"
#include "const/data/constant_type.hpp"
#include "decl/logic/main.hpp"
#include "expr/data/identifier_expr.hpp"
#include "expr/data/unary_op_expr.hpp"
#include "interp/data/value.hpp"
#include "interp/logic/operators.hpp"
#include "interp/logic/util.hpp"
#include "literal/data/literal_expr.hpp"
#include "util/data/flex.hpp"
#include "util/data/option.hpp"
#include "util/data/ref.hpp"

namespace amelia {

namespace {

Flex<Value> eval_identifier_expression(SemaContext &ctx, Scope &scope, const IdentifierExpr &expr) {
  auto found_decl = lookup_decl(ctx, scope, expr.name);
  if (!found_decl.has_value()) {
    // TODO: error message
    throw_unreachable();
  }

  auto &decl = *found_decl.value();
  typecheck_decl(ctx, decl);
  auto value = get_decl_value(decl);

  if (!value.has_value()) {
    // TODO: error message
    throw_unreachable();
  }

  auto &result = value.value();

  if (is_unknown_value(result)) {
    // TODO: error message
    throw_unreachable();
  }

  return result;
}

Flex<Value> eval_literal_expression(const LiteralExpr &expr) {
  return expr.type->as<ConstantType>().value;
}

Flex<Value> raw_evaluate_expression(SemaContext &ctx, Scope &scope, const Expression &expr) {
  if (expr.is<LiteralExpr>()) {
    return eval_literal_expression(expr.as<LiteralExpr>());
  } else if (expr.is<IdentifierExpr>()) {
    return eval_identifier_expression(ctx, scope, expr.as<IdentifierExpr>());
  } else if (expr.is<BuiltinCoerceExpr>()) {
    return evaluate_expression(ctx, scope, expr.as<BuiltinCoerceExpr>().expr);
  } else if (expr.is<ConstCoerceExpr>()) {
    return expr.as<ConstCoerceExpr>().expr->type->as<ConstantType>().value;
  } else if (expr.is<UnaryOperatorExpr>()) {
    auto &unary_op_expr = expr.as<UnaryOperatorExpr>();
    return apply_unary_op_to_value(
        evaluate_expression(ctx, scope, unary_op_expr.expr), unary_op_expr.kind
    );
  } else {
    throw_not_implemented();
  }
}

} // namespace

Flex<Value> evaluate_expression(SemaContext &ctx, Scope &scope, const Expression &expr) {
  return value_with_type(raw_evaluate_expression(ctx, scope, expr), expr.type);
}

bool values_equal(const Value &a, const Value &b) { throw_not_implemented(); }

} // namespace amelia
