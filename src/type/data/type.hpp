#pragma once

#include "util/data/utility.hpp"

namespace amelia {

class Text;

struct Type : Dynamic {
  virtual Text name() const = 0;
  virtual bool unify(const Type &other) const = 0;
};

} // namespace amelia
