#include "util.hpp"

#include "builtin/logic/main.hpp"
#include "util/data/flex.hpp"
#include "util/data/integer.hpp"
#include "util/data/utility.hpp"

namespace amelia {

Integer overflow_integer_into_type_range(Integer value, const Type &type) {
  if (!is_fixed_range_integral_type(type)) {
    return value;
  }

  throw_not_implemented();
}

} // namespace amelia
