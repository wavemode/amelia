#include "module_resolution_result.hpp"

#include "loader/data/loaded_item_decl.hpp"
#include "loader/data/loaded_submodule_decl.hpp"
#include "loader/data/loaded_variable_decl.hpp"
#include "loader/data/module_file_details.hpp"
#include "util/data/serialize.hpp"

namespace amelia {

Serialize serialize_module_resolution_result(const ModuleResolutionResult &module) {
  Serialize result;
  result.set_object_name("ModuleResolutionResult");

  result.add_object_field("name", Serialize::of(module.body->name).quoted());
  result.add_object_field("location", Serialize::of(module.location).quoted());
  result.add_object_field("visibility", serialize_loaded_declaration_visibility(module.visibility));

  Serialize decls;
  for (const auto &[decl_name, decl_list] : module.decls) {
    for (const auto &decl : decl_list) {
      Serialize decl_serialized;
      decl_serialized.set_object_name("LoadedTopLevelDecl");
      decl_serialized.add_object_field("name", Serialize::quoted(decl_name));
      decl_serialized.add_object_field(
          "visibility", serialize_loaded_declaration_visibility(decl->visibility)
      );
      Serialize kind;
      if (decl->is<LoadedVariableDecl>()) {
        kind = Serialize::quoted("variable");
      } else if (decl->is<LoadedItemDecl>()) {
        kind = Serialize::quoted("item");
      } else if (decl->is<LoadedSubmoduleDecl>()) {
        kind = Serialize::quoted("submodule");
      }
      decl_serialized.add_object_field("kind", kind);
      decls.add_list_item(decl_serialized);
    }
  }
  result.add_object_field("decls", decls);

  Serialize imports;
  for (const auto &[imported_name, import_details] : module.resolved_imports) {
    Serialize import;
    import.set_object_name("ResolvedImportDetails");
    import.add_object_field("imported_name", Serialize::quoted(imported_name));
    if (import_details.name.has_value()) {
      import.add_object_field("target_name", Serialize::quoted(import_details.name.value()));
    }
    import.add_object_field(
        "target_module", Serialize::of(import_details.target_module->body->name).quoted()
    );
    imports.add_list_item(import);
  }
  result.add_object_field("imports", imports);

  return result;
}

} // namespace amelia
