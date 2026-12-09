#pragma once

#include <cstdint>

#include "util/data/char_iterator.hpp"
#include "util/data/file_path.hpp"
#include "util/data/ref.hpp"

namespace amelia {

struct AbstractString;

struct Location {
  ConstRef<FilePath> filename;
  CharIterator position;
  uint32_t line;
  uint32_t column;

  void to_string(AbstractString &output) const;

  bool operator==(const Location &other) const {
    return *filename == *other.filename && line == other.line && column == other.column;
  }

  bool operator!=(const Location &other) const { return !(*this == other); }
};

} // namespace amelia
