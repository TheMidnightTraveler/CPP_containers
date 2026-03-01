#ifndef S21_MAP_H
#define S21_MAP_H
#include "RedBlackTree.h"

namespace s21 {
template <typename Key, typename T, typename Compare = std::less<Key>>
class map {
 private:
  // Функтор для получения ключа из пары
  struct GetFirst {
    const Key& operator()(const std::pair<const Key, T>& p) const {
      return p.first;
    }
  };

 public:
  using key_type = Key;
  using mapped_type = T;
  using value_type = std::pair<const key_type, mapped_type>;
  using reference = value_type&;
  using const_reference = const value_type&;
  using Tree = RedBlackTree<key_type, value_type, GetFirst, Compare>;
  using iterator = typename Tree::iterator;
  using const_iterator = typename Tree::const_iterator;
  using size_type = size_t;

 private:
  Tree tree_;

 public:
  map() = default;

  map(std::initializer_list<value_type> const& items) {
    for (const auto& item : items) insert(item);
  }

  map(const map& m) {
    for (auto it = m.begin(); it != m.end(); ++it) insert(*it);
  }

  map(map&& m) : tree_(std::move(m.tree_)) {}

  ~map() = default;

  map& operator=(map&& m) {
    if (this != &m) tree_ = std::move(m.tree_);
    return *this;
  }

  std::pair<iterator, bool> insert(const value_type& value) {
    return tree_.insert(value);
  };

  std::pair<iterator, bool> insert(const Key& key, const T& value) {
    return tree_.insert(value_type(key, value));
  }

  iterator find(const Key& key) { return tree_.find(key); }
  void erase(iterator pos) { tree_.erase(pos); };
  void clear() { tree_.clear(); }

  iterator begin() { return tree_.begin(); };
  iterator end() { return tree_.end(); };

  const_iterator begin() const { return tree_.begin(); }
  const_iterator end() const { return tree_.end(); }

  const_iterator cbegin() const { return tree_.cbegin(); }
  const_iterator cend() const { return tree_.cend(); }
};

}  // namespace s21

#include "s21_map.tpp"

#endif  // S21_MAP_H