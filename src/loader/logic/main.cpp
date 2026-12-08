#include "main.hpp"

#include "loader/data/loader_result.hpp"
#include "loader/logic/module_files.hpp"
#include "loader/logic/module_resolution.hpp"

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
}

} // namespace amelia
