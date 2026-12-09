#pragma once

namespace amelia {

template <typename K, typename V> class Map;
template <typename T> class Box;
struct ModuleName;
struct ResolvedModuleCandidateList;
struct FilePath;
struct ModuleFileDetails;
struct Location;
struct ModuleResolutionResult;

const Location &module_location(const ModuleResolutionResult &module);

void resolve_modules(
    Map<ModuleName, ResolvedModuleCandidateList> &output,
    const Map<FilePath, Box<ModuleFileDetails>> &loaded_files
);

} // namespace amelia
