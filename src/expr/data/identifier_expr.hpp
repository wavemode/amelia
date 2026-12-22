#pragma once

#include "expr/data/expression.hpp"
#include "util/data/string.hpp"

namespace amelia {

struct IdentifierExpr : Expression {
  String name;
};

} // namespace amelia
