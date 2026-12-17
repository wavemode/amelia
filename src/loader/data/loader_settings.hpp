#pragma once

#include "util/data/file_path.hpp"
#include "util/data/set.hpp"

namespace amelia {

struct LoaderSettings {
  Set<FilePath> search_path;
};

} // namespace amelia
