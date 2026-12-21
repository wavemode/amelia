#include "module_type.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize ModuleType::serialize() const {
  Serialize result;
  result.set_object_name("ModuleType");

  for (const auto [item_name, item] : items) {
    result.add_object_field(item_name, item->serialize());
  }

  return result;
}

} // namespace amelia
