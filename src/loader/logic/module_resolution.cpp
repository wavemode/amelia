#include "module_resolution.hpp"

#include "loader/data/loaded_import_decl.hpp"
#include "loader/data/loaded_item_decl.hpp"
#include "loader/data/loaded_module_import_decl.hpp"
#include "loader/data/loaded_named_import_decl.hpp"
#include "loader/data/loaded_submodule_decl.hpp"
#include "loader/data/loaded_top_level_decl.hpp"
#include "loader/data/loaded_top_level_module_body.hpp"
#include "loader/data/loaded_variable_decl.hpp"
#include "loader/data/loaded_wildcard_import_decl.hpp"
#include "loader/data/loader_error.hpp"
#include "loader/data/module_file_details.hpp"
#include "loader/data/module_resolution_result.hpp"
#include "loader/data/resolved_module_candidate_list.hpp"
#include "loader/logic/util.hpp"
#include "module_files.hpp"
#include "source/data/module_name.hpp"
#include "util/data/box.hpp"
#include "util/data/list.hpp"
#include "util/data/map.hpp"

namespace amelia {

namespace {

Option<Ref<ModuleResolutionResult>> get_parent_module(
    Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules, ModuleResolutionResult &module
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
        top_level_candidates[i]->location.to_string(error_message);
      }
      error_message.append(')');

      throw LoaderError(module.location, move(error_message));
    }

    working_module_name.pop_part();
  }

  return {};
}

bool module_is_visible_to_importer(
    Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules,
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

ModuleResolutionResult &lookup_imported_module(
    Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules,
    ModuleResolutionResult &importer,
    const LoadedImportDecl &import_decl
) {
  const auto &target_module_name = import_decl.module_name;

  if (auto cached_lookup = importer.lookup_cache.find(target_module_name);
      cached_lookup.has_value()) {
    return *cached_lookup.value();
  }

  auto found_modules = resolved_modules.find(target_module_name);
  if (!found_modules.has_value()) {
    String error_message = "Module '";
    target_module_name.to_string(error_message);
    error_message.append("' not found");
    throw_error_at_node_id(*importer.file->contents, import_decl.node_id, move(error_message));
  }

  auto &found_modules_list = *found_modules.value();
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
      found_modules_list[i]->location.to_string(error_message);
    }
    error_message.append(')');
    throw_error_at_node_id(*importer.file->contents, import_decl.node_id, move(error_message));
  }

  if (visible_modules.size() > 1) {
    String error_message("Import of module '");
    target_module_name.to_string(error_message);
    error_message.append("' is ambiguous (candidates: ");
    for (size_t i = 0; i < visible_modules.size(); ++i) {
      if (i > 0) {
        error_message.append(", ");
      }
      visible_modules[i]->location.to_string(error_message);
    }
    error_message.append(')');
    throw_error_at_node_id(*importer.file->contents, import_decl.node_id, move(error_message));
  }

  auto &target_module = *visible_modules[0];
  importer.lookup_cache.set(target_module_name, target_module);
  return target_module;
}

void populate_module_visibility(ModuleResolutionResult &module) {
  if (module.body->is<LoadedTopLevelModuleBody>()) {
    const auto &top_level_body = module.body->as<LoadedTopLevelModuleBody>();
    if (top_level_body.name_decl.has_value()) {
      module.visibility = top_level_body.name_decl.value()->visibility;
    }
  } else {
    const auto &submodule_body = module.body->as<LoadedSubmoduleBody>();
    module.visibility = submodule_body.decl_visibility;
  }
}

void add_submodule(ModuleResolutionResult &parent_module, ModuleResolutionResult &submodule) {
  const auto &submodule_name = submodule.body->name.short_name();
  if (parent_module.submodules.has(submodule_name)) {
    String error_message("Duplicate submodule '");
    error_message.append(submodule_name);
    error_message.append("' in module '");
    parent_module.body->name.to_string(error_message);
    error_message.append("'");

    throw LoaderError(submodule.location, move(error_message));
  }

  parent_module.submodules.set(submodule_name, submodule);
}

const Location &submodule_location(
    ConstRef<ModuleFileDetails> file, ConstRef<LoadedSubmoduleDecl> submodule_decl
) {
  NodeId root_node_id = submodule_decl->node_id;
  const auto &root_node = file->contents->ast.get_node(root_node_id);
  const auto &root_token = file->contents->tokens.get_token(root_node.start_token());
  return root_token.location;
}

