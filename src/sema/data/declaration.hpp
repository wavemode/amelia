#pragma once

#include "source/data/scoped_visibility.hpp"
#include "type/data/type.hpp"
#include "util/data/flex.hpp"

namespace amelia {

struct Declaration : Dynamic {
  ScopedVisibility visibility;
  Option<Flex<Type>> type;
};

} // namespace amelia
