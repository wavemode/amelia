#include "sema_result.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize SemaResult::serialize() const {
  Serialize result;
  result.set_object_name("SemaResult");

  for (auto [module_name, module_type] : modules) {
    String rendered_module_name("[");
    module_name.to_string(rendered_module_name);
    rendered_module_name.append(']');
    result.add_object_field(rendered_module_name, module_type->serialize());
  }

  return result;
}

} // namespace amelia