ModuleResolutionResult &build_resolved_module_details(
    Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules,
    const ModuleFileDetails &module_file_details,
    const LoadedModuleBody &module_body,
    Option<Ref<ModuleResolutionResult>> parent_module,
    Option<ConstRef<LoadedSubmoduleDecl>> parent_submodule_decl
) {
  const auto &module_name = module_body.name;
  auto &resolved_modules_list = resolved_modules.get_or_default(module_name, {});
  auto result = Box<ModuleResolutionResult>::emplace(
      module_file_details,
      module_body,
      parent_submodule_decl.has_value()
          ? submodule_location(module_file_details, parent_submodule_decl.value())
          : Location{
                module_file_details.contents->tokens.filename(),
                module_file_details.contents->text_contents.begin(),
                1,
                1
            }
  );

  auto &result_ref = resolved_modules_list.add_module(move(result));

  if (parent_module.has_value()) {
    result_ref.cached_parent = parent_module;
    result_ref.is_parent_cached = true;
    result_ref.parent_submodule_decl = parent_submodule_decl;
  }

  for (const auto &decl : module_body.top_level_decls) {
    if (decl->is<LoadedSubmoduleDecl>()) {
      const auto &submodule_decl = decl->as<LoadedSubmoduleDecl>();
      add_submodule(
          result_ref,
          build_resolved_module_details(
              resolved_modules,
              module_file_details,
              *submodule_decl.body,
              result_ref,
              submodule_decl
          )
      );
    }
  }

  populate_module_visibility(result_ref);

  return result_ref;
}

void build_resolved_module_mapping(
    Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules,
    const Map<FilePath, Box<ModuleFileDetails>> &loaded_files
) {
  for (const auto &[file_path, file_details] : loaded_files) {
    build_resolved_module_details(resolved_modules, *file_details, *file_details->body, {}, {});
  }
}

void populate_decls(ModuleResolutionResult &module) {
  for (const auto &decl : module.body->top_level_decls) {
    if (decl->is<LoadedSubmoduleDecl>()) {
      const auto &submodule_decl = decl->as<LoadedSubmoduleDecl>();
      auto &decl_list = module.decls.get_or_default(submodule_decl.body->name.short_name(), {});
      decl_list.push_back(submodule_decl);
    } else if (decl->is<LoadedItemDecl>()) {
      const auto &item_decl = decl->as<LoadedItemDecl>();
      auto &decl_list = module.decls.get_or_default(item_decl.name, {});
      decl_list.push_back(item_decl);
    } else if (decl->is<LoadedVariableDecl>()) {
      const auto &variable_decl = decl->as<LoadedVariableDecl>();
      for (const auto &name : variable_decl.names) {
        auto &decl_list = module.decls.get_or_default(name, {});
        decl_list.push_back(variable_decl);
      }
    } else {
      throw_runtime_error("unreachable");
    }
  }
}

NamedImportDetails &add_named_import(
    ModuleResolutionResult &module,
    const String &imported_name,
    Option<ConstRef<String>> target_name,
    const LoadedImportDecl &import_decl
) {
  if (module.named_imports.has(imported_name)) {
    String error_message("Conflicting import of name '");
    error_message.append(imported_name);
    error_message.append('\'');
    throw_error_at_node_id(*module.file->contents, import_decl.node_id, move(error_message));
  }

  return module.named_imports.set(imported_name, {import_decl, imported_name, target_name});
}

void populate_names(
    Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules, ModuleResolutionResult &module
);

void resolve_wildcard_import(
    Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules,
    ModuleResolutionResult &module,
    const LoadedImportDecl &import_decl
) {
  auto &target_module = lookup_imported_module(resolved_modules, module, import_decl);

  if (target_module.state == ModuleResolutionState::NAME_POPULATION_IN_PROGRESS) {
    String error_message("Wildcard import of module '");
    import_decl.module_name.to_string(error_message);
    error_message.append("' is circular");
    throw_error_at_node_id(*module.file->contents, import_decl.node_id, move(error_message));
  }

  if (target_module.state == ModuleResolutionState::NEW) {
    populate_names(resolved_modules, target_module);
  }

  const auto &hidden_items = import_decl.as<LoadedWildcardImportDecl>().hidden_items;
  for (const auto &[name, decl_list] : target_module.decls) {
    if (hidden_items.has(name)) {
      continue;
    }

    bool any_visible = false;
    for (const auto &decl : decl_list) {
      if (is_visible_to_module(module.body->name, decl->visibility)) {
        any_visible = true;
        break;
      }
    }

    if (any_visible) {
      auto &added_import = add_named_import(module, name, name, import_decl);
      added_import.state = ModuleImportState::RESOLVED;
      module.resolved_imports.set(name, {target_module, name});
    }
  }

  for (const auto &[imported_name, import_details] : target_module.named_imports) {
    if (hidden_items.has(imported_name) || target_module.decls.has(imported_name) ||
        !is_visible_to_module(module.body->name, import_details.decl->visibility, false)) {
      continue;
    }

    auto &added_import =
        add_named_import(module, imported_name, import_details.target_name, import_details.decl);
    added_import.state = ModuleImportState::RESOLVED;
    module.resolved_imports.set(imported_name, {target_module, import_details.target_name});
  }
}

