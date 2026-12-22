#include "directives.hpp"

#include "testing/data/compiler_test_case.hpp"
#include "testing/data/compiler_test_case_directive.hpp"
#include "testing/data/structured_compiler_test_case.hpp"
#include "util/data/file_path.hpp"
#include "util/data/option.hpp"
#include "util/data/pair.hpp"
#include "util/data/ref.hpp"
#include "util/data/text_utils.hpp"

namespace amelia {

namespace {

struct DirectiveParserState {
  StructuredCompilerTestCase &result;
  Text input;
  size_t current_position;
  Option<CompilerTestCaseDirective> current_directive;
  Option<size_t> current_directive_header_end;
  char previous_char;
  bool saw_case;
};

DirectiveParserState init_state(StructuredCompilerTestCase &test_case, Text input) {
  return DirectiveParserState{
      .result = test_case,
      .input = input,
      .current_position = 0,
      .current_directive = {},
      .current_directive_header_end = {},
      .previous_char = '\n',
      .saw_case = false,
  };
}

size_t bytes_remaining(const DirectiveParserState &state) {
  return state.input.size() - state.current_position;
}

bool at_end(const DirectiveParserState &state) {
  return state.current_position >= state.input.size();
}

void advance(DirectiveParserState &state) {
  state.previous_char = state.input.data()[state.current_position++];
}

char peek(const DirectiveParserState &state, size_t offset = 0) {
  return state.input.data()[state.current_position + offset];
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
  if (end > state.input.size()) {
    end = state.input.size();
  }
  return TextUtils::substr_bytes(state.input, start, end);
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
  auto result = make_slice(state, start, state.current_position);
  if (result == "case" || result == "error_case") {
    state.saw_case = true;
  }
  return result;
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
  current_directive.name = String(parse_directive_name(state));
  current_directive.header = String(parse_directive_header(state));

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
      String(make_slice(state, state.current_directive_header_end.value(), state.current_position));
  state.result.directives.push_back(current_directive);
  state.current_directive.clear();
  state.current_directive_header_end.clear();
}

void get_test_case_pairs(List<Pair<Text, Text>> &output, const CompilerTestCaseDirective &input) {
  List<Text> lines;
  TextUtils::split(lines, input.body, "\n");
  for (const auto line : lines) {
    if (!TextUtils::is_whitespace(line)) {
      List<Text> parts;
      TextUtils::split(parts, line, ":");
      if (parts.size() != 2) {
        throw_runtime_error("Invalid case directive field");
      }
      output.push_back({TextUtils::trim(parts[0]), TextUtils::trim(parts[1])});
    }
  }
}

void replace_all_pairs(String &output, Text input, ConstSlice<Pair<Text, Text>> pairs) {
  String temp_buf;
  String replacer_buf;
  output.assign(input);
  for (const auto &pair : pairs) {
    replacer_buf.clear();
    replacer_buf.append('$');
    replacer_buf.append(pair.first);
    temp_buf = move(output);
    TextUtils::replace_all_into(output, temp_buf, replacer_buf, pair.second);
  }
}

void apply_case_directive(
    CompilerTestCaseDirective &output_directive,
    const CompilerTestCaseDirective &case_directive,
    const CompilerTestCaseDirective &non_case_directive
) {
  List<Pair<Text, Text>> replacement_pairs;
  get_test_case_pairs(replacement_pairs, case_directive);

  output_directive.name = non_case_directive.name;
  replace_all_pairs(output_directive.header, non_case_directive.header, replacement_pairs.data());
  replace_all_pairs(output_directive.body, non_case_directive.body, replacement_pairs.data());
}

void expand_all_case_directives(
    List<StructuredCompilerTestCase> &output, const StructuredCompilerTestCase &input
) {

  List<ConstRef<CompilerTestCaseDirective>> case_directives;
  List<ConstRef<CompilerTestCaseDirective>> non_case_directives;
  for (const auto &directive : input.directives) {
    if (directive.name.text() == "case" || directive.name.text() == "error_case") {
      case_directives.push_back(directive);
    } else {
      non_case_directives.push_back(directive);
    }
  }

  for (const auto case_directive : case_directives) {
    auto &test_case = output.emplace_back();
    test_case.should_error = case_directive->name == "error_case";
    test_case.name.assign(case_directive->header);
    for (const auto &non_case_directive : non_case_directives) {
      auto &new_directive = test_case.directives.emplace_back();
      apply_case_directive(new_directive, case_directive, non_case_directive);
    }
  }
}

bool filename_indicates_error_case(Text filename) {
  FilePath path(filename);
  return path.num_parts() > 0 &&
         TextUtils::starts_with(path.parts()[path.num_parts() - 1], "error_");
}

} // namespace

void parse_directives(List<StructuredCompilerTestCase> &output, const CompilerTestCase &input) {
  StructuredCompilerTestCase result;
  auto state = init_state(result, input.input);
  while (!at_end(state)) {
    if (state.previous_char == '\n' && at_beginning_of_directive(state)) {
      complete_current_directive(state);
      start_new_directive(state);
    } else {
      advance(state);
    }
  }
  complete_current_directive(state);
  if (state.saw_case) {
    expand_all_case_directives(output, result);
  } else {
    result.name.assign(input.filename);
    result.should_error = filename_indicates_error_case(input.filename);
    output.push_back(move(result));
  }
}

} // namespace amelia
