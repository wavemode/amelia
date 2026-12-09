#pragma once

#include "loader/data/module_resolution_result.hpp"
#include "util/data/box.hpp"
#include "util/data/set.hpp"
#include "util/data/text.hpp"

namespace amelia {

struct ResolvedModuleCandidateList {
  ModuleResolutionResult &add_module(Box<ModuleResolutionResult> module);

  Slice<Box<ModuleResolutionResult>> modules();
  ConstSlice<Box<ModuleResolutionResult>> modules() const;

  SliceIterator<Box<ModuleResolutionResult>> begin();
  SliceIterator<Box<ModuleResolutionResult>> end();
  ConstSliceIterator<Box<ModuleResolutionResult>> begin() const;
  ConstSliceIterator<Box<ModuleResolutionResult>> end() const;

  size_t size() const;

  Box<ModuleResolutionResult> &operator[](size_t index);
  const Box<ModuleResolutionResult> &operator[](size_t index) const;

private:
  Map<Text, Ref<ModuleResolutionResult>> m_seen_contents;
  List<Box<ModuleResolutionResult>> m_candidates;
};

} // namespace amelia
