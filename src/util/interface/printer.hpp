#pragma once

#include "util/data/string_util.hpp"

namespace amelia {

struct IPrinter {
  virtual ~IPrinter() = default;

  virtual void print(Text) = 0;
  virtual void println(Text) = 0;
  virtual void err_print(Text) = 0;
  virtual void err_println(Text) = 0;

  template <typename T> void format(T value) { print(stringify(value).text()); }

  template <typename T> void formatln(T value) { println(stringify(value).text()); }

  template <typename T> void error_format(T value) { error_print(stringify(value).text()); }

  template <typename T> void error_formatln(T value) { error_println(stringify(value).text()); }
};

} // namespace amelia
