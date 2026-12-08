#include "util.hpp"

#include "loader/data/loaded_declaration_visibility.hpp"
#include "loader/data/loader_error.hpp"
#include "loader/data/module_file_contents.hpp"
#include "source/data/declaration_visibility.hpp"
#include "source/data/module_name.hpp"

namespace amelia {

[[noreturn]] void throw_error_at_node_id(
    const ModuleFileContents &module_file_contents, NodeId node_id, String &&message
) {
  const auto &node = module_file_contents.ast.get_node(node_id);
  const auto &token = module_file_contents.tokens.get_token(node.start_token());
  throw LoaderError(token.location, move(message));
}

bool is_module_within_scope(const ModuleName &importer, const ModuleName &scope) {
  if (scope.num_parts() > importer.num_parts()) {
    return false;
  }
  for (size_t i = 0; i < scope.num_parts(); ++i) {
    if (scope.parts()[i] != importer.parts()[i]) {
      return false;
    }
  }
  return true;
}

bool is_visible_to_module(
    const ModuleName &importer,
    const LoadedDeclarationVisibility &visibility,
    bool public_by_default
) {
  switch (visibility.visibility) {
  case DeclarationVisibility::Default:
    return public_by_default;
  case DeclarationVisibility::Local:
    if (visibility.scope.has_value()) {
      return is_module_within_scope(importer, visibility.scope.value());
    }
    return false;
  case DeclarationVisibility::Public:
    return true;
  default:
    throw_not_implemented();
  }
}

} // namespace amelia
