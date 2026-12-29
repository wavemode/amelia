#pragma once

namespace amelia {

class Text;
struct NodeRef;

[[noreturn]] void throw_type_error_at_node(const NodeRef &node, Text message);

} // namespace amelia
