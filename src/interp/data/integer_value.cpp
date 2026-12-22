#include "integer_value.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize IntegerValue::serialize() const { return Serialize::of(num); }

} // namespace amelia
