#pragma once

#include "loader/data/loaded_top_level_module_body.hpp"
#include "loader/data/module_file_contents.hpp"
#include "util/data/box.hpp"

namespace amelia {

struct ModuleFileDetails {
  ModuleFileDetails(Box<ModuleFileContents> &&contents, Box<LoadedTopLevelModuleBody> &&body)
      : contents(move(contents)), body(move(body)) {}

  Box<ModuleFileContents> contents;
  Box<LoadedTopLevelModuleBody> body;
};

} // namespace amelia
