#pragma once

#include "sema/data/declaration.hpp"
#include "util/data/box.hpp"
#include "util/data/map.hpp"
#include "util/data/ref.hpp"

namespace amelia {

struct Scope : Dynamic {
  Map<String, Box<Declaration>> decls;
  Option<Ref<Scope>> parent;
};

} // namespace amelia
