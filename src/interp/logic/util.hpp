#pragma once

namespace amelia {

template <typename T> class Flex;
struct Value;
struct Type;

void normalize_value(Value &value);

Flex<Value> value_with_type(Flex<Value> value, Flex<Type> type);

Flex<Value> make_unknown_value();

bool is_unknown_value(const Value &value);

} // namespace amelia
