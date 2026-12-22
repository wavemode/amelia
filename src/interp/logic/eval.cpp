#include "eval.hpp"

#include "expr/data/identifier_expr.hpp"
#include "interp/data/value.hpp"
#include "literal/data/literal_expr.hpp"
#include "module/data/global_var_item.hpp"
#include "sema/data/global_var_decl.hpp"
#include "sema/data/sema_context.hpp"
#include "sema/logic/scopes.hpp"
#include "sema/logic/typecheck.hpp"
#include "util/data/flex.hpp"

namespace amelia {

namespace {

Flex<Value> eval_identifier_expression(SemaContext &ctx, Scope &scope, const IdentifierExpr &expr) {
  auto &decl = lookup_decl(ctx, scope, expr.name);

  if (decl.is<GlobalVarDecl>()) {
    auto &global_var_decl = decl.as<GlobalVarDecl>();
    typecheck_top_level_decl(ctx, global_var_decl.ctx.value(), global_var_decl.node);
    return global_var_decl.var.value()->value.value();
  }

  throw_not_implemented();
}

Flex<Value> eval_literal_expression(const LiteralExpr &expr) { return expr.value; }

} // namespace

Flex<Value> evaluate_expression(SemaContext &ctx, Scope &scope, const Expression &expr) {
  if (expr.is<LiteralExpr>()) {
    return eval_literal_expression(expr.as<LiteralExpr>());
  } else if (expr.is<IdentifierExpr>()) {
    return eval_identifier_expression(ctx, scope, expr.as<IdentifierExpr>());
  }

  throw_not_implemented();
}

} // namespace amelia
