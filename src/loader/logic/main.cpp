#include "main.hpp"

#include "loader/data/loader_result.hpp"
#include "loader/logic/module_files.hpp"
#include "loader/logic/module_resolution.hpp"
#include "util/data/runtime_error.hpp"
#include "util/data/set.hpp"

namespace amelia {

void import_module(
    LoaderResult &result,
    IFileLoader &file_loader,
    const ModuleName &module_name,
    const LoaderSettings &settings
) {
  Set<ModuleName> seen_module_names;
  load_module_files(file_loader, seen_module_names, result.files, settings, module_name);
  resolve_modules(result.modules, result.files);

  if (!result.modules.has(module_name)) {
    String error_message("Module '");
    module_name.to_string(error_message);
    error_message.append("' not found in path");
    throw RuntimeError(move(error_message));
  }
}

} // namespace amelia
