#pragma once

namespace amelia {

struct Type;

bool unify_types(Type &from, Type &to);

bool types_equal(Type &a, Type &b);

} // namespace amelia
