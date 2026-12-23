#pragma once

#include <cstdint>

namespace amelia {

template <typename T> class ConstRef;
struct ModuleFileContents;
struct ModuleName;
struct LoaderSettings;
struct ModuleFileCache;
struct IFileLoader;
struct ModuleAnalysisContext;
struct SemaContext;

using NodeId = int32_t;

ConstRef<ModuleFileContents> resolve_module(
    ModuleFileCache &cache,
    IFileLoader &file_loader,
    const LoaderSettings &settings,
    const ModuleName &module_name
);

ModuleAnalysisContext &create_module(SemaContext &ctx, const ModuleFileContents &contents);

} // namespace amelia
