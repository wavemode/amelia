#pragma once

#include "source/data/source_location_error.hpp"

namespace amelia {

class TypeError : public SourceLocationError {
public:
  explicit TypeError(const Location &location, String &&message)
      : SourceLocationError(location, move(message)) {}
};

} // namespace amelia
