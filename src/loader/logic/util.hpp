#pragma once

#include <cstdint>

namespace amelia {

struct ModuleFileContents;
class String;

using NodeId = int32_t;

[[noreturn]] void throw_loader_error_at_node_id(
    const ModuleFileContents &contents, NodeId node_id, String &&message
);

} // namespace amelia
