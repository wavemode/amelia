#pragma once

#include "sema/data/declaration.hpp"
#include "util/data/box.hpp"
#include "util/data/map.hpp"

namespace amelia {

struct Scope {
  Map<String, Box<Declaration>> decls;
  Option<Ref<Scope>> parent;
};

} // namespace amelia
