#include "directives.hpp"

#include "testing/data/compiler_test_case.hpp"
#include "testing/data/compiler_test_case_directive.hpp"
#include "testing/data/structured_compiler_test_case.hpp"
#include "util/data/file_path.hpp"
#include "util/data/option.hpp"
#include "util/data/text_utils.hpp"

namespace amelia {

namespace {

struct DirectiveParserState {
  StructuredCompilerTestCase &result;
  size_t current_position;
  Option<CompilerTestCaseDirective> current_directive;
  Option<size_t> current_directive_header_end;
  char previous_char;
};

DirectiveParserState init_state(StructuredCompilerTestCase &test_case) {
  return DirectiveParserState{
      .result = test_case,
      .current_position = 0,
      .current_directive = {},
      .current_directive_header_end = {},
      .previous_char = '\n',
  };
}

size_t bytes_remaining(const DirectiveParserState &state) {
  return state.result.test_case.input.size() - state.current_position;
}

bool at_end(const DirectiveParserState &state) {
  return state.current_position >= state.result.test_case.input.size();
}

void advance(DirectiveParserState &state) {
  state.previous_char = state.result.test_case.input.data()[state.current_position++];
}

char peek(const DirectiveParserState &state, size_t offset = 0) {
  return state.result.test_case.input.data()[state.current_position + offset];
}

bool at_whitespace(const DirectiveParserState &state) {
  return TextUtils::is_whitespace(peek(state));
}

void skip_whitespace(DirectiveParserState &state) {
  while (!at_end(state) && at_whitespace(state)) {
    advance(state);
  }
}

Text make_slice(const DirectiveParserState &state, size_t start, size_t end) {
  if (end > state.result.test_case.input.size()) {
    end = state.result.test_case.input.size();
  }
  return TextUtils::substr_bytes(state.result.test_case.input, start, end);
}

bool at_beginning_of_directive(const DirectiveParserState &state) {
  return bytes_remaining(state) >= 4 && peek(state, 0) == '/' && peek(state, 1) == '/' &&
         peek(state, 2) == ' ' && peek(state, 3) == '@';
}

Text parse_directive_name(DirectiveParserState &state) {
  size_t start = state.current_position;
  while (!at_end(state) && !at_whitespace(state)) {
    advance(state);
  }
  return make_slice(state, start, state.current_position);
}

Text parse_directive_header(DirectiveParserState &state) {
  skip_whitespace(state);
  size_t start = state.current_position;
  while (!at_end(state) && peek(state) != '\n') {
    advance(state);
  }
  return make_slice(state, start, state.current_position);
}

void start_new_directive(DirectiveParserState &state) {
  auto &current_directive = state.current_directive.emplace();
  state.current_position += 4;
  current_directive.name = parse_directive_name(state);
  current_directive.header = parse_directive_header(state);

  // skip newline after header
  if (!at_end(state) && peek(state) == '\n') {
    advance(state);
  }

  state.current_directive_header_end = state.current_position;
}

void complete_current_directive(DirectiveParserState &state) {
  if (!state.current_directive.has_value()) {
    return;
  }
  auto &current_directive = state.current_directive.value();
  current_directive.body =
      make_slice(state, state.current_directive_header_end.value(), state.current_position);
  state.result.directives.push_back(current_directive);
  state.current_directive.clear();
  state.current_directive_header_end.clear();
}

} // namespace

StructuredCompilerTestCase parse_directives(const CompilerTestCase &input) {
  StructuredCompilerTestCase result{input, {}};
  auto state = init_state(result);
  while (!at_end(state)) {
    if (state.previous_char == '\n' && at_beginning_of_directive(state)) {
      complete_current_directive(state);
      start_new_directive(state);
    } else {
      advance(state);
    }
  }
  complete_current_directive(state);
  return result;
}

} // namespace amelia
