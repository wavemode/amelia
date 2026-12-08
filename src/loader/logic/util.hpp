#pragma once

#include <cstdint>

namespace amelia {

struct LoadedDeclarationVisibility;
struct ModuleName;
class String;
struct ModuleFileContents;

using NodeId = int32_t;

[[noreturn]] void throw_error_at_node_id(
    const ModuleFileContents &module_file_contents, NodeId node_id, String &&message
);

bool is_module_within_scope(const ModuleName &importer, const ModuleName &scope);

bool is_visible_to_module(
    const ModuleName &importer,
    const LoadedDeclarationVisibility &visibility,
    bool public_by_default = true
);

} // namespace amelia
