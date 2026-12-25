#include "printer.hpp"

#include "util/data/serialize.hpp"
#include "util/data/text.hpp"

namespace amelia {

void IPrinter::print(const char *str) { print(Text::from(str)); }

void IPrinter::println(const char *str) { println(Text::from(str)); }

void IPrinter::print(const Serialize &ser) { print(String(ser)); }

void IPrinter::println(const Serialize &ser) { println(String(ser)); }

} // namespace amelia
