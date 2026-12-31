#include "builtin/data/builtin_type_expr.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize BuiltinTypeExpr::serialize() const {
  Serialize result;
  result.set_object_name("BuiltinTypeExpr");
  result.add_object_field("type", type->serialize());
  return result;
}

} // namespace amelia
