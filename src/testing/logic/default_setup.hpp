#pragma once

namespace amelia {

template <typename T> class List;
template <typename T> class Box;
struct CompilerTestExecutionOutcome;
struct CompilerTestCaseFile;
struct AbstractString;
struct CompilerTestCase;
class Text;

List<Box<CompilerTestCaseFile>> collect_with_default_setup(Text root_directory);

CompilerTestExecutionOutcome execute_with_default_setup(
    const CompilerTestCaseFile &file, void (*executor)(AbstractString &, const CompilerTestCase &)
);

} // namespace amelia
