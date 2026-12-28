#pragma once

namespace amelia {

template <typename T> class List;
template <typename T> class Box;
struct CompilerTestCaseFile;
struct ITestCaseRunner;
struct IFilesystemWalker;
struct IFileLoader;
struct IFileWriter;
struct IPrinter;
struct IEnvironmentReader;
struct CompilerTestCase;
struct CompilerTestExecutionOutcome;
struct CompilerTestExecutionSettings;
class Text;

void get_test_execution_settings(CompilerTestExecutionSettings &output, IEnvironmentReader &);

void collect_test_cases(
    List<Box<CompilerTestCaseFile>> &output,
    IFilesystemWalker &,
    IFileLoader &,
    IPrinter &,
    const CompilerTestExecutionSettings &settings,
    Text root_directory
);

CompilerTestExecutionOutcome execute_test_case(
    ITestCaseRunner &,
    IFileWriter &,
    const CompilerTestExecutionSettings &settings,
    const CompilerTestCaseFile &file
);

} // namespace amelia
