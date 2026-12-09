#pragma once

namespace amelia {

struct StructuredCompilerTestCase;
struct CompilerTestCase;

void parse_directives(StructuredCompilerTestCase &result, const CompilerTestCase &test_case);

} // namespace amelia
