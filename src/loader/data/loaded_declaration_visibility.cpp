#include "loaded_declaration_visibility.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize serialize_loaded_declaration_visibility(const LoadedDeclarationVisibility &visibility) {
  String result;
  serialize_declaration_visibility(visibility.visibility).to_string(result);

  if (visibility.scope.has_value()) {
    result.append(" (");
    visibility.scope.value().to_string(result);
    result.append(")");
  }

  return Serialize::quoted(result);
}

} // namespace amelia
