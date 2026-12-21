#pragma once

namespace amelia {

struct ModuleAnalysisContext;
struct ModuleFileContents;
struct SemaContext;

ModuleAnalysisContext &create_module(SemaContext &ctx, const ModuleFileContents &contents);

} // namespace amelia
