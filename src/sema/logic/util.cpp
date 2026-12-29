#include "util.hpp"

#include "loader/data/node_ref.hpp"
#include "sema/data/type_error.hpp"

namespace amelia {

[[noreturn]] void throw_type_error_at_node(const NodeRef &node, Text message) {
  throw TypeError(node.location(), String(message));
}

} // namespace amelia
