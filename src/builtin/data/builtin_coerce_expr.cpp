#include "builtin_coerce_expr.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize BuiltinCoerceExpr::serialize() const {
  Serialize result;
  result.set_object_name("BuiltinCoerceExpr");
  result.add_object_field("type", expr->type->serialize());
  result.add_object_field("expr", expr->serialize());
  return result;
}

} // namespace amelia
