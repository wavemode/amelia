#include "compiler_test_case_file.hpp"

#include "util/data/serialize.hpp"

namespace amelia {

Serialize CompilerTestCaseFile::serialize() const {
  Serialize result;
  result.set_object_name("CompilerTestCaseFile");

  result.add_object_field("path", Serialize::quoted(String(path)));
  if (expected_output.has_value()) {
    result.add_object_field("expected_output", Serialize::quoted(String(expected_output.value())));
  }

  Serialize test_cases_list;
  for (const auto &test_case : test_cases) {
    test_cases_list.add_list_item(test_case.serialize());
  }
  result.add_object_field("test_cases", move(test_cases_list));

  return result;
}

} // namespace amelia
