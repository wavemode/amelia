#pragma once

#include "source/data/scoped_visibility.hpp"
#include "type/data/type.hpp"
#include "util/data/flex.hpp"
#include "util/data/option.hpp"

namespace amelia {

class Serialize;

struct ModuleItem : Dynamic {
  Option<Flex<Type>> type;
  ScopedVisibility visibility;

  virtual Serialize serialize() const = 0;
};

} // namespace amelia
