#pragma once
#ifndef S21_SET_H
#define S21_SET_H
#include "../map/RedBlackTree.h"

namespace s21 {
template <typename Key, typename Compare = std::less<Key>>
class set {
 private:
  // Функтор для получения ключа
  struct GetKey {
    const Key &operator()(const Key &k) const { return k; }
  };

 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type &;
  using const_reference = const value_type &;
  using Tree = RedBlackTree<key_type, value_type, GetKey, Compare>;
  using iterator = typename Tree::iterator;
  using const_iterator = typename Tree::const_iterator;
  using size_type = size_t;

 private:
  Tree tree_;

 public:
  set() = default;
  set(std::initializer_list<value_type> const &items);
  set(const set &s);
  set(set &&s);
  ~set() = default;
  set &operator=(set &&s);

  iterator begin() { return tree_.begin(); };
  iterator end() { return tree_.end(); };
  const_iterator begin() const { return tree_.begin(); }
  const_iterator end() const { return tree_.end(); }
  const_iterator cbegin() const { return tree_.cbegin(); }
  const_iterator cend() const { return tree_.cend(); }

  bool empty() const;
  size_type size() const;
  size_type max_size() const;

  void clear();
  std::pair<iterator, bool> insert(const value_type &value);
  void erase(iterator pos);
  void swap(set &other);
  void merge(set &other);

  iterator find(const Key &key);
  bool contains(const Key &key);

  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args &&...args) {
    return tree_.insert_many(args...);
  };
};

}  // namespace s21

#include "s21_set.tpp"

#endif  // S21_SET_H