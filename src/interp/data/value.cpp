#include "value.hpp"

#include "interp/data/integer_value.hpp"
#include "util/data/flex.hpp"

namespace amelia {

namespace {

auto unknown_value = IntegerValue{};

}

Flex<Value> make_unknown_value() { return Flex<Value>::of_global(unknown_value); }

bool is_unknown_value(const Value &value) { return &value == &unknown_value; }

} // namespace amelia
