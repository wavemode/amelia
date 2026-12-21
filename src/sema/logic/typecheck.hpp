#pragma once

namespace amelia {

struct ModuleAnalysisContext;
struct NodeRef;
struct SemaContext;

void typecheck_top_level_decl(SemaContext &ctx, ModuleAnalysisContext &module_ctx, NodeRef node);

} // namespace amelia
