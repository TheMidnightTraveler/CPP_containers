#ifndef S21_MAP_TPP
#define S21_MAP_TPP

#define S21_MAP_TPP_CONTEXT
#include "s21_map.h"
#undef S21_MAP_TPP_CONTEXT

template <typename Key, typename T, typename Compare>
s21::map<Key, T, Compare>::map(std::initializer_list<value_type> const &items) {
  for (const auto &item : items) insert(item);
}

template <typename Key, typename T, typename Compare>
s21::map<Key, T, Compare>::map(const map &m) : tree_(m.tree_) {}

template <typename Key, typename T, typename Compare>
auto s21::map<Key, T, Compare>::operator=(map &&m) -> map & {
  if (this != &m) tree_ = std::move(m.tree_);
  return *this;
}

template <typename Key, typename T, typename Compare>
auto s21::map<Key, T, Compare>::insert(const value_type &value)
    -> std::pair<iterator, bool> {
  return tree_.insert(value);
}

template <typename Key, typename T, typename Compare>
auto s21::map<Key, T, Compare>::insert(const Key &key, const T &value)
    -> std::pair<iterator, bool> {
  return tree_.insert(value_type(key, value));
}

template <typename Key, typename T, typename Compare>
auto s21::map<Key, T, Compare>::insert_or_assign(const Key &key, const T &obj)
    -> std::pair<iterator, bool> {
  iterator it = find(key);
  if (it != end()) {
    it->second = obj;
    return {it, false};
  }
  return insert({key, obj});
}

template <typename Key, typename T, typename Compare>
void s21::map<Key, T, Compare>::merge(map &other) {
  for (iterator it = other.begin(); it != other.end();) {
    iterator next = it;
    ++next;
    if (insert(*it).second) other.erase(it);
    it = next;
  }
}

template <typename Key, typename T, typename Compare>
T &s21::map<Key, T, Compare>::at(const Key &key) {
  iterator it = find(key);
  if (it == end()) throw std::out_of_range("Out of range");
  return it->second;
}

template <typename Key, typename T, typename Compare>
T &s21::map<Key, T, Compare>::operator[](const Key &key) {
  iterator it = find(key);
  if (it == end()) {
    auto ins_it = insert(value_type(key, T{})).first;
    return ins_it->second;
  }
  return it->second;
}

#endif  // S21_MAP_TPP
