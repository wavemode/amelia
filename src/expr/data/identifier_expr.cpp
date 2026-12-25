#include "identifier_expr.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize IdentifierExpr::serialize() const {
  Serialize result;
  result.set_object_name("IdentifierExpr");
  result.add_object_field(name, Serialize::quoted(name));
  return result;
}

} // namespace amelia
