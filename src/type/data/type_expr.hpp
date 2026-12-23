#pragma once
#include "expr/data/expression.hpp"

namespace amelia {

struct TypeExpr : Expression {
  Flex<Type> target_type = Flex<Type>::invalid();
};

} // namespace amelia
