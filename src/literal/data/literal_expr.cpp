#include "literal_expr.hpp"

#include "const/data/constant_type.hpp"
#include "util/data/serialize.hpp"

namespace amelia {

Serialize LiteralExpr::serialize() const {
  Serialize result;
  result.set_object_name("LiteralExpr");
  result.add_object_field("value", type->as<ConstantType>().value->serialize());
  return result;
}

} // namespace amelia
