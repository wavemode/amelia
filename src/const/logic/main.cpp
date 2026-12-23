#include "main.hpp"

#include "const/data/constant_type.hpp"
#include "decl/data/declaration.hpp"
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

} // namespace amelia
