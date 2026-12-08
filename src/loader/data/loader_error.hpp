#pragma once

#include "source/data/source_location_error.hpp"

namespace amelia {

/**
 * @class LoaderError
 * @brief Exception thrown by the loader when it encounters an error.
 */
struct LoaderError : public SourceLocationError {
  LoaderError(const Location &loc, String message) noexcept;
};

} // namespace amelia
