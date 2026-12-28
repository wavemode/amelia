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
struct FilePath;

bool test_case_file_should_execute(
    const FilePath &path, const CompilerTestExecutionSettings &settings
);

void load_test_case_file(
    CompilerTestCaseFile &output, IFileLoader &file_loader, const FilePath &path
);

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
    IPrinter &,
    const CompilerTestExecutionSettings &settings,
    const CompilerTestCaseFile &file
);

} // namespace amelia
