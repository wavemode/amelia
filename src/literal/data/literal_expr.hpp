#pragma once

#include "expr/data/expression.hpp"

namespace amelia {

struct LiteralExpr : Expression {
  Serialize serialize() const override;
};

} // namespace amelia
