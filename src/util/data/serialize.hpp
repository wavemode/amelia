#pragma once

#include <cstdint>

#include "util/data/string.hpp"


namespace amelia {

namespace internal {
class SerializeState;
}

class Serialize;

enum class SerializeKind : uint8_t {
  Null,
  Object,
  List,
  String,
  Boolean,
  Integer,
  Double,
};

template <typename T>
concept HasSerialize = requires(const T &t) {
  { t.serialize() } -> amelia::matches_type<Serialize>;
};

template <typename T>
concept HasToString = requires(const T &t, String &out) {
  t.to_string(out);
};

class Serialize {
public:
  Serialize();
  Serialize(const Serialize &);
  Serialize &operator=(const Serialize &);
  Serialize(Serialize &&) noexcept;
  Serialize &operator=(Serialize &&) noexcept;
  ~Serialize();

  static Serialize literal(String value);
  static Serialize quoted(String value);
  static Serialize of(bool value);
  static Serialize of(int64_t value);
  static Serialize of(double value);

  template <HasToString T> static Serialize of(T value) {
    String str;
    value.to_string(str);
    return literal(move(str));
  }

  template <HasSerialize T> static Serialize of(T value) { return value.serialize(); }

  void set_object_name(String name);
  void add_object_field(String field_name, Serialize field_value);
  void add_list_item(Serialize item);

  Serialize quoted() const;

  void to_string(AbstractString &out) const;
  uint64_t hash_code() const;

  friend class internal::SerializeState;

private:
  void clear();
  void *clone() const;

  SerializeKind m_kind;
  void *m_data;
};

} // namespace amelia
