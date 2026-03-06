#pragma once
#ifndef REDBLACKTREE_H
#define REDBLACKTREE_H

#include <functional>
#include <limits>
#define BLACK 0
#define RED 1

template <typename Key, typename Value, typename KeyOfValue,
          typename Compare = std::less<Key>>
class RedBlackTree {
 private:
  struct Node;

  Node* root_;
  Node* nil_;

  KeyOfValue key_of_value_;
  Compare comp_;

  bool isMulti_ = false;
  size_t size_ = 0;

  void LeftRotate(Node* x);
  void RightRotate(Node* x);

  Node* minimum(Node* node) const;
  void transplant(Node* u, Node* v);

  Node* copy_tree(Node* n, Node* nil, Node* parent);

  void fix_insert(Node* n);
  void fix_erase(Node* n);

  void free_node(Node* n);

 public:
  template <typename T, bool IsConst>
  class Iterator;

  using iterator = Iterator<Value, false>;
  using const_iterator = Iterator<Value, true>;

 public:
  RedBlackTree();
  RedBlackTree(const bool& isMulti);
  RedBlackTree(const RedBlackTree& other);
  RedBlackTree(RedBlackTree&& other);
  ~RedBlackTree();

  RedBlackTree& operator=(const RedBlackTree& other);
  RedBlackTree& operator=(RedBlackTree&& other);

  std::pair<iterator, bool> insert(const Value& data);
  iterator find(const Key& key);
  void erase(iterator pos);
  void swap(RedBlackTree& other);
  void clear();

  Node* getRoot();
  size_t size() const { return size_; }
  bool empty() const { return size_ == 0; }
  size_t max_size() const {
    return std::numeric_limits<size_t>::max() / sizeof(Node);
  }

  iterator begin();
  iterator end();

  const_iterator begin() const;
  const_iterator end() const;

  const_iterator cbegin() const;
  const_iterator cend() const;

  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args&&... args);
};

#include "RedBlackTree.tpp"

#endif  // REDBLACKTREE_H