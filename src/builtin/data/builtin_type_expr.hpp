#pragma once

#include "expr/data/expression.hpp"

namespace amelia {

struct BuiltinTypeExpr : Expression {
  Serialize serialize() const override;
};

} // namespace amelia
