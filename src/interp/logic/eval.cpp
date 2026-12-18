#include "eval.hpp"

#include "interp/data/value.hpp"
#include "literal/data/literal_expr.hpp"
#include "literal/logic/eval.hpp"
#include "sema/data/sema_context.hpp"
#include "util/data/flex.hpp"

namespace amelia {

Flex<Value> evaluate_expression(SemaContext &ctx, Scope &scope, const Expression &expr) {
  if (expr.is<LiteralExpr>()) {
    return eval_literal_expression(expr.as<LiteralExpr>());
  }

  throw_not_implemented();
}

} // namespace amelia
