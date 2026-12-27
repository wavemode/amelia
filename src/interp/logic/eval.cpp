#include "eval.hpp"

#include "builtin/data/builtin_coerce_expr.hpp"
#include "const/data/const_coerce_expr.hpp"
#include "const/data/constant_type.hpp"
#include "decl/data/global_var_decl.hpp"
#include "decl/data/module_analysis_context.hpp"
#include "expr/data/identifier_expr.hpp"
#include "interp/data/value.hpp"
#include "literal/data/literal_expr.hpp"
#include "module/data/global_var_item.hpp"
#include "util/data/flex.hpp"

namespace amelia {

namespace {

Flex<Value> eval_identifier_expression(SemaContext &ctx, Scope &scope, const IdentifierExpr &expr) {
  throw_not_implemented();
}

Flex<Value> eval_literal_expression(const LiteralExpr &expr) {
  return expr.type->as<ConstantType>().value;
}

Option<Ref<Flex<Value>>> get_existing_value(Declaration &decl) {
  if (decl.is<GlobalVarDecl>()) {
    auto &val = decl.as<GlobalVarDecl>().var.value()->value;
    if (val.has_value()) {
      return val.value();
    }
    return {};
  }

  throw_not_implemented();
}

void assign_value(Declaration &decl, Flex<Value> value) {
  if (decl.is<GlobalVarDecl>()) {
    decl.as<GlobalVarDecl>().var.value()->value = move(value);
  } else {
    throw_not_implemented();
  }
}

void assign_unknown_value(Declaration &decl) { assign_value(decl, make_unknown_value()); }

void error_if_unknown_value(Declaration &decl) {
  auto existing_value = get_existing_value(decl);
  if (existing_value.has_value() && is_unknown_value(**existing_value.value())) {
    // TODO: error message
    throw_not_implemented();
  }
}

} // namespace

bool decl_has_value(Declaration &decl) { return get_existing_value(decl).has_value(); }

Flex<Value> evaluate_expression(SemaContext &ctx, Scope &scope, const Expression &expr) {
  if (expr.is<LiteralExpr>()) {
    return eval_literal_expression(expr.as<LiteralExpr>());
  } else if (expr.is<IdentifierExpr>()) {
    return eval_identifier_expression(ctx, scope, expr.as<IdentifierExpr>());
  } else if (expr.is<BuiltinCoerceExpr>()) {
    return evaluate_expression(ctx, scope, expr.as<BuiltinCoerceExpr>().expr);
  } else if (expr.is<ConstCoerceExpr>()) {
    return expr.as<ConstCoerceExpr>().expr->type->as<ConstantType>().value;
  }

  throw_not_implemented();
}

void evaluate_expr_for_decl(SemaContext &ctx, Declaration &decl) {
  if (decl_has_value(decl)) {
    return;
  }

  error_if_unknown_value(decl);
  assign_unknown_value(decl);

  if (decl.is<GlobalVarDecl>()) {
    auto &global_var_decl = decl.as<GlobalVarDecl>();
    global_var_decl.var.value()->value = evaluate_expression(
        ctx, global_var_decl.ctx.value()->root_scope, global_var_decl.expr.value()
    );
  } else {
    throw_not_implemented();
  }
}

bool values_equal(const Value &a, const Value &b) { throw_not_implemented(); }

} // namespace amelia
