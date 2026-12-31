#include "compiler_test_cases.hpp"

#include "source/data/source_location_error.hpp"
#include "testing/data/compiler_test_case.hpp"
#include "testing/data/compiler_test_case_file.hpp"
#include "testing/data/compiler_test_case_outcome.hpp"
#include "testing/data/compiler_test_execution_context.hpp"
#include "testing/interface/test_case_runner.hpp"
#include "util/data/box.hpp"
#include "util/data/file_path.hpp"
#include "util/data/pair.hpp"
#include "util/data/ref.hpp"
#include "util/data/runtime_error.hpp"
#include "util/data/serialize.hpp"
#include "util/data/text_utils.hpp"
#include "util/interface/environment_reader.hpp"
#include "util/interface/file_loader.hpp"
#include "util/interface/file_writer.hpp"
#include "util/interface/filesystem_walker.hpp"
#include "util/interface/printer.hpp"

namespace amelia {

namespace {

CompilerTestCaseDirectiveKind directive_kind_from_name(Text name) {
  if (name == "path") {
    return CompilerTestCaseDirectiveKind::PATH;
  } else if (name == "file") {
    return CompilerTestCaseDirectiveKind::FILE;
  } else if (name == "main") {
    return CompilerTestCaseDirectiveKind::MAIN;
  } else if (name == "case") {
    return CompilerTestCaseDirectiveKind::CASE;
  } else if (name == "error_case") {
    return CompilerTestCaseDirectiveKind::ERROR_CASE;
  } else if (name == "expected_output") {
    return CompilerTestCaseDirectiveKind::EXPECTED_OUTPUT;
  }

  String error_message("invalid directive name '");
  error_message.append(name);
  error_message.append('\'');
  throw RuntimeError(move(error_message));
}

struct DirectiveParserState {
  size_t index;
  Text input;
  Ref<List<CompilerTestCaseDirective>> output;
  ConstRef<FilePath> path;
  Option<CompilerTestCaseDirective> directive_in_progress;
  Option<size_t> directive_start_index;

  char peek(int64_t n = 0) const {
    return input.data()[static_cast<size_t>(static_cast<int64_t>(index) + n)];
  }

  char advance(size_t n = 1) {
    char next_char = peek();
    index += n;
    return next_char;
  }

  size_t chars_remaining() const { return input.size() - index; }

  bool at_end() const { return chars_remaining() == 0; }

  Text make_slice(size_t start, size_t end) const {
    return TextUtils::substr_bytes(input, start, end);
  }

  void skip_until_whitespace() {
    while (!at_end() && !TextUtils::is_whitespace(peek())) {
      advance();
    }
  }

  void skip_until_newline() {
    while (!at_end() && peek() != '\n') {
      advance();
    }
  }

  Text parse_directive_name() {
    size_t start_index = index;
    skip_until_whitespace();
    return make_slice(start_index, index);
  }

  Text parse_directive_header() {
    size_t start_index = index;
    skip_until_newline();
    return TextUtils::trim(make_slice(start_index, index));
  }

  bool at_start_of_directive() const {
    if (index == 0 || peek(-1) == '\n') {
      return chars_remaining() >= 4 && peek(0) == '/' && peek(1) == '/' && peek(2) == ' ' &&
             peek(3) == '@';
    }

    return false;
  }

  bool at_start_of_comment() const {
    return chars_remaining() >= 2 && peek(0) == '/' && peek(1) == '*';
  }

  void skip_comment() {
    advance(2);
    while (!at_end()) {
      if (chars_remaining() >= 2 && peek(0) == '*' && peek(1) == '/') {
        advance(2);
        return;
      } else {
        advance();
      }
    }
  }

  void start_new_directive() {
    advance(4); // skip '// @'

    auto &current_directive = directive_in_progress.emplace();
    current_directive.kind = directive_kind_from_name(parse_directive_name());
    current_directive.header = String(parse_directive_header());

    if (!at_end() && peek() == '\n') {
      advance();
    }

    directive_start_index = index;
  }

  void complete_current_directive() {
    if (!directive_in_progress.has_value()) {
      if (at_end() && output->size() == 0) {
        // if we reach the end of the file without encountering any directives, we should pretend
        // the entire file is the body of a "FILE" directive, whose header is the fie path
        make_full_file_directive();
      }

      return;
    }

    auto &current_directive = directive_in_progress.value();
    current_directive.body = String(make_slice(directive_start_index.value(), index));
    output->push_back(move(current_directive));
    directive_in_progress.clear();
    directive_start_index.clear();
  }

  void make_full_file_directive() {
    auto &directive = output->emplace_back();
    directive.kind = CompilerTestCaseDirectiveKind::FILE;
    path->to_string(directive.header);
    directive.body = String(make_slice(0, input.size()));
  }

