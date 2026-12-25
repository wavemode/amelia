#include "compiler_test_cases.hpp"

#include "directives.hpp"
#include "lexer/data/lexer.hpp"
#include "lexer/data/lexer_context.hpp"
#include "lexer/data/lexer_result.hpp"
#include "lexer/data/token.hpp"
#include "parser/data/node_formatter.hpp"
#include "parser/data/parser.hpp"
#include "parser/data/parser_result.hpp"
#include "sema/data/sema_context.hpp"
#include "sema/logic/main.hpp"
#include "source/data/source_location_error.hpp"
#include "testing/data/compiler_test_case.hpp"
#include "testing/data/compiler_test_case_collection.hpp"
#include "testing/data/compiler_test_case_outcome.hpp"
#include "testing/data/compiler_test_execution_context.hpp"
#include "testing/data/fake_file_loader.hpp"
#include "testing/data/structured_compiler_test_case.hpp"
#include "testing/interface/structured_test_case_runner.hpp"
#include "testing/interface/test_case_runner.hpp"
#include "util/data/serialize.hpp"
#include "util/data/slice_utils.hpp"
#include "util/data/text_utils.hpp"
#include "util/interface/environment_reader.hpp"
#include "util/interface/file_loader.hpp"
#include "util/interface/file_writer.hpp"
#include "util/interface/filesystem_walker.hpp"
#include "util/interface/printer.hpp"

