#include "resolved_module_candidate_list.hpp"

#include "loader/data/module_file_details.hpp"

namespace amelia {

ModuleResolutionResult &ResolvedModuleCandidateList::add_module(
    Box<ModuleResolutionResult> module
) {
  auto module_contents = module->file->contents->text_contents.text();
  auto existing_module = m_seen_contents.find(module_contents);
  if (existing_module.has_value()) {
    return *existing_module.value();
  }
  auto &module_ref = *module;
  m_candidates.push_back(move(module));
  m_seen_contents.set(module_contents, module_ref);
  return module_ref;
}

Slice<Box<ModuleResolutionResult>> ResolvedModuleCandidateList::modules() {
  return m_candidates.data();
}

ConstSlice<Box<ModuleResolutionResult>> ResolvedModuleCandidateList::modules() const {
  return m_candidates.data();
}

SliceIterator<Box<ModuleResolutionResult>> ResolvedModuleCandidateList::begin() {
  return m_candidates.data().begin();
}

SliceIterator<Box<ModuleResolutionResult>> ResolvedModuleCandidateList::end() {
  return m_candidates.data().end();
}

ConstSliceIterator<Box<ModuleResolutionResult>> ResolvedModuleCandidateList::begin() const {
  return m_candidates.data().begin();
}

ConstSliceIterator<Box<ModuleResolutionResult>> ResolvedModuleCandidateList::end() const {
  return m_candidates.data().end();
}

size_t ResolvedModuleCandidateList::size() const { return m_candidates.size(); }

Box<ModuleResolutionResult> &ResolvedModuleCandidateList::operator[](size_t index) {
  return m_candidates[index];
}

const Box<ModuleResolutionResult> &ResolvedModuleCandidateList::operator[](size_t index) const {
  return m_candidates[index];
}

} // namespace amelia
