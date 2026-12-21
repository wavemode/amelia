#include "bitint_value.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize BitintValue::serialize() const { return Serialize::of(value); }

} // namespace amelia
