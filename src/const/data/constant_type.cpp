#include "constant_type.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize ConstantType::serialize() const {
  String repr("Const[");
  value->serialize().to_string(repr);
  repr.append("]");
  return Serialize::literal(move(repr));
}

} // namespace amelia
