#pragma once

#include "util/data/utility.hpp"

namespace amelia {

class Serialize;

struct Type : Dynamic {
  virtual Serialize serialize() const = 0;
};

} // namespace amelia
