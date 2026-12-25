#pragma once

namespace amelia {

class Text;
class Serialize;

struct IPrinter {
  virtual ~IPrinter() = default;

  virtual void print(Text) = 0;
  virtual void println(Text) = 0;
  virtual void err_print(Text) = 0;
  virtual void err_println(Text) = 0;

  void print(const char *);
  void println(const char *);
  void print(const Serialize &);
  void println(const Serialize &);
};

} // namespace amelia
