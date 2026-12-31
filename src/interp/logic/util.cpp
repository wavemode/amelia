#include "util.hpp"

#include "builtin/logic/main.hpp"
#include "const/data/constant_type.hpp"
#include "interp/data/integer_value.hpp"
#include "util/data/flex.hpp"
#include "util/data/integer.hpp"

namespace amelia {

namespace {

void normalize_integer_value(IntegerValue &value) {
  auto max_value = max_value_of_type(value.type);
  auto min_value = min_value_of_type(value.type);
  if (value.num > max_value) {
    value.num -= max_value;
    value.num %= (max_value - min_value + 1);
    --value.num;
    value.num += min_value;
  } else if (value.num < min_value) {
    value.num -= min_value;
    value.num.negate();
    value.num %= (max_value - min_value + 1);
    --value.num;
    value.num -= max_value;
    value.num.negate();
  }
}

auto unknown_value = IntegerValue{};

} // namespace

Flex<Value> value_with_type(Flex<Value> value, Flex<Type> type) {
  if (type->is<ConstantType>()) {
    return value_with_type(move(value), type->as<ConstantType>().value->type);
  }

  value->type = move(type);
  normalize_value(value);
  return value;
}

Flex<Value> make_unknown_value() { return Flex<Value>::of_global(unknown_value); }

bool is_unknown_value(const Value &value) { return &value == &unknown_value; }

void normalize_value(Value &value) {
  if (value.is<IntegerValue>()) {
    normalize_integer_value(value.as<IntegerValue>());
  }
}

} // namespace amelia
