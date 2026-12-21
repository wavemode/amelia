#include "util.hpp"

#include "loader/data/loader_error.hpp"
#include "loader/data/module_file_contents.hpp"
#include "loader/data/node_ref.hpp"

namespace amelia {

[[noreturn]] void throw_loader_error_at_node_id(
    const ModuleFileContents &contents, NodeId node_id, String &&message
) {
  const auto &node = contents.ast.get_node(node_id);
  const auto &token = contents.tokens.get_token(node.start_token());
  throw LoaderError(token.location, move(message));
}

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

NodeRef unwrap_decl(const NodeRef &node) {
  return node.get(unwrap_decl(node.file.value(), node.id.value()));
}

} // namespace amelia
