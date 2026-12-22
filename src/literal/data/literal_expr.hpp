#pragma once

#include "expr/data/expression.hpp"

namespace amelia {

struct LiteralExpr : Expression {
  Flex<Value> value = Flex<Value>::invalid();
};

} // namespace amelia
