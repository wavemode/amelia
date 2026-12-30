#include "main.hpp"

#include "bitint/data/bitint_type.hpp"
#include "builtin/data/builtin_type.hpp"
#include "builtin/logic/main.hpp"
#include "const/data/constant_type.hpp"
#include "const/logic/main.hpp"
#include "util/data/utility.hpp"

namespace amelia {

bool unify_types(Type &from, Type &to) {
  if (is_never_type(from) || is_unknown_type(to)) {
    return true;
  }

  if (from.is<ConstantType>()) {
    return unify_const_type(from, to);
  }

  if (from.is<BuiltinType>() || from.is<BitintType>()) {
    return unify_builtin_types(from, to);
  }

  return false;
}

} // namespace amelia