void populate_imported_names(
    Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules, ModuleResolutionResult &module
) {
  for (auto &import_decl : module.body->import_decls) {
    if (import_decl->is<LoadedWildcardImportDecl>()) {
      resolve_wildcard_import(resolved_modules, module, *import_decl);
    } else if (import_decl->is<LoadedModuleImportDecl>()) {
      const auto &module_import_decl = import_decl->as<LoadedModuleImportDecl>();
      const String &imported_name = module_import_decl.alias.has_value()
                                        ? module_import_decl.alias.value()
                                        : module_import_decl.module_name.short_name();
      add_named_import(module, imported_name, {}, *import_decl);
    } else {
      const auto &named_import_decl = import_decl->as<LoadedNamedImportDecl>();
      for (const auto &item : named_import_decl.items) {
        const String &imported_name = item.alias.has_value() ? item.alias.value() : item.name;
        add_named_import(module, imported_name, item.name, *import_decl);
      }
    }
  }
}

void populate_names(
    Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules, ModuleResolutionResult &module
) {
  module.state = ModuleResolutionState::NAME_POPULATION_IN_PROGRESS;
  populate_decls(module);
  populate_imported_names(resolved_modules, module);
  module.state = ModuleResolutionState::NAME_POPULATION_COMPLETE;
}

void populate_all_names(Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules) {
  for (auto &resolved_modules_list : resolved_modules.values()) {
    for (auto &module : resolved_modules_list) {
      if (module->state == ModuleResolutionState::NEW) {
        populate_names(resolved_modules, *module);
      }
    }
  }
}

void resolve_named_import(
    Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules,
    ModuleResolutionResult &module,
    NamedImportDetails &import
) {
  import.state = ModuleImportState::RESOLUTION_IN_PROGRESS;

  auto &target_module = lookup_imported_module(resolved_modules, module, import.decl);

  if (import.target_name.has_value()) {
    const String &target_name = import.target_name.value();

    auto target_decl_list = target_module.decls.find(target_name);
    if (target_decl_list.has_value()) {
      bool any_visible = false;
      for (const auto &decl : *target_decl_list.value()) {
        if (is_visible_to_module(module.body->name, decl->visibility)) {
          any_visible = true;
          break;
        }
      }
      if (!any_visible) {
        String error_message("Name '");
        error_message.append(target_name);
        error_message.append("' not importable from module '");
        target_module.body->name.to_string(error_message);
        error_message.append('\'');
        throw_error_at_node_id(*module.file->contents, import.decl->node_id, move(error_message));
      }

    } else {
      auto named_import_in_target = target_module.named_imports.find(target_name);
      if (named_import_in_target.has_value()) {
        auto &target_import = *named_import_in_target.value();

        if (!is_visible_to_module(module.body->name, target_import.decl->visibility, false)) {
          String error_message("Name '");
          error_message.append(target_name);
          error_message.append("' not importable from module '");
          target_module.body->name.to_string(error_message);
          error_message.append('\'');
          throw_error_at_node_id(*module.file->contents, import.decl->node_id, move(error_message));
        }

        if (target_import.state == ModuleImportState::RESOLUTION_IN_PROGRESS) {
          String error_message("Import of name '");
          error_message.append(target_name);
          error_message.append("' from module '");
          target_module.body->name.to_string(error_message);
          error_message.append("' is circular");
          throw_error_at_node_id(*module.file->contents, import.decl->node_id, move(error_message));
        }

        if (target_import.state == ModuleImportState::NEW) {
          resolve_named_import(resolved_modules, target_module, target_import);
        }
      } else {
        String error_message("Name '");
        error_message.append(target_name);
        error_message.append("' not found in module '");
        target_module.body->name.to_string(error_message);
        error_message.append('\'');
        throw_error_at_node_id(*module.file->contents, import.decl->node_id, move(error_message));
      }
    }

    module.resolved_imports.set(import.imported_name, {target_module, target_name});

  } else {
    module.resolved_imports.set(import.imported_name, {target_module, {}});
  }

  import.state = ModuleImportState::RESOLVED;
}

void resolve_all_imports(Map<ModuleName, ResolvedModuleCandidateList> &resolved_modules) {
  for (auto &resolved_modules_list : resolved_modules.values()) {
    for (auto &module : resolved_modules_list) {
      if (module->state == ModuleResolutionState::NAME_POPULATION_COMPLETE) {
        for (auto &import : module->named_imports.values()) {
          if (import.state != ModuleImportState::RESOLVED) {
            resolve_named_import(resolved_modules, *module, import);
          }
        }
        module->state = ModuleResolutionState::RESOLVED;
      }
    }
  }
}

} // namespace

void resolve_modules(
    Map<ModuleName, ResolvedModuleCandidateList> &output,
    const Map<FilePath, Box<ModuleFileDetails>> &loaded_files
) {
  build_resolved_module_mapping(output, loaded_files);
  populate_all_names(output);
  resolve_all_imports(output);
}

} // namespace amelia
