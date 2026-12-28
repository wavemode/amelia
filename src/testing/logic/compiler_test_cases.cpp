#include "compiler_test_cases.hpp"

#include "testing/data/compiler_test_case.hpp"
#include "testing/data/compiler_test_case_file.hpp"
#include "testing/data/compiler_test_case_outcome.hpp"
#include "testing/data/compiler_test_execution_context.hpp"
#include "util/data/file_path.hpp"
#include "util/data/pair.hpp"
#include "util/data/ref.hpp"
#include "util/data/text_utils.hpp"
#include "util/interface/environment_reader.hpp"
#include "util/interface/file_loader.hpp"
#include "util/interface/filesystem_walker.hpp"
#include "util/interface/printer.hpp"

namespace amelia {
//
// namespace {
//
// Text find_test_case_expected_output(const String &file_contents) {
//   const auto expected_output_section_start =
//       TextUtils::find(file_contents, COMPILER_TEST_CASE_EXPECTED_OUTPUT_HEADER);
//   if (expected_output_section_start.at_end()) {
//     return {};
//   }
//   const auto text_start =
//       expected_output_section_start.plus_bytes(COMPILER_TEST_CASE_EXPECTED_OUTPUT_HEADER.size());
//   const auto text_end =
//       TextUtils::find_after(file_contents, COMPILER_TEST_CASE_EXPECTED_OUTPUT_FOOTER,
//       text_start);
//   if (text_end.at_end()) {
//     return {};
//   }
//   return TextUtils::substr(file_contents, text_start, text_end);
// }
//
// void update_file_expected_output(
//     IFileWriter &file_writer, Text path, Text existing_contents, Text expected_output
// ) {
//   String new_file_contents;
//   const auto header = TextUtils::find(existing_contents,
//   COMPILER_TEST_CASE_EXPECTED_OUTPUT_HEADER);
//
//   new_file_contents.append(TextUtils::head(existing_contents, header));
//   new_file_contents.append(COMPILER_TEST_CASE_EXPECTED_OUTPUT_HEADER);
//   new_file_contents.append(expected_output);
//   new_file_contents.append(COMPILER_TEST_CASE_EXPECTED_OUTPUT_FOOTER);
//
//   const auto footer =
//       TextUtils::find_after(existing_contents, COMPILER_TEST_CASE_EXPECTED_OUTPUT_FOOTER,
//       header);
//   const auto tail_section =
//       footer.at_end() ? footer
//                       : footer.plus_bytes(COMPILER_TEST_CASE_EXPECTED_OUTPUT_FOOTER.size());
//
//   auto tail_text = TextUtils::tail(existing_contents, tail_section);
//   if (tail_text == "") {
//     tail_text = "\n";
//   }
//   new_file_contents.append(tail_text);
//
//   file_writer.write_file(String(path), new_file_contents);
// }
//
// void prepare_fake_file_loader(
//     FakeFileLoader &fake_file_loader, ConstSlice<CompilerTestCaseDirective> directives
// ) {
//   for (const auto &directive : directives) {
//     if (directive.name.text() == "module") {
//       fake_file_loader.add_file(FilePath(directive.header), String(directive.body));
//     }
//   }
// }
//
// void prepare_loader_search_path(
//     LoaderSettings &settings, ConstSlice<CompilerTestCaseDirective> directives
// ) {
//   for (const auto &directive : directives) {
//     if (directive.name.text() == "path") {
//       settings.search_path.add(FilePath(directive.header));
//     }
//   }
// }
//
// Text main_module_directive(ConstSlice<CompilerTestCaseDirective> directives) {
//   for (const auto &directive : directives) {
//     if (directive.name.text() == "main") {
//       return directive.header.text();
//     }
//   }
//   throw_runtime_error("No @main directive found in file");
// }
//
// } // namespace
//
// void execute_structured_test_cases(
//     AbstractString &output, IStructuredTestCaseRunner &runner, const CompilerTestCase &test_case
// ) {
//   List<StructuredCompilerTestCase> structured_compiler_test_cases;
//   parse_directives(structured_compiler_test_cases, test_case);
//
//   for (size_t i = 0; i < structured_compiler_test_cases.size(); ++i) {
//     const auto &structured_test_case = structured_compiler_test_cases[i];
//     output.append("Test Case: ");
//     output.append(structured_test_case.name);
//     output.append('\n');
//
//     bool did_error = false;
//     try {
//       runner.run_structured_test_case(output, structured_test_case);
//     } catch (const SourceLocationError &e) {
//       if (structured_compiler_test_cases.size() == 1) {
//         // delegate to higher-level handling
//         throw;
//       }
//
//       did_error = true;
//       if (structured_test_case.should_error) {
//         output.append("ERROR(\"");
//         output.append(Text::from(e.what()));
//         output.append("\")\n");
//       } else {
//         String error_message;
//         error_message.append("Structured test case '");
//         error_message.append(structured_test_case.name);
//         error_message.append("' threw an unexpected exception: ");
//         error_message.append(" (error message: \"");
//         error_message.append(Text::from(e.what()));
//         error_message.append("\")");
//         throw RuntimeError(move(error_message));
//       }
//     }
//
//     if (structured_test_case.should_error && !did_error) {
//       String error_message;
//       error_message.append("Structured test case '");
//       error_message.append(structured_test_case.name);
//       error_message.append("' expected to raise an error but raised none.");
//       throw RuntimeError(move(error_message));
//     }
//
//     if (i < structured_compiler_test_cases.size() - 1) {
//       output.append('\n');
//     }
//   }
// }
//
// void collect_test_cases(
//     IFilesystemWalker &filesystem_walker,
//     IFileLoader &file_loader,
//     IPrinter &printer,
//     IEnvironmentReader &env_reader,
//     CompilerTestCaseCollection &output,
//     Text root_directory
// ) {
//   String test_case_filter;
//   env_reader.get_env(test_case_filter, String("AMELIA_TEST_CASE_FILTER"));
//   const bool has_filter = test_case_filter != "";
//
//   printer.print("Collecting test cases from directory: ");
//   printer.println(root_directory);
//
//   const size_t num_files_before = output.paths.size();
//   filesystem_walker.walk(output.paths, root_directory);
//   for (size_t i = num_files_before; i < output.paths.size(); ++i) {
//     const String &path = output.paths[i];
//     if (!TextUtils::ends_with(path, ".am")) {
//       continue;
//     }
//
//     if (has_filter && !TextUtils::contains(path, test_case_filter)) {
//       continue;
//     }
//
//     String &file_content = output.file_contents.emplace_back();
//     file_loader.load_file(file_content, path);
//
//     const Text expected_output = find_test_case_expected_output(file_content);
//     output.test_cases.push_back(CompilerTestCase{path, file_content, expected_output});
//   }
//   output.test_cases.sort([](const CompilerTestCase &a, const CompilerTestCase &b) {
//     return a.filename < b.filename;
//   });
// }
//
// bool execute_test_case(
//     ITestCaseRunner &test_case_runner,
//     IFileWriter &file_writer,
//     IPrinter &printer,
//     CompilerTestExecutionOutcome &outcome,
//     const CompilerTestCase &test_case,
//     const CompilerTestExecutionSettings &context
// ) {
//   bool success = true;
//
//   if (context.verbose) {
//     printer.print("Executing test case: ");
//     printer.println(test_case.filename);
//   }
//
//   ++outcome.count_executed;
//   // TODO: need more robust logic for deciding that something is supposed to error
//   bool should_error = TextUtils::contains(test_case.filename, "error_");
//   bool did_error = false;
//   String actual_output;
//   try {
//     test_case_runner.run_test_case(actual_output, test_case);
//     if (should_error) {
//       printer.print("Expected test case to raise an exception but it raised none: ");
//       printer.println(test_case.filename);
//     }
//   } catch (const SourceLocationError &e) {
//     did_error = true;
//     if (!should_error) {
//       printer.print("Test case threw an unexpected exception: ");
//       printer.print(" (error message: \"");
//       printer.print(Text::from(e.what()));
//       printer.println("\")");
//     }
//     actual_output.append("ERROR(\"");
//     actual_output.append(Text::from(e.what()));
//     actual_output.append("\")\n");
//   }
//
//   if (actual_output.text() != test_case.expected_output || (should_error != did_error)) {
//     if (context.update_test_cases && (should_error == did_error)) {
//       update_file_expected_output(file_writer, test_case.filename, test_case.input,
//       actual_output); printer.print("Updated expected output for: ");
//       printer.println(test_case.filename);
//       ++outcome.count_updated;
//     } else {
//       printer.print("Test case failed: ");
//       printer.println(test_case.filename);
//       ++outcome.count_failed;
//       outcome.failed_test_cases.push_back(test_case.filename);
//       success = false;
//     }
//   }
//
//   return success;
// }
//
// CompilerTestExecutionSettings get_test_execution_context(IEnvironmentReader &env_reader) {
//   CompilerTestExecutionSettings context;
//
//   String env_value;
//   env_reader.get_env(env_value, String("AMELIA_UPDATE_TEST_CASES"));
//   if (env_value != "" && env_value != "0") {
//     context.update_test_cases = true;
//   }
//
//   env_value.clear();
//   env_reader.get_env(env_value, String("AMELIA_TEST_VERBOSE"));
//   if (env_value != "" && env_value == "0") {
//     context.verbose = true;
//   }
//
//   return context;
// }
//
// bool execute_test_case(ITestCaseRunner &test_case_runner, const CompilerTestCase &test_case) {
//   String actual_output;
//   test_case_runner.run_test_case(actual_output, test_case);
//   return actual_output.text() != test_case.expected_output;
// }
//
// bool update_expected_output(
//     ITestCaseRunner &test_case_runner, IFileWriter &file_writer, const CompilerTestCase
//     &test_case
// ) {
//   String actual_output;
//   test_case_runner.run_test_case(actual_output, test_case);
//   if (actual_output.text() == test_case.expected_output) {
//     return false;
//   }
//
//   update_file_expected_output(file_writer, test_case.filename, test_case.input, actual_output);
//
//   return true;
// }
//
// void run_lexer_test_case(AbstractString &output, const CompilerTestCase &test_case) {
//   LexerResult result(LexerContext{FilePath(test_case.filename)});
//   Lexer::tokenize(result, test_case.input);
//   const auto tokens = result.tokens();
//   for (const auto &token : tokens) {
//     token_type_to_string(output, token.type);
//     output.append("(");
//     output.append(token.contents);
//     output.append(")\n");
//   }
// }
//
// void run_parser_test_case(AbstractString &output, const CompilerTestCase &test_case) {
//   LexerResult lexer_result(LexerContext{FilePath(test_case.filename)});
//   Lexer::tokenize(lexer_result, test_case.input);
//   ParserResult parser_result;
//   Parser::parse_module(parser_result, lexer_result);
//   NodeFormatter node_formatter(parser_result);
//   node_formatter.format_node(output, parser_result.get_root_node_id());
//   output.append("\n");
// }
//
// void run_sema_test_case(AbstractString &output, const StructuredCompilerTestCase &test_case) {
//   SemaResult result;
//   SemaContext ctx;
//   ctx.result = result;
//
//   prepare_loader_search_path(ctx.loader_settings, test_case.directives.data());
//
//   FakeFileLoader file_loader;
//   prepare_fake_file_loader(file_loader, test_case.directives.data());
//   ctx.file_loader = file_loader;
//
//   analyze_module(ctx, ModuleName(main_module_directive(test_case.directives.data())));
//
//   result.serialize().to_string(output);
//   output.append('\n');
// }

namespace {

CompilerTestCaseDirectiveKind directive_kind(Text name) {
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

  throw_runtime_error("invalid directive name");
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

  Text parse_directive_name() {
    size_t start_index = index;
    skip_until_whitespace();
    return make_slice(start_index, index);
  }

  Text parse_directive_header() {
    size_t start_index = index;
    skip_until_whitespace();
    return TextUtils::trim(make_slice(start_index, index));
  }

  bool at_start_of_directive() const {
    if (index == 0 || peek(-1) == '\n') {
      return chars_remaining() >= 4 && peek(0) == '/' && peek(1) == '/' && peek(2) == ' ' &&
             peek(3) == '@';
    }

    return false;
  }

  void start_new_directive() {
    advance(4);
    auto &current_directive = directive_in_progress.emplace();
    current_directive.kind = directive_kind(parse_directive_name());
    current_directive.header = String(parse_directive_header());

    if (!at_end() && peek() == '\n') {
      advance();
    }

    directive_start_index = index;
  }

  void complete_current_directive() {
    if (!directive_in_progress.has_value()) {
      if (at_end()) {
        // if we reach the end of the file without encountering any directives, we should pretend
        // the entire file is the body of a "FILE" directive, whose header is the fie path
        make_full_file_body_directive();
      }

      return;
    }

    auto &current_directive = directive_in_progress.value();
    current_directive.body = String(make_slice(directive_start_index.value(), index));
    output->push_back(move(current_directive));
    directive_in_progress.clear();
    directive_start_index.clear();
  }

  void make_full_file_body_directive() {
    auto &directive = output->emplace_back();
    directive.kind = CompilerTestCaseDirectiveKind::FILE;
    path->to_string(directive.header);
    directive.body = String(make_slice(0, index));
  }
};

void parse_directives(List<CompilerTestCaseDirective> &output, Text input, const FilePath &path) {
  DirectiveParserState state{
      .index = 0,
      .input = input,
      .output = output,
      .path = path,
      .directive_in_progress = {},
      .directive_start_index = {}
  };

  while (!state.at_end()) {
    if (state.at_start_of_directive()) {
      state.complete_current_directive();
      state.start_new_directive();
    } else {
      state.advance();
    }
  }
  state.complete_current_directive();
}

void collect_test_case_fields(
    List<Pair<Text, Text>> &output, const CompilerTestCaseDirective &case_directive
) {
  List<Text> lines;
  TextUtils::split(lines, case_directive.body, "\n");

  List<Text> line_parts;
  for (auto line : lines) {
    line_parts.clear();
    TextUtils::split(line_parts, line, ":");
    if (line_parts.size() != 2) {
      throw_runtime_error("invalid test case directive");
    }
    output.push_back(Pair(TextUtils::trim(line_parts[0]), TextUtils::trim(line_parts[1])));
  }
}

void replace_all_pairs(String &output, ConstSlice<Pair<Text, Text>> pairs) {
  String temp;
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
         TextUtils::starts_with("error_", path.parts()[path.num_parts() - 1]);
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

      for (const auto &non_case_directive : directives) {
        if (non_case_directive.kind != CompilerTestCaseDirectiveKind::CASE &&
            non_case_directive.kind != CompilerTestCaseDirectiveKind::ERROR_CASE) {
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
  }
}

void parse_test_cases(CompilerTestCaseFile &output) {
  List<CompilerTestCaseDirective> directives;
  parse_directives(directives, output.text_contents, output.path);
  generate_test_cases(output.test_cases, directives.data(), output.path);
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
  output.verbose = result.text() == "1" || result.text() == "true";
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

void get_test_case_base_path_setting(
    CompilerTestExecutionSettings &output, IEnvironmentReader &env_reader
) {
  String result;
  env_reader.get_env(result, String::from("AMELIA_TEST_CASE_BASE_PATH"));
  if (result.size() > 0) {
    output.test_case_base_path = FilePath(result.text());
  }
}

void collect_am_files_in_dir(
    List<FilePath> &output,
    IFilesystemWalker &filesystem_walker,
    IPrinter &printer,
    const FilePath &base_path
) {
  auto base_path_str = String(base_path);

  printer.print("Collecting test case files in ");
  printer.print(base_path_str);
  printer.print("...");

  List<FilePath> paths;
  filesystem_walker.walk(paths, base_path_str);
  for (auto &path : paths) {
    if (path.extension() == ".am") {
      output.push_back(move(path));
    }
  }

  printer.println(" done");
}

void load_test_case_file(
    CompilerTestCaseFile &output, IFileLoader &file_loader, const FilePath &path
) {
  file_loader.load_file(output.text_contents, path);
  output.path = path;
  parse_test_cases(output);
}

bool is_path_contained_in_directory(const FilePath &path, const FilePath &directory) {
  if (path.num_parts() < directory.num_parts()) {
    return false;
  }

  for (size_t i = 0; i < directory.num_parts(); ++i) {
    if (path.parts()[i] != directory.parts()[i]) {
      return false;
    }
  }

  return true;
}

} // namespace

void get_test_execution_settings(
    CompilerTestExecutionSettings &output, IEnvironmentReader &env_reader
) {
  get_verbose_setting(output, env_reader);
  get_update_test_cases_setting(output, env_reader);
  get_test_case_filter_setting(output, env_reader);
  get_test_case_base_path_setting(output, env_reader);
}

void collect_test_cases(
    List<CompilerTestCaseFile> &output,
    IFilesystemWalker &filesystem_walker,
    IFileLoader &file_loader,
    IPrinter &printer,
    const CompilerTestExecutionSettings &settings,
    Text root_directory
) {
  FilePath root_dir_path(root_directory);
  List<FilePath> am_paths;
  if (settings.test_case_base_path.has_value()) {
    const auto &test_case_base_path = settings.test_case_base_path.value();
    if (is_path_contained_in_directory(root_dir_path, test_case_base_path)) {
      collect_am_files_in_dir(am_paths, filesystem_walker, printer, root_dir_path);
    } else if (is_path_contained_in_directory(test_case_base_path, root_dir_path)) {
      collect_am_files_in_dir(am_paths, filesystem_walker, printer, test_case_base_path);
    } else {
      return;
    }
  } else {
    collect_am_files_in_dir(am_paths, filesystem_walker, printer, root_dir_path);
  }

  for (const auto &path : am_paths) {
    load_test_case_file(output.emplace_back(), file_loader, path);
  }
}

CompilerTestExecutionOutcome execute_test_case(
    ITestCaseRunner &,
    IFileWriter &,
    const CompilerTestExecutionSettings &settings,
    const CompilerTestCaseFile &file
) {
  throw_not_implemented();
}

} // namespace amelia
