#pragma once

#include <type_traits>

#include "util/data/aligned_storage.hpp"
#include "util/data/utility.hpp"

namespace amelia {

namespace internal {

template <typename T>
concept CanInvalidate = requires(const T &t) {
  { T::invalid() } -> amelia::matches_type<T>;
  { t.is_valid() } -> amelia::matches_type<bool>;
};

template <typename T> struct OptionStorage {
  AlignedStorage<T> m_container;
  bool m_has_value = false;

  T *get() { return m_container.get(); }

  const T *get() const { return m_container.get(); }

  bool has_value() const { return m_has_value; }

  void initialize(T value) {
    new (get()) T(move(value));
    m_has_value = true;
  }

  void assign(T value) {
    if (m_has_value) {
      *get() = move(value);
    } else {
      initialize(move(value));
    }
  }

  void destroy() {
    if (m_has_value) {
      m_has_value = false;
      get()->~T();
    }
  }

  void assume_valid() { m_has_value = true; }
};

template <CanInvalidate T> struct OptionStorage<T> {
  T m_value = T::invalid();

  T *get() { return &m_value; }

  const T *get() const { return &m_value; }

  bool has_value() const { return m_value.is_valid(); }

  void initialize(T value) { m_value = move(value); }

  void assign(T value) { m_value = move(value); }

  void destroy() { m_value = T::invalid(); }

  void assume_valid() {}
};

} // namespace internal

struct None {};

template <typename T> class Option {
public:
  Option() {}

  Option(T value) { m_container.initialize(move(value)); }
  Option(None) {}

  template <typename U, typename = amelia::enable_if_t<amelia::is_convertible_v<U, T>>>
  Option(U &&value) {
    m_container.initialize(static_cast<T>(amelia::forward<U>(value)));
  }

  Option(const Option<T> &other) {
    if (other.has_value()) {
      m_container.initialize(*other.get());
    }
  }

  Option(Option<T> &&other) {
    if (other.has_value()) {
      m_container.initialize(move(*other.get()));
    }
    other.m_container.destroy();
  }

  Option<T> &operator=(const Option<T> &other) {
    if (this != &other) {
      if (other.has_value()) {
        m_container.assign(*other.get());
      } else {
        m_container.destroy();
      }
    }
    return *this;
  }

  Option<T> &operator=(Option<T> &&other) {
    if (this != &other) {
      if (other.has_value()) {
        m_container.assign(move(*other.get()));
      } else {
        m_container.destroy();
      }
      other.m_container.destroy();
    }
    return *this;
  }

  template <typename U, typename = amelia::enable_if_t<amelia::is_convertible_v<U, T>>>
  Option<T> &operator=(U &&value) {
    m_container.assign(static_cast<T>(amelia::forward<U>(value)));
    return *this;
  }

  ~Option() { m_container.destroy(); }

  bool has_value() const noexcept { return m_container.has_value(); }

  T &value() {
    if (!has_value()) {
      throw_runtime_error("Attempted to access value of an empty Option");
    }
    return *get();
  }

  const T &value() const {
    if (!has_value()) {
      throw_runtime_error("Attempted to access value of an empty Option");
    }
    return *get();
  }

  T &operator*() { return value(); }

  const T &operator*() const { return value(); }

  T *operator->() {
    if (!has_value()) {
      throw_runtime_error("Attempted to access value of an empty Option");
    }
    return get();
  }

  const T *operator->() const {
    if (!has_value()) {
      throw_runtime_error("Attempted to access value of an empty Option");
    }
    return get();
  }

  Option<T> replace(T new_value) {
    Option<T> old_value;
    if (has_value()) {
      old_value = Some(move(*get()));
    }
    m_container.assign(move(new_value));
    return old_value;
  }

  template <typename... Args> T &emplace(Args &&...args) {
    m_container.destroy();
    new (get()) T(amelia::forward<Args>(args)...);
    m_container.assume_valid();
    return *get();
  }

  void clear() { m_container.destroy(); }

  template <typename U, typename = amelia::enable_if_t<amelia::is_convertible_v<T, U>>>
  operator Option<U>() const {
    if (has_value()) {
      return Some(static_cast<U>(value()));
    }
    return {};
  }

  bool operator==(const Option<T> &other) const {
    if (has_value() != other.has_value()) {
      return false;
    }
    if (has_value()) {
      return value() == other.value();
    }
    return true;
  }

  bool operator!=(const Option<T> &other) const { return !(*this == other); }

private:
  T *get() { return m_container.get(); }
  const T *get() const { return m_container.get(); }

  internal::OptionStorage<T> m_container;
};

template <typename T> Option<T> Some(T value) { return Option<T>(move(value)); }

} // namespace amelia
