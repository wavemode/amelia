#pragma once

#include "builtin/data/builtin_kind.hpp"
#include "type/data/type.hpp"

namespace amelia {

struct BuiltinType : Type {
  BuiltinKind kind;

  explicit BuiltinType(BuiltinKind kind) : kind(kind) {}
};

} // namespace amelia
