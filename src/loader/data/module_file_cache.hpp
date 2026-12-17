#pragma once

#include "loader/data/module_file_contents.hpp"
#include "util/data/box.hpp"
#include "util/data/file_path.hpp"
#include "util/data/map.hpp"

namespace amelia {

struct ModuleFileCache {
  Map<FilePath, Box<ModuleFileContents>> files;
};

} // namespace amelia