  void parse_directives() {
    while (!at_end()) {
      if (at_start_of_comment()) {
        skip_comment();
      } else if (at_start_of_directive()) {
        complete_current_directive();
        start_new_directive();
      } else {
        advance();
      }
    }
    complete_current_directive();
  }
};

void parse_directives(List<CompilerTestCaseDirective> &output, Text input, const FilePath &path) {
  DirectiveParserState{
      .index = 0,
      .input = input,
      .output = output,
      .path = path,
      .directive_in_progress = {},
      .directive_start_index = {}
  }.parse_directives();
}

void collect_test_case_fields(
    List<Pair<Text, Text>> &output, const CompilerTestCaseDirective &case_directive
) {
  List<Text> lines;
  TextUtils::split(lines, case_directive.body, "\n");

  List<Text> line_parts;
  for (auto line : lines) {
    if (TextUtils::trim(line).size() == 0) {
      continue;
    }
    line_parts.clear();
    TextUtils::split(line_parts, line, ":", 1);
    if (line_parts.size() != 2) {
      String error_message("invalid test case directive in body '");
      error_message.append(case_directive.body);
      error_message.append('\'');
      throw RuntimeError(move(error_message));
    }
    output.push_back(Pair(TextUtils::trim(line_parts[0]), TextUtils::trim(line_parts[1])));
  }
}

void replace_all_pairs(String &output, ConstSlice<Pair<Text, Text>> pairs) {
  String temp{};
  String replace_buf;

  for (const auto &pair : pairs) {
    temp = move(output);
    replace_buf.clear();
    replace_buf.append('$');
    replace_buf.append(pair.first);
    TextUtils::replace_all_into(output, temp, replace_buf, pair.second);
  }
}

void apply_case_directive(
    CompilerTestCaseDirective &output,
    const CompilerTestCaseDirective &non_case_directive,
    const CompilerTestCaseDirective &case_directive
) {
  output = non_case_directive;

  List<Pair<Text, Text>> replacement_pairs;
  collect_test_case_fields(replacement_pairs, case_directive);

  replace_all_pairs(output.header, replacement_pairs.data());
  replace_all_pairs(output.body, replacement_pairs.data());
}

bool should_error_based_on_filename(const FilePath &path) {
  return path.num_parts() > 0 &&
         TextUtils::starts_with(path.parts()[path.num_parts() - 1], "error_");
}

void generate_test_cases(
    List<CompilerTestCase> &output,
    ConstSlice<CompilerTestCaseDirective> directives,
    const FilePath &path
) {
  bool saw_case = false;
  for (const auto &case_directive : directives) {
    if (case_directive.kind == CompilerTestCaseDirectiveKind::CASE ||
        case_directive.kind == CompilerTestCaseDirectiveKind::ERROR_CASE) {
      saw_case = true;
      auto &new_case = output.emplace_back();
      new_case.should_error = case_directive.kind == CompilerTestCaseDirectiveKind::ERROR_CASE;
      new_case.name = case_directive.header;

      for (const auto &non_case_directive : directives) {
        if (non_case_directive.kind != CompilerTestCaseDirectiveKind::CASE &&
            non_case_directive.kind != CompilerTestCaseDirectiveKind::ERROR_CASE &&
            non_case_directive.kind != CompilerTestCaseDirectiveKind::EXPECTED_OUTPUT) {
          apply_case_directive(
              new_case.directives.emplace_back(), non_case_directive, case_directive
          );
        }
      }
    }
  }

  if (!saw_case) {
    auto &new_case = output.emplace_back();
    new_case.directives.append(directives);
    new_case.should_error = should_error_based_on_filename(path);
    new_case.name = String(path);
  }
}

void parse_test_cases(CompilerTestCaseFile &output) {
  parse_directives(output.directives, output.text_contents, output.path);
  generate_test_cases(output.test_cases, output.directives.data(), output.path);
}

void get_verbose_setting(CompilerTestExecutionSettings &output, IEnvironmentReader &env_reader) {
  String result;
  env_reader.get_env(result, String::from("AMELIA_TEST_VERBOSE"));
  output.verbose = result.text() == "1" || result.text() == "true";
}

void get_update_test_cases_setting(
    CompilerTestExecutionSettings &output, IEnvironmentReader &env_reader
) {
  String result;
  env_reader.get_env(result, String::from("AMELIA_UPDATE_TEST_CASES"));
  output.update_test_cases = result.text() == "1" || result.text() == "true";
}

void get_test_case_filter_setting(
    CompilerTestExecutionSettings &output, IEnvironmentReader &env_reader
) {
  String result;
  env_reader.get_env(result, String::from("AMELIA_TEST_CASE_FILTER"));
  if (result.size() > 0) {
    output.test_case_filter = move(result);
  }
}

void collect_am_files_in_dir(
    List<FilePath> &output, IFilesystemWalker &filesystem_walker, const FilePath &base_path
) {
  auto base_path_str = String(base_path);

  List<FilePath> paths;
  filesystem_walker.walk(paths, base_path_str);
  for (auto &path : paths) {
    if (path.extension() == ".am") {
      output.push_back(move(path));
    }
  }
}

void updated_expected_output(
    IFileWriter &file_writer, const CompilerTestCaseFile &file, const String &expected_output
) {
  String output;
  bool saw_expected_output = false;
  for (const auto &directive : file.directives) {
    output.append("// @");
    serialize_compiler_test_case_directive_kind(directive.kind).to_string(output);
    output.append(' ');
    output.append(directive.header);
    output.append('\n');
    if (directive.kind == CompilerTestCaseDirectiveKind::EXPECTED_OUTPUT) {
      saw_expected_output = true;
      output.append(expected_output);
    } else {
      output.append(directive.body);
    }
  }
  if (!saw_expected_output) {
    output.append("\n// @expected_output \n");
    output.append(expected_output);
  }
  file_writer.write_file(file.path, output);
}

Option<ConstRef<CompilerTestCaseDirective>> find_expected_output_directive(
    const CompilerTestCaseFile &file
) {
  for (const auto &directive : file.directives) {
    if (directive.kind == CompilerTestCaseDirectiveKind::EXPECTED_OUTPUT) {
      return ConstRef(directive);
    }
  }

  return {};
}

} // namespace

bool test_case_file_should_execute(
    const FilePath &path, const CompilerTestExecutionSettings &settings
) {
  return !settings.test_case_filter.has_value() ||
         TextUtils::contains(String(path), settings.test_case_filter.value());
}

void load_test_case_file(
    CompilerTestCaseFile &output, IFileLoader &file_loader, const FilePath &path
) {
  file_loader.load_file(output.text_contents, path);
  output.path = path;
  parse_test_cases(output);
}

void get_test_execution_settings(
    CompilerTestExecutionSettings &output, IEnvironmentReader &env_reader
) {
  get_verbose_setting(output, env_reader);
  get_update_test_cases_setting(output, env_reader);
  get_test_case_filter_setting(output, env_reader);
}

void collect_test_cases(
    List<Box<CompilerTestCaseFile>> &output,
    IFilesystemWalker &filesystem_walker,
    IFileLoader &file_loader,
    IPrinter &printer,
    const CompilerTestExecutionSettings &settings,
    Text root_directory
) {
  printer.print("Collecting test case files from ");
  printer.print(root_directory);
  printer.print(" ... ");

  FilePath root_dir_path(root_directory);
  List<FilePath> am_paths;
  collect_am_files_in_dir(am_paths, filesystem_walker, root_dir_path);

  for (const auto &path : am_paths) {
    if (!test_case_file_should_execute(path, settings)) {
      continue;
    }
    load_test_case_file(
        *output.emplace_back(Box<CompilerTestCaseFile>::emplace()), file_loader, path
    );
  }

  printer.println("done");
}

CompilerTestExecutionOutcome execute_test_case(
    ITestCaseRunner &test_case_runner,
    IFileWriter &file_writer,
    IPrinter &printer,
    const CompilerTestExecutionSettings &settings,
    const CompilerTestCaseFile &file
) {
  if (settings.verbose) {
    printer.print("Executing test case file ");
    printer.println(String(file.path));
  }

  String test_output;
  bool did_error = false;
  size_t i = 0;
  for (const auto &test_case : file.test_cases) {
    if (settings.verbose) {
      printer.print("Executing test case ");
      printer.print(test_case.name);
      printer.print("... ");
    }

    test_output.append("Test Case: ");
    test_output.append(test_case.name);
    test_output.append('\n');
    try {
      test_case_runner.run_test_case(test_output, test_case);
    } catch (const SourceLocationError &err) {
      did_error = true;

      if (!test_case.should_error) {
        String error_message("Test case '");
        error_message.append(test_case.name);
        error_message.append("' in file '");
        file.path.to_string(error_message);
        error_message.append("' raised an unexpected error: ");
        error_message.append(Text::from(err.what()));
        throw RuntimeError(move(error_message));
      }

      test_output.append("ERROR(");
      test_output.append(Text::from(err.what()));
      test_output.append(")\n");
    }

    if (!did_error && test_case.should_error) {
      String error_message("Test case '");
      error_message.append(test_case.name);
      error_message.append("' in file '");
      file.path.to_string(error_message);
      error_message.append("' was expected to raise an error but raised none");
      throw RuntimeError(move(error_message));
    }

    if (i++ < file.test_cases.size() - 1) {
      test_output.append('\n');
    }

    if (settings.verbose) {
      printer.println("done");
    }
  }

  const auto expected_output = find_expected_output_directive(file);

  if (settings.verbose) {
    printer.print("File ");
    printer.print(String(file.path));
  }
  if (expected_output.has_value() && test_output.text() == expected_output.value()->body.text()) {
    if (settings.verbose) {
      printer.println(": SUCCESS");
    }
    return {};
  } else if (settings.update_test_cases) {
    if (settings.verbose) {
      printer.println(": UPDATE");
    }
    updated_expected_output(file_writer, file, test_output);
    return {.updated = true};
  } else {
    if (settings.verbose) {
      printer.println(": FAIL");
    }
    return {.failed = true};
  }
}

} // namespace amelia
