

#include "loader/data/import_details.hpp"
#include "loader/data/loaded_item_decl.hpp"
#include "loader/data/loaded_module_import_decl.hpp"
#include "loader/data/loaded_named_import_decl.hpp"
#include "loader/data/loaded_submodule_decl.hpp"
#include "loader/data/loaded_top_level_decl.hpp"
#include "loader/data/loaded_variable_decl.hpp"
#include "loader/data/loader_error.hpp"
#include "loader/data/module_resolution_result.hpp"
#include "loader/logic/module_files.hpp"
#include "loader/logic/util.hpp"
#include "source/data/module_name.hpp"
#include "util/data/box.hpp"
#include "util/data/list.hpp"
#include "util/data/map.hpp"
#include "util/data/text_utils.hpp"

namespace amelia {

namespace {

const Location &module_location(const ModuleResolutionResult &module);

Option<Ref<ModuleResolutionResult>> get_parent_module(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules,
    ModuleResolutionResult &module
) {
  if (module.is_parent_cached) {
    return module.cached_parent;
  }

  auto working_module_name = module.body->name;
  working_module_name.pop_part();

  while (working_module_name.num_parts() > 0) {
    auto candidates = resolved_modules.find(working_module_name);
    if (candidates.has_value()) {

      auto &candidate_list = *candidates.value();
      List<Ref<ModuleResolutionResult>> top_level_candidates;
      for (auto &candidate_module : candidate_list) {
        if (candidate_module->body->is<LoadedTopLevelModuleBody>()) {
          top_level_candidates.push_back(*candidate_module);
        }
      }

      if (top_level_candidates.size() == 1) {
        auto &parent_module = *top_level_candidates[0];
        module.cached_parent = parent_module;
        module.is_parent_cached = true;
        return parent_module;
      }

      String error_message("Module '");
      module.body->name.to_string(error_message);
      error_message.append("' has an ambiguous parent (candidates: ");

      for (size_t i = 0; i < top_level_candidates.size(); ++i) {
        if (i > 0) {
          error_message.append(", ");
        }
        const auto &candidate_module = *top_level_candidates[i];
        const auto &loc = module_location(candidate_module);
        loc.filename->to_string(error_message);
        error_message.append(':');
        TextUtils::to_string(error_message, loc.line);
        error_message.append(':');
        TextUtils::to_string(error_message, loc.column);
      }
      error_message.append(')');

      throw LoaderError(
        module_location(module), move(error_message)
      );

    }
  }

  return {};
}

bool module_is_visible_to_importer(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules,
    const ModuleName &importer,
    ModuleResolutionResult &module
) {
  Option<Ref<ModuleResolutionResult>> target = module;

  while (target.has_value()) {
    if (!is_visible_to_module(importer, target.value()->visibility)) {
      return false;
    }

    target = get_parent_module(resolved_modules, *target.value());
  }

  return true;
}

const Location &module_location(const ModuleResolutionResult &module) {
  NodeId root_node_id = module.parent_submodule_decl.has_value()
                            ? module.parent_submodule_decl.value()->node_id
                            : module.file->contents->ast.get_root_node_id();
  const auto &root_node = module.file->contents->ast.get_node(root_node_id);
  const auto &root_token = module.file->contents->tokens.get_token(root_node.start_token());
  return root_token.location;
}

ModuleResolutionResult &lookup_imported_module(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules,
    ModuleResolutionResult &importer,
    const ImportDetails &import
) {
  const auto &target_module_name = import.decl->module_name;

  if (auto cached_lookup = importer.lookup_cache.find(target_module_name);
      cached_lookup.has_value()) {
    return *cached_lookup.value();
  }

  auto found_modules = resolved_modules.find(target_module_name);
  if (!found_modules.has_value()) {
    String error_message = "Module '";
    target_module_name.to_string(error_message);
    error_message.append("' not found");
    throw_error_at_node_id(*importer.file->contents, import.decl->node_id, move(error_message));
  }

  auto &found_modules_list = *found_modules.value();
  if (found_modules_list.size() == 1) {
    auto &target_module = *found_modules_list[0];
    importer.lookup_cache.set(target_module_name, target_module);
    return target_module;
  }

  List<Ref<ModuleResolutionResult>> visible_modules;
  for (auto &candidate_module : found_modules_list) {
    if (module_is_visible_to_importer(resolved_modules, importer.body->name, *candidate_module)) {
      visible_modules.push_back(Ref(*candidate_module));
    }
  }

  if (visible_modules.size() == 0) {
    String error_message("No importable module named '");
    target_module_name.to_string(error_message);
    error_message.append("' found (non-visible candidates: ");
    for (size_t i = 0; i < found_modules_list.size(); ++i) {
      if (i > 0) {
        error_message.append(", ");
      }
      const auto &candidate_module = *found_modules_list[i];
      const auto &loc = module_location(candidate_module);
      loc.filename->to_string(error_message);
      error_message.append(':');
      TextUtils::to_string(error_message, loc.line);
      error_message.append(':');
      TextUtils::to_string(error_message, loc.column);
    }
    error_message.append(')');
    throw_error_at_node_id(*importer.file->contents, import.decl->node_id, move(error_message));
  }

  if (visible_modules.size() > 1) {
    String error_message("Ambiguous import of module '");
    target_module_name.to_string(error_message);
    error_message.append("' (candidates: ");
    for (size_t i = 0; i < visible_modules.size(); ++i) {
      if (i > 0) {
        error_message.append(", ");
      }
      const auto &candidate_module = *visible_modules[i];
      const auto &loc = module_location(candidate_module);
      loc.filename->to_string(error_message);
      error_message.append(':');
      TextUtils::to_string(error_message, loc.line);
      error_message.append(':');
      TextUtils::to_string(error_message, loc.column);
    }
    error_message.append(')');
    throw_error_at_node_id(*importer.file->contents, import.decl->node_id, move(error_message));
  }

  auto &target_module = *visible_modules[0];
  importer.lookup_cache.set(target_module_name, target_module);
  return target_module;
}

void build_resolved_module_details(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules,
    const ModuleFileDetails &module_file_details,
    const LoadedModuleBody &module_body,
    Option<Ref<ModuleResolutionResult>> parent_module,
    Option<ConstRef<LoadedSubmoduleDecl>> parent_submodule_decl
) {
  const auto &module_name = module_body.name;
  auto &resolved_modules_list = resolved_modules.get_or_default(module_name, {});
  auto result = Box<ModuleResolutionResult>::emplace(module_file_details, module_body);

  auto &result_ref = *result;
  resolved_modules_list.push_back(move(result));

  if (parent_module.has_value()) {
    result_ref.cached_parent = parent_module;
    result_ref.is_parent_cached = true;
    result_ref.parent_submodule_decl = parent_submodule_decl;
  }

  for (const auto &decl : module_body.top_level_decls) {
    if (decl->is<LoadedSubmoduleDecl>()) {
      const auto &submodule_decl = decl->as<LoadedSubmoduleDecl>();
      build_resolved_module_details(
          resolved_modules, module_file_details, *submodule_decl.body, result_ref, submodule_decl
      );
    }
  }
}

void build_resolved_module_detail_mapping(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules,
    const Map<FilePath, Box<ModuleFileDetails>> &loaded_files
) {
  for (const auto &[file_path, file_details] : loaded_files) {
    build_resolved_module_details(resolved_modules, *file_details, *file_details->body, {}, {});
  }
}

void populate_resolved_module_detail_visibility(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules
) {
  for (auto &resolved_modules_list : resolved_modules.values()) {
    for (auto &resolved_module : resolved_modules_list) {
      if (resolved_module->body->is<LoadedTopLevelModuleBody>()) {
        const auto &top_level_body = resolved_module->body->as<LoadedTopLevelModuleBody>();
        if (top_level_body.name_decl.has_value()) {
          resolved_module->visibility = top_level_body.name_decl.value()->visibility;
        }
      } else {
        const auto &submodule_body = resolved_module->body->as<LoadedSubmoduleBody>();
        resolved_module->visibility = submodule_body.decl_visibility;
      }
    }
  }
}

void populate_resolved_module_detail_decls(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules
) {
  for (auto &resolved_modules_list : resolved_modules.values()) {
    for (auto &resolved_module : resolved_modules_list) {
      for (const auto &decl : resolved_module->body->top_level_decls) {
        if (decl->is<LoadedSubmoduleDecl>()) {
          const auto &submodule_decl = decl->as<LoadedSubmoduleDecl>();
          auto &decl_list =
              resolved_module->decls.get_or_default(submodule_decl.body->name.short_name(), {});
          decl_list.push_back(submodule_decl);
        } else if (decl->is<LoadedItemDecl>()) {
          const auto &item_decl = decl->as<LoadedItemDecl>();
          auto &decl_list = resolved_module->decls.get_or_default(item_decl.name, {});
          decl_list.push_back(item_decl);
        } else if (decl->is<LoadedVariableDecl>()) {
          const auto &variable_decl = decl->as<LoadedVariableDecl>();
          for (const auto &name : variable_decl.names) {
            auto &decl_list = resolved_module->decls.get_or_default(name, {});
            decl_list.push_back(variable_decl);
          }
        } else {
          // unreachable
          throw_not_implemented();
        }
      }
    }
  }
}

void populate_resolved_module_detail_imports(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules
) {
  for (auto &resolved_modules_list : resolved_modules.values()) {
    for (auto &resolved_module : resolved_modules_list) {
      List<ImportDetails> unresolved_imports;
      gather_imports(unresolved_imports, *resolved_module->file->contents, *resolved_module->body);
      for (const auto &import : unresolved_imports) {
        if (import.decl->is<LoadedNamedImportDecl>()) {
          for (const auto &item : import.decl->as<LoadedNamedImportDecl>().items) {
            const String &name = item.alias.has_value() ? item.alias.value() : item.name;
            if (resolved_module->named_imports.has(name)) {
              String error_message = "Duplicate imported name '";
              error_message.append(name);
              error_message.append('\'');
              throw_error_at_node_id(
                  *resolved_module->file->contents, import.decl->node_id, move(error_message)
              );
            }
            resolved_module->named_imports.set(name, import);
          }
        } else if (import.decl->is<LoadedModuleImportDecl>()) {
          const auto &module_import_decl = import.decl->as<LoadedModuleImportDecl>();
          const String &name = module_import_decl.alias.has_value()
                                   ? module_import_decl.alias.value()
                                   : module_import_decl.module_name.short_name();
          if (resolved_module->named_imports.has(name)) {
            String error_message = "Duplicate imported name '";
            error_message.append(name);
            error_message.append('\'');
            throw_error_at_node_id(
                *resolved_module->file->contents, import.decl->node_id, move(error_message)
            );
          }
          resolved_module->named_imports.set(name, import);
        } else {
          resolved_module->wildcard_imports.push_back(import);
        }
      }
    }
  }
}

void resolve_wildcard_import(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules,
    ModuleResolutionResult &importer,
    ImportDetails &import
) {
  throw_not_implemented();
}

void resolve_named_import(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules,
    ModuleResolutionResult &importer,
    ImportDetails &import
) {
  throw_not_implemented();
}

void resolve_wildcard_imports(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules,
    ModuleResolutionResult &importer
) {
  importer.state = ModuleResolutionState::WILDCARD_IMPORT_IN_PROGRESS;

  for (auto &import : importer.wildcard_imports) {
    resolve_wildcard_import(resolved_modules, importer, import);
  }

  importer.state = ModuleResolutionState::WILDCARD_IMPORTS_RESOLVED;
}

void resolve_named_imports(
    Map<ModuleName, List<Box<ModuleResolutionResult>>> &resolved_modules,
    ModuleResolutionResult &importer
) {
  for (auto &import : importer.named_imports.values()) {
    resolve_named_import(resolved_modules, importer, import);
  }

  importer.state = ModuleResolutionState::RESOLVED;
}

} // namespace

} // namespace amelia
