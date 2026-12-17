#pragma once

#include "source/data/source_location_error.hpp"

namespace amelia {

class LoaderError : public SourceLocationError {
public:
  explicit LoaderError(const Location &location, String &&message)
      : SourceLocationError(location, move(message)) {}
};

} // namespace amelia
