#pragma once

namespace amelia {

template <typename K, typename V> class Map;
template <typename T> class Box;
struct ModuleName;
struct FilePath;
struct ModuleFileDetails;
struct Location;
struct ModuleResolutionResult;

void resolve_modules(
    Map<ModuleName, Box<ModuleResolutionResult>> &output,
    const Map<FilePath, Box<ModuleFileDetails>> &loaded_files
);

} // namespace amelia
