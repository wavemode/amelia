#pragma once

#include "expr/data/expression.hpp"

namespace amelia {

struct BuiltinCoerceExpr : Expression {
  Flex<Expression> expr = Flex<Expression>::invalid();

  Serialize serialize() const override;
};

} // namespace amelia
