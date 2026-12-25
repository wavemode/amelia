#include "module_type.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize ModuleType::serialize() const {
  Serialize result;
  result.set_object_name("ModuleType");

  for (const auto [item_name, item] : items) {
    String bracketed_name("[");
    bracketed_name.append(item_name);
    bracketed_name.append(']');
    result.add_object_field(move(bracketed_name), item->serialize());
  }

  return result;
}

} // namespace amelia
