#include "utility.hpp"

#include "util/data/runtime_error.hpp"
#include "util/data/text_utils.hpp"

#define INTRINHASH_HEADER_ONLY
#include "intrinhash.h"

namespace amelia {

namespace {

constexpr uint64_t SEED = 0xc0ffee;

} // namespace

[[noreturn]] void throw_runtime_error(const char *message) {
  throw RuntimeError(String::from(message));
}

namespace internal {

[[noreturn]] void throw_not_implemented_impl(const char *file, int line, const char *function) {
  String message(Text::from(function));
  message.append(": not implemented (at ");
  message.append(Text::from(file));
  message.append(":");
  TextUtils::to_string(message, line);
  message.append(")");
  throw RuntimeError(move(message));
}

[[noreturn]] void throw_unreachable_impl(const char *file, int line, const char *function) {
  String message(Text::from(function));
  message.append(": unreachable (at ");
  message.append(Text::from(file));
  message.append(":");
  TextUtils::to_string(message, line);
  message.append(")");
  throw RuntimeError(move(message));
}

} // namespace internal

uint64_t hash_str_64(const char *str, size_t len) {
  uint64_t result = 0;
  intrinhash(str, len, SEED, &result, sizeof(result), intrinhash_auto());
  return result;
}

uint32_t hash_str_32(const char *str, size_t len) {
  uint32_t result = 0;
  intrinhash(str, len, SEED, &result, sizeof(result), intrinhash_auto());
  return result;
}

} // namespace amelia
