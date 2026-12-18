#pragma once

#include "decl/data/scope.hpp"
#include "type/data/type.hpp"

namespace amelia {
struct ModuleFileContents;

struct ModuleType : Type {
  Option<ConstRef<ModuleFileContents>> file_contents;
  Scope scope;
};

} // namespace amelia
