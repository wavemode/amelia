#pragma once

#include "decl/data/declaration.hpp"
#include "type/data/type.hpp"
#include "util/data/box.hpp"
#include "util/data/map.hpp"
#include "util/data/string.hpp"

namespace amelia {
struct ModuleFileContents;

struct ModuleType : Type {
  ModuleType(ConstRef<ModuleFileContents> file_contents) : file_contents(file_contents) {}

  ConstRef<ModuleFileContents> file_contents;
  Map<String, Box<Declaration>> items;
};

} // namespace amelia
