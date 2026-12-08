#include "module_resolution_result.hpp"

#include "loader/data/module_file_details.hpp"
#include "util/data/serialize.hpp"

namespace amelia {

Serialize serialize_module_resolution_result(const ModuleResolutionResult &module) {
  Serialize result;
  result.set_object_name("ModuleResolutionResult");

  result.add_object_field("name", Serialize::of(module.body->name).quoted());
  result.add_object_field("path", Serialize::of(module.file->contents->tokens.filename()).quoted());
  result.add_object_field("visibility", serialize_loaded_declaration_visibility(module.visibility));

  Serialize submodules;
  for (const auto &submodule_name : module.submodules.keys()) {
    submodules.add_list_item(Serialize::quoted(submodule_name));
  }
  result.add_object_field("submodules", submodules);

  Serialize decls;


  return result;
}

} // namespace amelia
