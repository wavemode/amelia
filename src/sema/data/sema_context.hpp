#pragma once

#include "loader/data/loader_settings.hpp"
#include "loader/data/module_file_cache.hpp"
#include "sema/data/sema_result.hpp"

namespace amelia {

struct IFileLoader;

struct SemaContext {
  SemaResult result;
  ModuleFileCache file_cache;
  LoaderSettings loader_settings;
  Option<Ref<IFileLoader>> file_loader;
};

} // namespace amelia
