#pragma once

namespace amelia {

struct IStructuredTestCaseRunner;
struct IFilesystemWalker;
struct IFileLoader;
struct IFileWriter;
struct IPrinter;
struct IEnvironmentReader;
struct ITestCaseRunner;
struct CompilerTestCase;
struct StructuredCompilerTestCase;
struct CompilerTestCaseCollection;
struct CompilerTestExecutionOutcome;
struct AbstractString;
struct CompilerTestExecutionContext;
class Text;

void collect_test_cases(
    IFilesystemWalker &,
    IFileLoader &,
    IPrinter &,
    IEnvironmentReader &,
    CompilerTestCaseCollection &output,
    Text root_directory
);

bool execute_test_case(
    ITestCaseRunner &test_case_runner,
    IFileWriter &file_writer,
    IPrinter &printer,
    CompilerTestExecutionOutcome &outcome,
    const CompilerTestCase &test_case,
    const CompilerTestExecutionContext &context
);

CompilerTestExecutionContext get_test_execution_context(IEnvironmentReader &env_reader);

bool execute_test_case(ITestCaseRunner &, const CompilerTestCase &test_case);

void execute_structured_test_cases(
    AbstractString &output, IStructuredTestCaseRunner &runner, const CompilerTestCase &test_case
);

bool update_expected_output(ITestCaseRunner &, IFileWriter &, const CompilerTestCase &test_case);

void run_lexer_test_case(AbstractString &output, const CompilerTestCase &test_case);

void run_parser_test_case(AbstractString &output, const CompilerTestCase &test_case);

void run_sema_test_case(AbstractString &output, const StructuredCompilerTestCase &test_case);

} // namespace amelia
