#include "constant_type.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize ConstantType::serialize() const {
  String repr("Const[");
  value->serialize().to_string(repr);
  repr.append("]");
  return Serialize::literal(move(repr));
}

Flex<Type> make_constant_type(Flex<Value> value) {
  auto result = emplace_flex<ConstantType>();
  result->value = move(value);
  return result;
}

} // namespace amelia
