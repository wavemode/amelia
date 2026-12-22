#include "global_var_item.hpp"

#include "const/data/constant_type.hpp"
#include "util/data/serialize.hpp"

namespace amelia {

Serialize GlobalVarItem::serialize() const {
  Serialize result;
  result.set_object_name("GlobalVarItem");

  result.add_object_field("kind", serialize_variable_kind(kind));
  if (type.has_value()) {
    result.add_object_field("type", type.value()->serialize());
  }
  if (value.has_value()) {
    result.add_object_field("value", value.value()->serialize());
  }

  return result;
}

} // namespace amelia
