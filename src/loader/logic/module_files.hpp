#pragma once

#include "loader/data/module_file_details.hpp"
#include "source/data/module_name.hpp"
#include "util/data/file_path.hpp"

namespace amelia {

template <typename T> class Set;
template <typename K, typename V> class Map;
template <typename T> class Box;

struct IFileLoader;
struct LoadedModuleBody;
struct ImportDeclDetails;
struct ModuleFileContents;
struct LoaderSettings;

void load_module_files(
    IFileLoader &file_loader,
    Set<ModuleName> &seen_module_names,
    Map<FilePath, Box<ModuleFileDetails>> &loaded_files,
    const LoaderSettings &settings,
    const ModuleName &module_name
);

} // namespace amelia
