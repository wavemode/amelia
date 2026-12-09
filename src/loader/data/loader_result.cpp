#include "loader_result.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize serialize_loader_result(const LoaderResult &loader_result) {
  Serialize result;
  result.set_object_name("LoaderResult");

  Serialize modules;
  for (const auto &module_list : loader_result.modules.values()) {
    for (const auto &module : module_list.modules()) {
      modules.add_list_item(serialize_module_resolution_result(*module));
    }
  }
  result.add_object_field("modules", move(modules));

  return result;
}

} // namespace amelia
