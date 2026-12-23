#pragma once
#include "expr/data/expression.hpp"

namespace amelia {

struct BuiltinCoerceExpr : Expression {
  Flex<Expression> expr = Flex<Expression>::invalid();
};

} // namespace amelia
