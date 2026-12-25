#pragma once

namespace amelia {

struct Type;
struct Declaration;

void remove_const_type_from_decl(Declaration &decl);

bool unify_const_type(Type &from, Type &to);

} // namespace amelia
