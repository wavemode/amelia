#pragma once

#include "decl/data/module_analysis_context.hpp"
#include "loader/data/loader_settings.hpp"
#include "loader/data/module_file_cache.hpp"
#include "sema/data/sema_result.hpp"

namespace amelia {

struct Expression;
struct IFileLoader;
struct ModuleType;

struct SemaContext {
  Option<Ref<SemaResult>> result;
  Option<Ref<IFileLoader>> file_loader;

  Map<ConstRef<ModuleType>, Box<ModuleAnalysisContext>> analysis_contexts;
  ModuleFileCache file_cache;
  LoaderSettings loader_settings;
};

} // namespace amelia
