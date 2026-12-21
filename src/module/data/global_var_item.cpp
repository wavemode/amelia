#include "global_var_item.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize GlobalVarItem::serialize() const {
  Serialize result;
  result.set_object_name("GlobalVarItem");

  result.add_object_field("kind", serialize_variable_kind(kind));
  if (value.has_value()) {
    result.add_object_field("value", value.value()->serialize());
  }

  return result;
}

} // namespace amelia
