#include "bitint_type.hpp"

#include "util/data/serialize.hpp"
#include "util/data/text_utils.hpp"

namespace amelia {

Serialize BitintType::serialize() const {
  String repr;
  if (!is_signed) {
    repr.append('u');
  }
  repr.append("bitint[");
  TextUtils::to_string(repr, bits);
  repr.append(']');
  return Serialize::literal(move(repr));
}

} // namespace amelia
