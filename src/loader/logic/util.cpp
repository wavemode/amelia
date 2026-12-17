#include "util.hpp"

#include "loader/data/loader_error.hpp"
#include "loader/data/module_file_contents.hpp"

namespace amelia {

[[noreturn]] void throw_loader_error_at_node_id(
    const ModuleFileContents &contents, NodeId node_id, String &&message
) {
  const auto &node = contents.ast.get_node(node_id);
  const auto &token = contents.tokens.get_token(node.start_token());
  throw LoaderError(token.location, move(message));
}

} // namespace amelia
