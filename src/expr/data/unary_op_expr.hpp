#pragma once

#include "expr/data/expression.hpp"
#include "expr/data/unary_op_kind.hpp"

namespace amelia {

struct UnaryOperatorExpr : Expression {
  Flex<Expression> expr = Flex<Expression>::invalid();
  UnaryOperatorKind kind = UnaryOperatorKind::Negate;

  Serialize serialize() const override;
};

} // namespace amelia