namespace amelia {

namespace {

Text find_test_case_expected_output(const String &file_contents) {
  const auto expected_output_section_start =
      TextUtils::find(file_contents, COMPILER_TEST_CASE_EXPECTED_OUTPUT_HEADER);
  if (expected_output_section_start.at_end()) {
    return {};
  }
  const auto text_start =
      expected_output_section_start.plus_bytes(COMPILER_TEST_CASE_EXPECTED_OUTPUT_HEADER.size());
  const auto text_end =
      TextUtils::find_after(file_contents, COMPILER_TEST_CASE_EXPECTED_OUTPUT_FOOTER, text_start);
  if (text_end.at_end()) {
    return {};
  }
  return TextUtils::substr(file_contents, text_start, text_end);
}

void update_file_expected_output(
    IFileWriter &file_writer, Text path, Text existing_contents, Text expected_output
) {
  String new_file_contents;
  const auto header = TextUtils::find(existing_contents, COMPILER_TEST_CASE_EXPECTED_OUTPUT_HEADER);

  new_file_contents.append(TextUtils::head(existing_contents, header));
  new_file_contents.append(COMPILER_TEST_CASE_EXPECTED_OUTPUT_HEADER);
  new_file_contents.append(expected_output);
  new_file_contents.append(COMPILER_TEST_CASE_EXPECTED_OUTPUT_FOOTER);

  const auto footer =
      TextUtils::find_after(existing_contents, COMPILER_TEST_CASE_EXPECTED_OUTPUT_FOOTER, header);
  const auto tail_section =
      footer.at_end() ? footer
                      : footer.plus_bytes(COMPILER_TEST_CASE_EXPECTED_OUTPUT_FOOTER.size());

  auto tail_text = TextUtils::tail(existing_contents, tail_section);
  if (tail_text == "") {
    tail_text = "\n";
  }
  new_file_contents.append(tail_text);

  file_writer.write_file(String(path), new_file_contents);
}

void prepare_fake_file_loader(
    FakeFileLoader &fake_file_loader, ConstSlice<CompilerTestCaseDirective> directives
) {
  for (const auto &directive : directives) {
    if (directive.name.text() == "module") {
      fake_file_loader.add_file(FilePath(directive.header), String(directive.body));
    }
  }
}

void prepare_loader_search_path(
    LoaderSettings &settings, ConstSlice<CompilerTestCaseDirective> directives
) {
  for (const auto &directive : directives) {
    if (directive.name.text() == "path") {
      settings.search_path.add(FilePath(directive.header));
    }
  }
}

Text main_module_directive(ConstSlice<CompilerTestCaseDirective> directives) {
  for (const auto &directive : directives) {
    if (directive.name.text() == "main") {
      return directive.header.text();
    }
  }
  throw_runtime_error("No @main directive found in file");
}

} // namespace

void execute_structured_test_cases(
    AbstractString &output, IStructuredTestCaseRunner &runner, const CompilerTestCase &test_case
) {
  List<StructuredCompilerTestCase> structured_compiler_test_cases;
  parse_directives(structured_compiler_test_cases, test_case);

  for (size_t i = 0; i < structured_compiler_test_cases.size(); ++i) {
    const auto &structured_test_case = structured_compiler_test_cases[i];
    output.append("Test Case: ");
    output.append(structured_test_case.name);
    output.append('\n');

    bool did_error = false;
    try {
      runner.run_structured_test_case(output, structured_test_case);
    } catch (const SourceLocationError &e) {
      if (structured_compiler_test_cases.size() == 1) {
        // delegate to higher-level handling
        throw;
      }

      did_error = true;
      if (structured_test_case.should_error) {
        output.append("ERROR(\"");
        output.append(Text::from(e.what()));
        output.append("\")\n");
      } else {
        String error_message;
        error_message.append("Structured test case '");
        error_message.append(structured_test_case.name);
        error_message.append("' threw an unexpected exception: ");
        error_message.append(" (error message: \"");
        error_message.append(Text::from(e.what()));
        error_message.append("\")");
        throw RuntimeError(move(error_message));
      }
    }

    if (structured_test_case.should_error && !did_error) {
      String error_message;
      error_message.append("Structured test case '");
      error_message.append(structured_test_case.name);
      error_message.append("' expected to raise an error but raised none.");
      throw RuntimeError(move(error_message));
    }

    if (i < structured_compiler_test_cases.size() - 1) {
      output.append('\n');
    }
  }
}

void collect_test_cases(
    IFilesystemWalker &filesystem_walker,
    IFileLoader &file_loader,
    IPrinter &printer,
    IEnvironmentReader &env_reader,
    CompilerTestCaseCollection &output,
    Text root_directory
) {
  String test_case_filter;
  env_reader.get_env(test_case_filter, String("AMELIA_TEST_CASE_FILTER"));
  const bool has_filter = test_case_filter != "";

  printer.print("Collecting test cases from directory: ");
  printer.println(root_directory);

  const size_t num_files_before = output.paths.size();
  filesystem_walker.walk(output.paths, root_directory);
  for (size_t i = num_files_before; i < output.paths.size(); ++i) {
    const String &path = output.paths[i];
    if (!TextUtils::ends_with(path, ".am")) {
      continue;
    }

    if (has_filter && !TextUtils::contains(path, test_case_filter)) {
      continue;
    }

    String &file_content = output.file_contents.emplace_back();
    file_loader.load_file(file_content, path);

    const Text expected_output = find_test_case_expected_output(file_content);
    output.test_cases.push_back(CompilerTestCase{path, file_content, expected_output});
  }
  output.test_cases.sort([](const CompilerTestCase &a, const CompilerTestCase &b) {
    return a.filename < b.filename;
  });
}

bool execute_test_case(
    ITestCaseRunner &test_case_runner,
    IFileWriter &file_writer,
    IPrinter &printer,
    CompilerTestExecutionOutcome &outcome,
    const CompilerTestCase &test_case,
    const CompilerTestExecutionContext &context
) {
  bool success = true;

  if (context.verbose) {
    printer.print("Executing test case: ");
    printer.println(test_case.filename);
  }

  ++outcome.count_executed;
  // TODO: need more robust logic for deciding that something is supposed to error
  bool should_error = TextUtils::contains(test_case.filename, "error_");
  bool did_error = false;
  String actual_output;
  try {
    test_case_runner.run_test_case(actual_output, test_case);
    if (should_error) {
      printer.print("Expected test case to raise an exception but it raised none: ");
      printer.println(test_case.filename);
    }
  } catch (const SourceLocationError &e) {
    did_error = true;
    if (!should_error) {
      printer.print("Test case threw an unexpected exception: ");
      printer.print(" (error message: \"");
      printer.print(Text::from(e.what()));
      printer.println("\")");
    }
    actual_output.append("ERROR(\"");
    actual_output.append(Text::from(e.what()));
    actual_output.append("\")\n");
  }

  if (actual_output.text() != test_case.expected_output || (should_error != did_error)) {
    if (context.update_test_cases && (should_error == did_error)) {
      update_file_expected_output(file_writer, test_case.filename, test_case.input, actual_output);
      printer.print("Updated expected output for: ");
      printer.println(test_case.filename);
      ++outcome.count_updated;
    } else {
      printer.print("Test case failed: ");
      printer.println(test_case.filename);
      ++outcome.count_failed;
      outcome.failed_test_cases.push_back(test_case.filename);
      success = false;
    }
  }

  return success;
}

CompilerTestExecutionContext get_test_execution_context(IEnvironmentReader &env_reader) {
  CompilerTestExecutionContext context;

  String env_value;
  env_reader.get_env(env_value, String("AMELIA_UPDATE_TEST_CASES"));
  if (env_value != "" && env_value != "0") {
    context.update_test_cases = true;
  }

  env_value.clear();
  env_reader.get_env(env_value, String("AMELIA_TEST_VERBOSE"));
  if (env_value != "" && env_value == "0") {
    context.verbose = true;
  }

  return context;
}

bool execute_test_case(ITestCaseRunner &test_case_runner, const CompilerTestCase &test_case) {
  String actual_output;
  test_case_runner.run_test_case(actual_output, test_case);
  return actual_output.text() != test_case.expected_output;
}

bool update_expected_output(
    ITestCaseRunner &test_case_runner, IFileWriter &file_writer, const CompilerTestCase &test_case
) {
  String actual_output;
  test_case_runner.run_test_case(actual_output, test_case);
  if (actual_output.text() == test_case.expected_output) {
    return false;
  }

  update_file_expected_output(file_writer, test_case.filename, test_case.input, actual_output);

  return true;
}

void run_lexer_test_case(AbstractString &output, const CompilerTestCase &test_case) {
  LexerResult result(LexerContext{FilePath(test_case.filename)});
  Lexer::tokenize(result, test_case.input);
  const auto tokens = result.tokens();
  for (const auto &token : tokens) {
    token_type_to_string(output, token.type);
    output.append("(");
    output.append(token.contents);
    output.append(")\n");
  }
}

void run_parser_test_case(AbstractString &output, const CompilerTestCase &test_case) {
  LexerResult lexer_result(LexerContext{FilePath(test_case.filename)});
  Lexer::tokenize(lexer_result, test_case.input);
  ParserResult parser_result;
  Parser::parse_module(parser_result, lexer_result);
  NodeFormatter node_formatter(parser_result);
  node_formatter.format_node(output, parser_result.get_root_node_id());
  output.append("\n");
}

void run_sema_test_case(AbstractString &output, const StructuredCompilerTestCase &test_case) {
  SemaResult result;
  SemaContext ctx;
  ctx.result = result;

  prepare_loader_search_path(ctx.loader_settings, test_case.directives.data());

  FakeFileLoader file_loader;
  prepare_fake_file_loader(file_loader, test_case.directives.data());
  ctx.file_loader = file_loader;

  analyze_module(ctx, ModuleName(main_module_directive(test_case.directives.data())));

  result.serialize().to_string(output);
  output.append('\n');
}

} // namespace amelia
