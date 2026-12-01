#pragma once

#include "util/data/utility.hpp"

namespace amelia {

template <typename T> class Ref {
public:
  Ref(T &value) : m_ref(&value) {}

  T &get() { return *m_ref; }
  const T &get() const { return *m_ref; }

  T &operator*() { return get(); }
  const T &operator*() const { return get(); }
  T *operator->() { return m_ref; }
  const T *operator->() const { return m_ref; }

  operator T &() { return get(); }
  operator const T &() const { return get(); }

  bool operator==(const Ref<T> &other) const { return m_ref == other.m_ref; }
  bool operator!=(const Ref<T> &other) const { return m_ref != other.m_ref; }

  uint64_t hash_code() const { return hash(static_cast<uintptr_t>(m_ref)); }

private:
  T *m_ref;
};

template <typename T> class ConstRef {
public:
  ConstRef(const T &value) : m_ref(&value) {}

  const T &get() const { return *m_ref; }

  const T &operator*() const { return get(); }
  const T *operator->() const { return m_ref; }
  operator const T &() const { return get(); }

  bool operator==(const ConstRef<T> &other) const { return m_ref == other.m_ref; }
  bool operator!=(const ConstRef<T> &other) const { return m_ref != other.m_ref; }

  uint64_t hash_code() const { return hash(static_cast<uintptr_t>(m_ref)); }

private:
  const T *m_ref;
};

} // namespace amelia
