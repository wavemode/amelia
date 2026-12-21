#pragma once

#include <cstdint>

namespace amelia {

struct ModuleFileContents;
class String;
struct NodeRef;

using NodeId = int32_t;

NodeId unwrap_decl(const ModuleFileContents &file_contents, NodeId node_id);
NodeRef unwrap_decl(const NodeRef &node);

[[noreturn]] void throw_loader_error_at_node_id(
    const ModuleFileContents &contents, NodeId node_id, String &&message
);

} // namespace amelia
