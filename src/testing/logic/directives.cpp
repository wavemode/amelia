#include "directives.hpp"

#include "testing/data/structured_compiler_test_case.hpp"
#include "util/data/file_path.hpp"
#include "util/data/slice.hpp"
#include "util/data/text.hpp"
#include "util/data/text_utils.hpp"

namespace amelia {

namespace {

struct DirectiveParserState {
  Text input;
  size_t index;
};

bool is_next(const DirectiveParserState &state, Text str) {
  auto str_data = str.data();
  if (state.index + str.size() > state.input.size()) {
    return false;
  }
  for (size_t i = 0; i < str.size(); ++i) {
    if (state.input.data()[state.index + i] != str_data[i]) {
      return false;
    }
  }
  return true;
}

bool at_end(const DirectiveParserState &state) { return state.index == state.input.size(); }

void skip(DirectiveParserState &state, size_t count) {
  state.index += count;
  if (state.index > state.input.size()) {
    state.index = state.input.size();
  }
}

void skip_to_next_line(DirectiveParserState &state) {
  while (!at_end(state)) {
    if (state.input.data()[state.index] == '\n') {
      ++state.index;
      return;
    }
    ++state.index;
  }
}

void skip_non_breaking_whitespace(DirectiveParserState &state) {
  while (!at_end(state)) {
    char ch = state.input.data()[state.index];
    if (ch == ' ' || ch == '\t') {
      ++state.index;
    } else {
      return;
    }
  }
}

void parse_path_directive(StructuredCompilerTestCase &test_case, DirectiveParserState &state) {
  skip(state, Text("// path:").size());
  skip_non_breaking_whitespace(state);
  size_t path_start_index = state.index;
  skip_to_next_line(state);
  size_t path_length = state.index - path_start_index;

  auto path = TextUtils::trim(TextUtils::slice_bytes(state.input, path_start_index, path_length));
  test_case.path.push_back({path});
}

void parse_file_directive(StructuredCompilerTestCase &test_case, DirectiveParserState &state) {
  skip(state, Text("// file:").size());
  skip_non_breaking_whitespace(state);
  size_t file_path_start_index = state.index;
  skip_to_next_line(state);
  size_t file_path_length = state.index - file_path_start_index;
  auto file_path =
      TextUtils::trim(TextUtils::slice_bytes(state.input, file_path_start_index, file_path_length));

  size_t file_contents_start_index = state.index;
  while (!at_end(state)) {
    if (is_next(state, "// file:")) {
      break;
    }
    skip_to_next_line(state);
  }
  size_t file_contents_length = state.index - file_contents_start_index;
  auto file_contents =
      TextUtils::slice_bytes(state.input, file_contents_start_index, file_contents_length);

  test_case.files.push_back({FilePath(file_path), file_contents});
}

void parse_main_module_directive(
    StructuredCompilerTestCase &test_case, DirectiveParserState &state
) {
  if (test_case.main_module.has_value()) {
    throw_runtime_error("Duplicate main module directive");
  }

  skip(state, Text("// main:").size());
  skip_non_breaking_whitespace(state);
  size_t module_name_start_index = state.index;
  skip_to_next_line(state);
  size_t module_name_length = state.index - module_name_start_index;
  auto module_name = TextUtils::trim(
      TextUtils::slice_bytes(state.input, module_name_start_index, module_name_length)
  );
  test_case.main_module = module_name;
}

void parse_next_directive(StructuredCompilerTestCase &test_case, DirectiveParserState &state) {
  if (is_next(state, "// path:")) {
    parse_path_directive(test_case, state);
  } else if (is_next(state, "// file:")) {
    parse_file_directive(test_case, state);
  } else if (is_next(state, "// main:")) {
    parse_main_module_directive(test_case, state);
  } else {
    skip_to_next_line(state);
  }
}

} // namespace

void parse_directives(StructuredCompilerTestCase &result, const CompilerTestCase &test_case) {
  DirectiveParserState state{test_case.input, 0};
  while (!at_end(state)) {
    parse_next_directive(result, state);
  }
}

} // namespace amelia
