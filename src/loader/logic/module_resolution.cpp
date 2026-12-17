#include "module_resolution.hpp"

#include "lexer/data/lexer.hpp"
#include "loader/data/loader_error.hpp"
#include "loader/data/loader_settings.hpp"
#include "loader/data/module_file_cache.hpp"
#include "loader/data/module_file_contents.hpp"
#include "parser/data/parser.hpp"
#include "parser/logic/ast.hpp"
#include "source/data/module_name.hpp"
#include "util/interface/file_loader.hpp"

namespace amelia {

namespace {

bool is_submodule_node_with_name(
    const ModuleFileContents &file_contents, NodeId node_id, Text name
) {
  const auto &node = file_contents.ast.get_node(node_id);
  if (node.type() != NodeType::ModuleNode) {
    return false;
  }
  String module_name;
  get_identifier_text(
      module_name, file_contents.tokens, file_contents.ast, node.as_ModuleNode().name.value()
  );
  return module_name.text() == name;
}

bool is_submodule_in_file(
    const ModuleFileContents &file_contents,
    NodeId root_node_id,
    ConstSlice<String> module_name_parts
) {
  if (module_name_parts.size() == 0) {
    return true;
  }
  const auto &module_node = file_contents.ast.get_node(root_node_id).as_ModuleNode();
  for (NodeId decl_node_id : module_node.decls.value()) {
    decl_node_id = unwrap_decl(file_contents, decl_node_id);
    if (is_submodule_node_with_name(file_contents, decl_node_id, module_name_parts[0])) {
      const auto remaining_parts =
          ConstSlice(module_name_parts.ptr() + 1, module_name_parts.size() - 1);
      return is_submodule_in_file(file_contents, decl_node_id, remaining_parts);
    }
  }
  return false;
}

bool is_submodule_in_file(
    const ModuleFileContents &file_contents, ConstSlice<String> module_name_parts
) {
  return is_submodule_in_file(
      file_contents, file_contents.ast.get_root_node_id(), module_name_parts
  );
}

Option<Box<ModuleFileContents>> try_load_file(
    IFileLoader &file_loader, const FilePath &path, const ModuleName &module_name
) {
  String file_contents;
  if (auto err = file_loader.try_load_file(file_contents, path); err.has_value()) {
    return {};
  }
  auto result = Box<ModuleFileContents>::emplace();
  result->module_name = module_name;
  result->text_contents = move(file_contents);
  result->tokens.set_filename(FilePath(path));
  Lexer::tokenize(result->tokens, result->text_contents);
  Parser::parse_module(result->ast, result->tokens);
  return result;
}

Option<ConstRef<ModuleFileContents>> try_load_module(
    ModuleFileCache &cache,
    IFileLoader &file_loader,
    const FilePath &path,
    const ModuleName &module_name
) {
  Option<ConstRef<ModuleFileContents>> result;
  if (auto existing_file = cache.files.find(path); existing_file.has_value()) {
    result = **existing_file.value();
  } else if (
      auto file_contents = try_load_file(file_loader, path, module_name); file_contents.has_value()
  ) {
    result = *file_contents.value();
    cache.files.set(path, move(file_contents.value()));
  }
  return result;
}

void try_load_in_path(
    Option<ConstRef<ModuleFileContents>> &result,
    ModuleFileCache &cache,
    IFileLoader &file_loader,
    const FilePath &search_path,
    const ModuleName &module_name
) {
  FilePath working_file_path = search_path;
  for (const auto &submodule_name_part : module_name.parts()) {
    working_file_path.add_part(submodule_name_part);
  }
  ModuleName working_module_name = module_name;
  ConstSlice<String> working_submodule_name_parts(module_name.parts().end().ptr(), 0);

  while (working_module_name.num_parts() > 0) {
    auto module_file = try_load_module(cache, file_loader, working_file_path, working_module_name);

    if (module_file.has_value()) {
      const auto &module_file_ref = *module_file.value();
      if (is_submodule_in_file(module_file_ref, working_submodule_name_parts)) {
        if (result.has_value() && result.value()->text_contents != module_file_ref.text_contents) {
          // TODO: error message about multiple files containing modules of the same name
          throw_not_implemented();
        }
        result = module_file;
      }
    }

    working_file_path.pop_part();
    working_module_name.pop_part();
    working_submodule_name_parts =
        ConstSlice(working_submodule_name_parts.ptr() - 1, working_submodule_name_parts.size() + 1);
  }
}

} // namespace

NodeId unwrap_decl(const ModuleFileContents &file_contents, NodeId node_id) {
  const auto &node = file_contents.ast.get_node(node_id);
  if (node.type() == NodeType::AnnotationNode) {
    return unwrap_decl(file_contents, node.as_AnnotationNode().stmt);
  }
  if (node.type() == NodeType::VisibilityNode) {
    return unwrap_decl(file_contents, node.as_VisibilityNode().decl);
  }
  return node_id;
}

ConstRef<ModuleFileContents> resolve_module(
    ModuleFileCache &cache,
    IFileLoader &file_loader,
    const LoaderSettings &settings,
    const ModuleName &module_name
) {
  Option<ConstRef<ModuleFileContents>> result;
  for (const auto &search_path : settings.search_path) {
    try_load_in_path(result, cache, file_loader, search_path, module_name);
  }
  if (!result.has_value()) {
    String error_message("No module '");
    module_name.to_string(error_message);
    error_message.append("' found in path");
    throw RuntimeError(move(error_message));
  }
  return result.value();
}

} // namespace amelia
