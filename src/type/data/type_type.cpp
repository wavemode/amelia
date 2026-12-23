#include "type_type.hpp"

#include "util/data/flex.hpp"
#include "util/data/serialize.hpp"

namespace amelia {

Serialize TypeType::serialize() const { throw_not_implemented(); }

Flex<Type> make_type_type() { throw_not_implemented(); }

} // namespace amelia
