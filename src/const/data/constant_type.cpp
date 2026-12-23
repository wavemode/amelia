#include "constant_type.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize ConstantType::serialize() const {
  String repr("Const[");
  value->serialize().to_string(repr);
  repr.append("]");
  return Serialize::literal(move(repr));
}

Flex<ConstantType> make_constant_type(Flex<Type> type, Flex<Value> value) {
  if (type->is<ConstantType>()) {
    return type.downcast<ConstantType>();
  }

  auto result = emplace_flex<ConstantType>();
  result->type = move(type);
  result->value = move(value);
  return result;
}

} // namespace amelia
