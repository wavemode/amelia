#include "eval.hpp"

#include "const/data/constant_type.hpp"
#include "literal/data/literal_expr.hpp"

namespace amelia {

Flex<Value> eval_literal_expression(const LiteralExpr &expr) {
  return expr.type->as<ConstantType>().value;
}

} // namespace amelia
