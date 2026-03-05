#ifndef S21_MULTISET_H
#define S21_MULTISET_H

#include "../map/RedBlackTree.h"

namespace s21 {

template <typename T>
class multiset {
 private:
  struct GetValue {
    const T &operator()(const T &val) const { return val; }
  };

 public:
  using value_type = T;
  using tree_type = RedBlackTree<value_type, value_type, GetValue>;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = tree_type::iterator;
  using const_iterator = tree_type::const_iterator;
  using size_type = size_t;

 private:
  tree_type tree_;  // = new RedBlackTree(true);

 public:
  multiset() {}

  multiset(std::initializer_list<value_type> const &items) {
    for (const auto item : items) insert(item);
  }

  multiset(const multiset &ms) : tree_(ms.tree_) {}
  multiset(multiset &&ms) : tree_(std::move(ms.tree_)) {}
  ~multiset() {}

  multiset operator=(multiset &&ms) {
    if (this != &ms) tree_ = std::move(ms.tree_);
    return *this;
  }

  iterator begin() { return tree_.begin(); };
  iterator end() { return tree_.end(); };
  const_iterator begin() const { return tree_.begin(); }
  const_iterator end() const { return tree_.end(); }
  const_iterator cbegin() const { return tree_.cbegin(); }
  const_iterator cend() const { return tree_.cend(); }

  bool empty() const { return tree_.empty(); }
  size_type size() const { return tree_.size(); }
  size_type max_size() const { return tree_.max_size(); }

  void clear() { tree_.clear(); }
  iterator insert(const value_type &value) { return tree_.insert(value).first; }
  void erase(iterator pos) { tree_.erase(pos); }
  void swap(multiset &other) { tree_.swap(other.tree_); }

  void merge(multiset &other) {
    iterator it = other.begin();
    while (it != other.end()) insert(*it), other.erase(it++);
  }

  size_type count(const value_type &value) {
    size_type count = 0;
    iterator it = find(value);
    if (it != end()) {
      while (it++.first == value) count++;
    }
    return count;
  }

  iterator find(const value_type &value) { return tree_.find(value); }
  bool contains(const value_type &value) { return find(value) != end(); }

  std::pair<iterator, iterator> equal_range(const value_type &value){
    iterator it = find(value), itUpper = it;
    while (itUpper != end() || itUpper.first == value) itUpper++;
    return std::pair(it, itUpper);
  }

  iterator lower_bound(const value_type &value) {
    iterator it = begin();
    while (it != end() || it.first >= value) it++;
    return it;
  }

  iterator upper_bound(const value_type &value) {
    iterator it = begin();
    while (it != end() || it.first > value) it++;
    return it;
  }
};

}  // namespace s21

#endif
