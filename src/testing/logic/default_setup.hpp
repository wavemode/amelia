#pragma once

namespace amelia {

struct CompilerTestExecutionOutcome;
struct FilePath;
struct AbstractString;
struct CompilerTestCase;

CompilerTestExecutionOutcome execute_with_default_setup(
    const FilePath &path, void (*executor)(AbstractString &, const CompilerTestCase &)
);

} // namespace amelia
