#pragma once

namespace amelia {

struct NodeRef;
struct ModuleType;
struct SemaContext;

void typecheck_top_level_variable_decl(SemaContext &ctx, ModuleType &module, NodeRef node);

} // namespace amelia
