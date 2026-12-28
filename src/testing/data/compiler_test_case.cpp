#include "compiler_test_case.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize CompilerTestCase::serialize() const {
  Serialize result;
  result.set_object_name("CompilerTestCase");
  result.add_object_field("should_error", Serialize::of(should_error));
  result.add_object_field("name", Serialize::quoted(name));

  Serialize directives_ser;
  for (const auto &directive : directives) {
    Serialize directive_ser;
    directive_ser.set_object_name("CompilerTestCaseDirective");
    directive_ser.add_object_field(
        "kind", serialize_compiler_test_case_directive_kind(directive.kind)
    );
    directive_ser.add_object_field("header", Serialize::quoted(String(directive.header)));
    directive_ser.add_object_field("body", Serialize::quoted(String(directive.body)));
    directives_ser.add_list_item(move(directive_ser));
  }
  result.add_object_field("directives", move(directives_ser));

  return result;
}

} // namespace amelia
