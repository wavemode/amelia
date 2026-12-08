#pragma once

namespace amelia {

struct LoadedModuleBody;
struct ImportDetails;
struct ModuleFileContents;
struct LoaderSettings;
struct FilePath;
struct ModuleFileDetails;
struct LoaderResult;
struct IFileLoader;
struct ModuleName;

template <typename T> class Set;
template <typename K, typename V> class Map;
template <typename T> class Box;
template <typename T> class List;

void load_module_files(
    IFileLoader &file_loader,
    Set<ModuleName> &seen_module_names,
    Map<FilePath, Box<ModuleFileDetails>> &loaded_files,
    const LoaderSettings &settings,
    const ModuleName &module_name
);

void gather_imports(
    List<ImportDetails> &output,
    const ModuleFileContents &module_file,
    const LoadedModuleBody &module
);

void gather_all_imports_in_file(
    List<ImportDetails> &output,
    const ModuleFileContents &file_contents,
    const LoadedModuleBody &module
);

} // namespace amelia
