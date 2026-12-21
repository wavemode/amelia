#include "value.hpp"

#include "interp/data/primitive_number_value.hpp"
#include "util/data/flex.hpp"

namespace amelia {

namespace {

auto unknown_value = PrimitiveNumberValue{};

}

Flex<Value> make_unknown_value() { return Flex<Value>::of_global(unknown_value); }

bool is_unknown_value(const Value &value) { return &value == &unknown_value; }

} // namespace amelia
