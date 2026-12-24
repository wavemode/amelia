#include "type_type.hpp"

#include "util/data/flex.hpp"
#include "util/data/serialize.hpp"

namespace amelia {

Serialize TypeType::serialize() const { throw_not_implemented(); }

Flex<Type> make_type_type(Flex<Type> type) {
  auto result = emplace_flex<TypeType>();
  result->type = move(type);
  return result;
}

} // namespace amelia
