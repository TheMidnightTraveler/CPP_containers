#pragma once
#ifndef S21_MAP_H
#define S21_MAP_H

#include "RedBlackTree.h"

namespace s21 {
template <typename Key, typename T, typename Compare = std::less<Key>>
class map {
 private:
  // Функтор для получения ключа из пары
  struct GetFirst {
    const Key &operator()(const std::pair<const Key, T> &p) const {
      return p.first;
    }
  };

 public:
  // Map Member type
  using key_type = Key;
  using mapped_type = T;
  using value_type = std::pair<const key_type, mapped_type>;
  using reference = value_type &;
  using const_reference = const value_type &;
  using Tree = RedBlackTree<key_type, value_type, GetFirst, Compare>;
  using iterator = typename Tree::iterator;
  using const_iterator = typename Tree::const_iterator;
  using size_type = size_t;

 private:
  Tree tree_;

 public:
  // Map Member functions
  map() = default;
  map(std::initializer_list<value_type> const &items);
  map(const map &m);
  map(map &&m) : tree_(std::move(m.tree_)) {}
  ~map() = default;

  map &operator=(map &&m);

  // Map Element access
  T &at(const Key &key);
  T &operator[](const Key &key);

  // Map Iterators
  iterator begin() { return tree_.begin(); };
  iterator end() { return tree_.end(); };

  const_iterator begin() const { return tree_.begin(); }
  const_iterator end() const { return tree_.end(); }

  const_iterator cbegin() const { return tree_.cbegin(); }
  const_iterator cend() const { return tree_.cend(); }

  // Map Capacity
  bool empty() const { return tree_.empty(); }
  size_type size() const { return tree_.size(); }
  size_type max_size() const { return tree_.max_size(); }

  // Map Modifiers
  void clear() { tree_.clear(); }
  std::pair<iterator, bool> insert(const value_type &value);
  std::pair<iterator, bool> insert(const Key &key, const T &value);
  std::pair<iterator, bool> insert_or_assign(const Key &key, const T &obj);

  iterator find(const Key &key) { return tree_.find(key); }
  void erase(iterator pos) { tree_.erase(pos); };
  void swap(map &other) { tree_.swap(other.tree_); }
  void merge(map &other);

  // Map Lookup
  bool contains(const Key &key) { return find(key) != end(); }

  // Part 3
  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args &&...args) {
    return tree_.insert_many(args...);
  }
};

#include "s21_map.tpp"
}  // namespace s21

#endif  // S21_MAP_H