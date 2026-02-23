#ifndef REDBLACKTREE_H
#define REDBLACKTREE_H

#include <functional>
#define BLACK 0
#define RED 1

template <typename Key, typename Value, typename KeyOfValue,
          typename Compare = std::less<Key>>
class RedBlackTree {
 private:
  struct Node {
    Value data;
    bool color;
    Node *left, *right;
    Node* parent;

    Node()
        : data(), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}

    Node(const Value& data)
        : data(data),
          color(RED),
          left(nullptr),
          right(nullptr),
          parent(nullptr) {}
  };

  Node* root_;
  Node* nil_;

  KeyOfValue key_of_value_;
  Compare comp_;

  void LeftRotate(Node* x);
  void RightRotate(Node* x);

  void fix_insert(Node* n);

 public:
  template <typename T, bool IsConst>
  class Iterator;

  using iterator = Iterator<Value, false>;
  using const_iterator = Iterator<Value, true>;

  RedBlackTree();

  std::pair<iterator, bool> insert(const Value& data);
  iterator find(const Key& key);

  Node* getRoot();

  iterator begin();
  iterator end();

  const_iterator begin() const;
  const_iterator end() const;

  const_iterator cbegin() const;
  const_iterator cend() const;
};

#include "RedBlackTree.tpp"

#endif  // REDBLACKTREE_H