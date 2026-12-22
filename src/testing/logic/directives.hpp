#pragma once

namespace amelia {

struct CompilerTestCase;
struct StructuredCompilerTestCase;

StructuredCompilerTestCase parse_directives(const CompilerTestCase &input);

} // namespace amelia
