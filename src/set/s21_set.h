#ifndef S21_SET_H
#define S21_SET_H
#include "../map/RedBlackTree.h"

namespace s21 {
template <typename Key, typename Compare = std::less<Key>>
class set {
 private:
  // Функтор для получения ключа
  struct GetKey {
    const Key& operator()(const Key& k) const { return k; }
  };

 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type&;
  using const_reference = const value_type&;
  using Tree = RedBlackTree<key_type, value_type, GetKey, Compare>;
  using iterator = typename Tree::iterator;
  using const_iterator = typename Tree::const_iterator;
  using size_type = size_t;

 private:
  Tree tree_;

 public:
  set() = default;

  std::pair<iterator, bool> insert(const value_type& value) {
    return tree_.insert(value);
  };

  iterator begin() { return tree_.begin(); };
  iterator end() { return tree_.end(); };

  const_iterator begin() const { return tree_.begin(); }
  const_iterator end() const { return tree_.end(); }

  const_iterator cbegin() const { return tree_.cbegin(); }
  const_iterator cend() const { return tree_.cend(); }
};

}  // namespace s21

#include "s21_set.tpp"

#endif  // S21_SET_H