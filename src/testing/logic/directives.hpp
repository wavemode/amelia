#pragma once

namespace amelia {

template <typename T> class List;
struct CompilerTestCase;
struct StructuredCompilerTestCase;

void parse_directives(List<StructuredCompilerTestCase> &output, const CompilerTestCase &input);

} // namespace amelia
