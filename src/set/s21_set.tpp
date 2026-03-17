#ifndef S21_SET_TPP
#define S21_SET_TPP

#define S21_SET_TPP_CONTEXT
#include "s21_set.h"
#undef S21_SET_TPP_CONTEXT

template <typename Key, typename Compare>
s21::set<Key, Compare>::set(std::initializer_list<value_type> const &items) {
  for (auto item : items) tree_.insert(item);
}

template <typename Key, typename Compare>
inline s21::set<Key, Compare>::set(const set &s) : tree_(s.tree_) {}

template <typename Key, typename Compare>
inline s21::set<Key, Compare>::set(set &&s) : tree_(std::move(s.tree_)) {}

template <typename Key, typename Compare>
auto s21::set<Key, Compare>::operator=(set &&s) -> set & {
  if (this != &s) tree_ = std::move(s.tree_);
  return *this;
}

template <typename Key, typename Compare>
bool s21::set<Key, Compare>::empty() const {
  return tree_.empty();
}

template <typename Key, typename Compare>
auto s21::set<Key, Compare>::size() const -> size_type {
  return tree_.size();
}

template <typename Key, typename Compare>
auto s21::set<Key, Compare>::max_size() const -> size_type {
  return tree_.max_size();
}

template <typename Key, typename Compare>
void s21::set<Key, Compare>::clear() {
  tree_.clear();
}

template <typename Key, typename Compare>
auto s21::set<Key, Compare>::insert(const value_type &value)
    -> std::pair<iterator, bool> {
  return tree_.insert(value);
}

template <typename Key, typename Compare>
void s21::set<Key, Compare>::erase(iterator pos) {
  tree_.erase(pos);
}

template <typename Key, typename Compare>
void s21::set<Key, Compare>::swap(set &other) {
  tree_.swap(other.tree_);
}

template <typename Key, typename Compare>
void s21::set<Key, Compare>::merge(set &other) {
  iterator it = other.begin();
  while (it != other.end()) {
    iterator next = it;
    ++next;
    if (insert(*it).second) other.erase(it);
    it = next;
  }
}

template <typename Key, typename Compare>
auto s21::set<Key, Compare>::find(const Key &key) -> iterator {
  return tree_.find(key);
}

template <typename Key, typename Compare>
bool s21::set<Key, Compare>::contains(const Key &key) {
  return tree_.find(key) != end();
}

#endif  // S21_SET_TPP
