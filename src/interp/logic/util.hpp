#pragma once

namespace amelia {

template <typename T> class Flex;
struct IntegerValue;
struct Type;

Integer overflow_integer_into_type_range(Integer value, const Type &type);

} // namespace amelia
