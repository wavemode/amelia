#include "main.hpp"
#include "type/logic/main.hpp"

#include "const/data/constant_type.hpp"
#include "decl/data/declaration.hpp"
#include "interp/logic/eval.hpp"
#include "util/data/flex.hpp"

namespace amelia {

void remove_const_type_from_decl(Declaration &decl) {
  Option<Flex<Type>> &type_opt = decl.type.value();
  if (!type_opt.has_value()) {
    return;
  }

  Flex<Type> &type = type_opt.value();
  if (!type->is<ConstantType>()) {
    return;
  }

  type = type->as<ConstantType>().type;
}

bool unify_const_type(Type &from, Type &to) {
  auto &from_const_type = from.as<ConstantType>();
  if (to.is<ConstantType>()) {
    return values_equal(from_const_type.value, to.as<ConstantType>().value);
  }
  auto result = unify_types(from_const_type.type, to);
  return result;
}

} // namespace amelia
